// Cheats tab: toggles applied to the live save every frame while a save is loaded (layout: notes/save_format.md),
// plus one-shot buttons. Settings persist in larecomp.ini (g_settings.cheat_*).
#include "../game_addresses.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "imgui.h"
#include "i18n.h"
#include "option_rows.h"
#include "item_names.h"
#include "../rando/fmt/gsheet.h"
#include "../rando/apply/build.h"

extern "C" {
#include "../hle.h"
#include "../settings.h"
#include "../rando.h"
int game_in_play(void);
void hud_hearts_refresh(void);
void give_item_request(int id, int count, int index);
extern const char *g_romfs_dir;
}

// GA(LIVE_SAVE): main + 0x1CBB220
template <typename T> static T &F(uint32_t off) { return *(T *)(uintptr_t)(GA(LIVE_SAVE) + off); }

enum : uint32_t {
    RUPEES = 0x5540, HP = 0x5544, PIECES = 0x5550, CONTAINERS = 0x5558, UPGRADES = 0x555C, BOMBS = 0x555E,
    ARROWS = 0x555F, POWDER = 0x5560, ITEMS = 0x5568,
};

static int max_hp(void) {  // quarter-hearts, as GetMaxHealth() computes it
    return 12 + 4 * (__builtin_popcount(F<uint16_t>(CONTAINERS) & 0x1FF) + __builtin_popcountll(F<uint64_t>(PIECES)) / 4);
}

// Link's health and its maximum, in quarter-hearts (controller light: runtime/hle/input.c). Only while game_in_play().
extern "C" int cheats_link_health(int *max) {
    *max = max_hp();
    return F<int16_t>(HP);
}

static void fill_ammo(uint32_t count_off, int item_bit, int up_bit, int base_cap) {
    if (!((F<uint32_t>(ITEMS) >> item_bit) & 1)) return;  // only bags Link owns
    int cap = ((F<uint8_t>(UPGRADES) >> up_bit) & 1) ? base_cap * 2 : base_cap;
    if (F<uint8_t>(count_off) != cap) F<uint8_t>(count_off) = (uint8_t)cap;
}

static void refill_ammo() {
    fill_ammo(BOMBS, 2, 4, 30);
    fill_ammo(ARROWS, 3, 5, 30);
    fill_ammo(POWDER, 8, 3, 20);
}

// Once per presented frame (render thread), from save_editor_frame.
extern "C" void cheats_frame(void) {
    if (!game_in_play()) return;
    static int env = -1;  // LARECOMP_CHEATS=hearts,ammo,rupees: force on for tests (not saved)
    if (env < 0) {
        const char *e = getenv("LARECOMP_CHEATS");
        env = e != NULL;
        if (e) {
            g_settings.cheat_hearts |= strstr(e, "hearts") != NULL;
            g_settings.cheat_ammo |= strstr(e, "ammo") != NULL;
            g_settings.cheat_rupees |= strstr(e, "rupees") != NULL;
        }
    }
    if (g_settings.cheat_hearts) {
        int m = max_hp();
        if (F<int16_t>(HP) > 0 && F<int16_t>(HP) < m) F<int16_t>(HP) = (int16_t)m;  // (0 = dying/respawning: leave it)
    }
    if (g_settings.cheat_ammo) refill_ammo();
    if (g_settings.cheat_rupees && F<uint32_t>(RUPEES) != 9999) F<uint32_t>(RUPEES) = 9999;
}

