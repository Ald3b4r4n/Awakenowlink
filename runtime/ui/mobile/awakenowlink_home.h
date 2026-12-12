#pragma once

#include "imgui.h"

namespace awakenowlink {

inline constexpr ImU32 ink = IM_COL32(235, 248, 242, 255);
inline constexpr ImU32 muted = IM_COL32(155, 187, 176, 255);
inline constexpr ImU32 mint = IM_COL32(123, 239, 185, 255);
inline constexpr ImU32 edge = IM_COL32(213, 171, 86, 255);

inline void text(ImDrawList *dl, ImFont *font, float size, ImVec2 p, ImU32 color, const char *label, float width) {
    float measured = font->CalcTextSizeA(size, 1e8f, 0, label).x;
    if (measured > width) size *= width / measured;
    dl->AddText(font, size, p, color, label);
}

inline void background(ImDrawList *dl, ImVec2 size, float s) {
    dl->AddRectFilledMultiColor(ImVec2(0, 0), size, IM_COL32(10, 26, 25, 255), IM_COL32(20, 57, 47, 255),
                               IM_COL32(8, 27, 25, 255), IM_COL32(6, 17, 21, 255));
    ImVec2 center(size.x * 0.78f, size.y * 0.48f);
    for (int ring = 1; ring <= 7; ++ring) {
        dl->AddCircle(center, ring * 64 * s, IM_COL32(120, 224, 178, 21), 80, s);
    }
    dl->AddLine(ImVec2(center.x, 0), ImVec2(center.x, size.y), IM_COL32(120, 224, 178, 19), s);
    dl->AddLine(ImVec2(size.x * 0.52f, center.y), ImVec2(size.x, center.y), IM_COL32(120, 224, 178, 19), s);
}

inline ImVec2 artwork_crop(int width, int height, ImVec2 size) {
    float panel = size.x / size.y, source = (float)width / height;
    return ImVec2(source > panel ? (1 - panel / source) * 0.5f : 0,
                  panel > source ? (1 - source / panel) * 0.5f : 0);
}

inline void artwork_shade(ImDrawList *dl, ImVec2 size) {
    ImU32 left = IM_COL32(6, 22, 21, 234), right = IM_COL32(6, 22, 21, 198), clear = IM_COL32(6, 22, 21, 0);
    dl->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(size.x * 0.53f, size.y), left, clear, clear, left);
    dl->AddRectFilledMultiColor(ImVec2(size.x * 0.68f, 0), size, clear, right, right, clear);
    dl->AddRectFilledMultiColor(ImVec2(0, size.y * 0.72f), size, clear, clear, left, left);
}

inline ImVec2 artwork_fit_origin(int width, int height, ImVec2 size) {
    float scale = size.x / width < size.y / height ? size.x / width : size.y / height;
    return ImVec2((size.x - width * scale) * 0.5f, (size.y - height * scale) * 0.5f);
}

inline void artwork(ImDrawList *dl, ImTextureID image, int width, int height, ImVec2 size, bool contain) {
    ImVec2 crop = artwork_crop(width, height, size);
    dl->AddImage(image, ImVec2(0, 0), size, crop, ImVec2(1 - crop.x, 1 - crop.y),
                 contain ? IM_COL32(70, 88, 84, 255) : IM_COL32_WHITE);
    if (contain) {
        ImVec2 at = artwork_fit_origin(width, height, size);
        dl->AddImage(image, at, ImVec2(size.x - at.x, size.y - at.y));
    }
    artwork_shade(dl, size);
}

inline void heading(ImFont *font, ImVec2 at, float s, float width) {
    ImDrawList *dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(ImVec2(at.x, at.y), ImVec2(at.x + 44 * s, at.y + 4 * s), mint, 2 * s);
    text(dl, font, 80 * s, ImVec2(at.x, at.y + 18 * s), IM_COL32(255, 229, 154, 255), "Awakenowlink", width);
}

inline bool action(const char *id, const char *label, ImFont *font, ImVec2 at, float s, float width,
                   bool primary, bool enabled = true) {
    ImGui::SetCursorScreenPos(at);
    ImGui::BeginDisabled(!enabled);
    bool pressed = ImGui::InvisibleButton(id, ImVec2(width, 50 * s), ImGuiButtonFlags_EnableNav);
    bool hot = ImGui::IsItemHovered() || ImGui::IsItemFocused();
    ImVec2 end(at.x + width, at.y + 50 * s);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImU32 fill = primary && enabled ? (hot ? IM_COL32(255, 241, 183, 255) : IM_COL32(246, 209, 122, 255)) : IM_COL32(20, 46, 42, 255);
    dl->AddRectFilled(ImVec2(at.x, at.y+4*s), ImVec2(end.x, end.y+4*s), IM_COL32(0,0,0,100), 16*s);
    dl->AddRectFilled(at, end, fill, 16*s);
    if (primary && enabled) {
        ImVec2 a(at.x+18*s, at.y+15*s);
        dl->AddTriangleFilled(a, ImVec2(a.x+16*s,a.y+10*s), ImVec2(a.x,a.y+20*s), IM_COL32(13,54,42,255));
    }
    dl->AddRect(at, end, hot && enabled ? ink : edge, 16 * s, 0, 2*s);
    ImU32 color = !enabled ? muted : primary ? IM_COL32(9, 34, 30, 255) : ink;
    text(dl, font, 27 * s, ImVec2(at.x + 46 * s, at.y + 8 * s), color, label, width - 62 * s);
    ImGui::EndDisabled();
    return pressed;
}

inline void video_card(ImDrawList *dl, ImFont *font, ImVec2 at, float s, float width, const char *title) {
    ImVec2 end(at.x + width, at.y + 326 * s);
    dl->AddRectFilled(at, end, IM_COL32(9, 47, 39, 229), 23 * s);
    dl->AddRect(at, end, edge, 23 * s, 0, s);
    text(dl, font, 35 * s, ImVec2(at.x + 24 * s, at.y + 15 * s), ink, title, width - 48 * s);
}

inline bool video_row(const char *id, const char *label, const char *value, ImFont *font, ImVec2 at, float s,
                      float width, bool enabled = true) {
    ImGui::SetCursorScreenPos(at);
    ImGui::BeginDisabled(!enabled);
    bool pressed = ImGui::InvisibleButton(id, ImVec2(width, 51 * s), ImGuiButtonFlags_EnableNav);
    bool hot = ImGui::IsItemHovered() || ImGui::IsItemFocused();
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImVec2 end(at.x + width, at.y + 51 * s);
    dl->AddRectFilled(at, end, hot && enabled ? IM_COL32(32, 70, 58, 255) : IM_COL32(21, 49, 44, 255), 9 * s);
    text(dl, font, 24 * s, ImVec2(at.x + 13 * s, at.y + 10 * s), enabled ? ink : muted, label, width * 0.59f - 18 * s);
    float vx = at.x + width * 0.62f;
    text(dl, font, 24 * s, ImVec2(vx, at.y + 10 * s), enabled ? mint : muted, value, end.x - vx - 30 * s);
    float x = end.x - 15 * s, y = at.y + 25 * s;
    dl->AddLine(ImVec2(x - 4 * s, y - 5 * s), ImVec2(x + s, y), muted, 1.5f * s);
    dl->AddLine(ImVec2(x + s, y), ImVec2(x - 4 * s, y + 5 * s), muted, 1.5f * s);
    ImGui::EndDisabled();
    return pressed;
}
}  // namespace awakenowlink
