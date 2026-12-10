#include <SDL3/SDL.h>
#include <string>
#include "imgui.h"
#include "imgui_impl_sdlrenderer3.h"
#include "runtime/ui/mobile/awakenowlink_home.h"

int main(int argc, char **argv) {
    if (argc != 7) return 2;
    const bool ready = SDL_strcmp(argv[1], "setup") != 0;
    const bool contain = SDL_strcmp(argv[6], "personal") == 0;
    const ImVec2 screen(1600, 720);
    SDL_Surface *image = SDL_CreateSurface((int)screen.x, (int)screen.y, SDL_PIXELFORMAT_RGBA32);
    if (!image) return 1;
    SDL_Renderer *renderer = SDL_CreateSoftwareRenderer(image);
    if (!renderer) return 1;
    SDL_Surface *wallpaper = SDL_LoadPNG(argv[4]);
    SDL_Texture *wall_texture = wallpaper ? SDL_CreateTextureFromSurface(renderer, wallpaper) : nullptr;
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.DisplaySize = screen;
    io.IniFilename = nullptr;
    ImFont *font = io.Fonts->AddFontFromFileTTF(argv[2], 52.5f);
    ImFont *heading_font = io.Fonts->AddFontFromFileTTF(argv[2], 96.2f);
    if (!font || !heading_font || !ImGui_ImplSDLRenderer3_Init(renderer)) return 1;
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui::NewFrame();
    using namespace awakenowlink;
    if (wall_texture) {
        ImVec2 crop = artwork_crop(wallpaper->w, wallpaper->h, screen);
        SDL_FRect src = {crop.x * wallpaper->w, crop.y * wallpaper->h,
                         (1 - 2 * crop.x) * wallpaper->w, (1 - 2 * crop.y) * wallpaper->h};
        SDL_SetTextureBlendMode(wall_texture, SDL_BLENDMODE_NONE);
        if (contain) SDL_SetTextureColorMod(wall_texture, 70, 88, 84);
        if (!SDL_RenderTexture(renderer, wall_texture, &src, nullptr)) return 1;
        if (contain) {
            ImVec2 at = artwork_fit_origin(wallpaper->w, wallpaper->h, screen);
            SDL_FRect full = {at.x, at.y, screen.x - 2 * at.x, screen.y - 2 * at.y};
            SDL_SetTextureColorMod(wall_texture, 255, 255, 255);
            if (!SDL_RenderTexture(renderer, wall_texture, nullptr, &full)) return 1;
        }
        artwork_shade(ImGui::GetBackgroundDrawList(), screen);
    } else
        background(ImGui::GetBackgroundDrawList(), screen, 1);
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(screen);
    ImGui::Begin("##preview", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground);
    heading(heading_font, ImVec2(90, 120), 1, 1480);
    action("##play", "PLAY", font, ImVec2(90, 280), 1, 325, true, ready);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    text(dl, heading_font, 50, ImVec2(90, 353), ready ? ink : muted, "RANDOMIZER", 290);
    dl->AddRectFilled(ImVec2(408, 361), ImVec2(607, 403), IM_COL32(14, 30, 92, 165), 10);
    dl->AddRect(ImVec2(408, 361), ImVec2(607, 403), IM_COL32(110, 170, 255, 160), 10);
    text(dl, font, 31, ImVec2(438, 361), IM_COL32(246, 232, 176, 255), "New Seed", 149);
    action("##settings", "SETTINGS", font, ImVec2(90, 421), 1, 325, false);
    if (!ready) action("##setup", "SET UP GAME FILES", font, ImVec2(90, 486), 1, 325, false);
    const ImVec2 card(1136, 211);
    video_card(dl, font, card, 1, 404, "Video");
    video_row("##dynamic", "Dynamic resolution", "On", font, ImVec2(1153, 280), 1, 370);
    video_row("##fps", "FPS target", "60 FPS", font, ImVec2(1153, 340), 1, 370);
    video_row("##scaling", "Upscaler", "FSR 1 EASU", font, ImVec2(1153, 400), 1, 370);
    video_row("##smaa", "Anti-aliasing", "Off", font, ImVec2(1153, 460), 1, 370);
    text(dl, font, 24, ImVec2(90, 602), ready ? mint : IM_COL32(255, 184, 102, 255),
         ready ? "Game files ready." : "Set up the game files to play.", 650);
    if (ready) text(dl, font, 23, ImVec2(90, 632), muted, "Nintendo Switch", 650);
    const std::string version = std::string("Android  /  ") + argv[5];
    text(dl, font, 30, ImVec2(1387, 586), ink, version.c_str(), 153);
    text(dl, font, 24, ImVec2(1365, 618), ink, "Check for updates", 175);
    text(dl, font, 24, ImVec2(1410, 653), mint, "Antonio Rafael", 130);
    ImGui::End();
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
    SDL_RenderPresent(renderer);
    bool saved = SDL_SaveBMP(image, argv[3]);
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui::DestroyContext();
    if (wall_texture) SDL_DestroyTexture(wall_texture);
    if (wallpaper) SDL_DestroySurface(wallpaper);
    SDL_DestroyRenderer(renderer);
    SDL_DestroySurface(image);
    return saved ? 0 : 1;
}