extern "C" bool menu_page_head(const char *section, float scale);  // menu.mm
static void player_cheats() {
    if (opt_toggle("Infinite hearts", &g_settings.cheat_hearts, false, "Blocks damage and keeps hearts full."))
        settings_save();
    if (opt_button("Max hearts", "Gives you all 20 hearts and fills them.")) {
        F<uint16_t>(CONTAINERS) = 0x1FF;
        F<uint64_t>(PIECES) = 0xFFFFFFFFull;
        F<int16_t>(HP) = (int16_t)max_hp();
        hud_hearts_refresh();
    }
    if (opt_button("Refill hearts", "Refills health to full.")) F<int16_t>(HP) = (int16_t)max_hp();
    if (opt_toggle("Infinite rupees", &g_settings.cheat_rupees, false, "Rupees stay at 9999.")) settings_save();
    static char wallet[12];
    if (!opt_text_editing("Rupees")) snprintf(wallet, sizeof wallet, "%u", F<uint32_t>(RUPEES));
    if (g_settings.cheat_rupees) opt_disable_next();
    if (opt_text("Rupees", wallet, sizeof wallet, NULL, "Enter the wallet amount from 0 to 9999.")) {
        char *end;
        long amount = strtol(wallet, &end, 10);
        if (end != wallet && *end == 0) F<uint32_t>(RUPEES) = (uint32_t)std::clamp(amount, 0L, 9999L);
    }
}

static void combat_cheats() {
    if (!GA(SWORD_CHARGE_DELAY_SITE)) opt_disable_next();
    if (opt_toggle("Instant sword charge", &g_settings.cheat_charge, false,
                   GA(SWORD_CHARGE_DELAY_SITE) ? "Hold the sword button to charge instantly. Release it to spin."
                                              : "Available with game version 1.0.0."))
        settings_save();
    if (opt_toggle("Infinite ammo", &g_settings.cheat_ammo, false,
                   "Bombs, arrows and Magic Powder never run out, for any bag you already have."))
        settings_save();
    if (opt_button("Refill ammo", "Refills bombs, arrows and Magic Powder for bags you already own."))
        refill_ammo();
    if (opt_button("Max ammo capacity", "Upgrades bombs and arrows to 60 and Magic Powder to 40, then fills them. "
                                        "Only for bags you already have.")) {
        F<uint8_t>(UPGRADES) |= 0x38;  // bits 3-5: powder 40, bombs 60, arrows 60
        refill_ammo();
    }
    if (opt_toggle("Long-range Hookshot", &g_settings.cheat_hookshot, false, "The Hookshot latches onto any surface."))
        settings_save();
}

static void movement_cheats() {
    if (opt_toggle("Double jump", &g_settings.cheat_double_jump, false,
                   "Jump with Roc's Feather, then tap Jump on screen or ZL on the controller for a second boost.")) {
        if (g_settings.cheat_double_jump) g_settings.cheat_moon_jump = false;
        settings_save();
    }
    if (opt_toggle("Moon jump", &g_settings.cheat_moon_jump, false,
                   "Hold Jump on screen or ZL on the controller to rise, even without Roc's Feather. Release to fall.")) {
        if (g_settings.cheat_moon_jump) g_settings.cheat_double_jump = false;
        settings_save();
    }
    {  // save+0x555D: the follower (verified: setting it spawns that companion at the next screen / room load)
        static const char *const names[] = {LN("None"), LN("BowWow"), LN("Marin"), LN("Ghost"),
                                             LN("Flying Rooster")};
        int cur = F<uint8_t>(0x555D);
        if (cur < 0 || cur > 4) cur = 0;
        if (opt_choice("Companion", &cur, names, 5, 0,
                       "Pick who follows Link. They show up after the next screen change. Some story events expect a "
                       "certain companion."))
            F<uint8_t>(0x555D) = (uint8_t)cur;
    }
}

struct CatalogItem { int id; std::string symbol; const char *label; };
static std::vector<CatalogItem> catalog;
static bool catalog_read;

extern "C" void cheats_on_open(void) {
    catalog.clear();
    catalog_read = false;
}

static void read_catalog() {
    catalog_read = true;
    static constexpr const char *path = "region_common/datasheets/Items.gsheet";
    std::string data;
    size_t size = 0;
    if (const uint8_t *p = rando_built_file(path, &size))
        data.assign((const char *)p, size);
    else {
        char override_path[2048];
        std::string file = rando_romfs_override(path, override_path, sizeof override_path)
                               ? override_path : std::string(g_romfs_dir) + "/" + path;
        std::ifstream source(file, std::ios::binary);
        data.assign(std::istreambuf_iterator<char>(source), {});
    }
    if (data.empty()) return;
    try {
        const auto sheet = rando::GSheet::parse(data);
        for (const auto &row : sheet.values) {
            const auto *id = rando::gfield(row, "itemID");
            const auto *symbol = rando::gfield(row, "symbol");
            if (!id || id->kind != rando::GValue::Int || !symbol || symbol->kind != rando::GValue::String) continue;
            // AddItem has additional prerequisites for event-only and seed-specific rows. Offer IDs already
            // supported by the save editor, using the active game's sheet as the catalog.
            auto name = std::find_if(std::begin(kItems), std::end(kItems), [&](ItemName item) { return item.id == id->i; });
            if (name != std::end(kItems) && std::none_of(catalog.begin(), catalog.end(), [&](const auto &item) { return item.id == id->i; }))
                catalog.push_back({id->i, symbol->s, name->name});
        }
    } catch (const std::exception &e) {
        LOG("[cheats] item catalog: %s\n", e.what());
    }
}

static std::string lowercase(std::string value) {
    for (char &ch : value) ch = (char)std::tolower((unsigned char)ch);
    return value;
}

static void item_cheats() {
    if (!catalog_read) read_catalog();
    if (catalog.empty()) { ImGui::TextDisabled("%s", L("The item catalog is unavailable.")); return; }
    static char query[64];
    static int item_id = -1, count = 1, index = -1;
    opt_text("Search items", query, sizeof query, "Name or ID", "Search item names, game symbols or numeric IDs.");
    std::string needle = lowercase(query);
    std::vector<const CatalogItem *> matches;
    std::vector<const char *> names;
    int selection = -1;
    for (const auto &item : catalog) {
        const char *label = L(item.label);
        if (lowercase(label).find(needle) == std::string::npos && lowercase(item.symbol).find(needle) == std::string::npos &&
            std::to_string(item.id) != needle)
            continue;
        if (item.id == item_id) selection = (int)names.size();
        matches.push_back(&item);
        names.push_back(label);
    }
    if (names.empty()) { ImGui::TextDisabled("%s", L("No matching items.")); return; }
    if (selection < 0) selection = 0;
    opt_choice("Item", &selection, names.data(), (int)names.size(), -1, "The item to add through the game's inventory.");
    item_id = matches[selection]->id;
    opt_int("Count", &count, 1, 99, 1, 1, "%d", "How many items to add.");
    const bool indexed = (item_id >= 44 && item_id <= 49) || item_id == 114 || item_id == 115 || item_id == 117 || item_id == 126;
    if (indexed) opt_int("Index", &index, -1, item_id <= 49 ? 9 : 99, 1, -1, "%d",
                         "Dungeon number or item variant. Any uses the game's default.", "Any");
    if (opt_button("Give item", "Adds the selected item to the active save.")) {
        int idx = indexed ? index : -1;
        if (item_id >= 44 && item_id <= 49 && idx >= 1 && idx <= 8) --idx;
        give_item_request(item_id, count, idx);
    }
}

#ifdef __ANDROID__
extern "C" void menu_open_save_editor(void);
#endif
extern "C" void cheats_draw(float scale) {
    if (!game_in_play()) {
        ImGui::TextDisabled("%s", L("Load a save to use cheats."));
        return;
    }
    opt_begin("##cheats", scale);
    bool head = menu_page_head("Awakenowlink Cheats", scale);
    static const char *const tabs[] = {LN("Player"), LN("Combat"), LN("Movement"), LN("Inventory")};
    static void (*const draw[])() = {player_cheats, combat_cheats, movement_cheats, item_cheats};
    static int tab;
    opt_choice("Category", &tab, tabs, 4, 0, "Choose the settings to show.");
    opt_section(tabs[tab]);
#ifdef __ANDROID__
    if (opt_button("Save Editor", "Edit the active save.")) menu_open_save_editor();
#endif
    draw[tab]();
    if (head) opt_list_end();
    opt_end();
}
