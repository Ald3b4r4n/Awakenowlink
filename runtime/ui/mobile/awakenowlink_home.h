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

// Positions are in the public wallpaper's original 1672 x 941 canvas.
inline void coast(ImDrawList *dl, ImVec2 size, ImVec2 crop) {
    float k = size.x / (1672.f * (1 - 2 * crop.x));
    auto point = [&](float x, float y) { return ImVec2((x - 1672*crop.x)*k, (y - 941*crop.y)*k); };
    float t = (float)ImGui::GetTime();
    // Different wavelengths break up the reflected sunlight as the swells pass.
    for (int i = 0; i < 112; ++i) {
        float phase = t * (1.1f + .11f*(i%7)) + i*2.4f;
        float y = 224 + (i*97 % 470) + 2*sinf(phase);
        float x = 1190 + (i*137 % 468) + 8*cosf(phase*.65f);
        float glow = .5f + .5f*sinf(phase);
        float len = (4 + i%17) * (.5f+glow);
        bool sun = fabsf(x-1425) < 84 + .13f*(y-224);
        ImU32 tint = sun ? IM_COL32(255,221,143,(int)(110*glow)) : IM_COL32(169,239,240,(int)(48*glow));
        dl->AddLine(point(x-len,y),point(x+len,y+.8f*sinf(phase)),tint,k*(1+i%3*.55f));
    }
    // Soft cloud banks drift behind the distant islands, clear of the lantern.
    for (int i=0; i<3; ++i) {
        float x = 983 + fmodf(t*(3+i)+237*i, 800.f);
        float y = 111 + i*17;
        for (int j=-4; j<=4; ++j) {
            float r = 13 + 6*cosf(j*1.6f+i);
            for (int layer=0; layer<4; ++layer)
                dl->AddEllipseFilled(point(x+14*j,y+3*sinf(j*2.f)),ImVec2((r+layer*3)*k,(r*.41f+layer*1.5f)*k),
                                     IM_COL32(255,225,199,10),0,16);
        }
    }
    // Small separate leaf clusters pivot around their stems.
    const float stems[][2] = {{572,340},{606,300},{703,322},{668,359},{1017,346},{1090,316},
                              {1125,363},{1067,371},{585,467},{724,514},{980,480},{1081,534}};
    for (auto &stem : stems) {
        float x=stem[0], y=stem[1];
        float wind=.22f*sinf(t*1.8f-x*.014f)+.09f*sinf(t*3.3f+y);
        for (int j=-1; j<=1; ++j) {
            float angle=wind+j*.87f;
            float len=7.f+j;
            auto leaf=point(x+len*sinf(angle),y-len*cosf(angle));
            dl->AddEllipseFilled(leaf, ImVec2(4*k,len*k), j==1 ? IM_COL32(193,196,82,178) :
                                 IM_COL32(92,144,79,200),angle,12);
        }
    }
    float pulse=.5f+.38f*sinf(t*1.68f)+.12f*sinf(t*3.7f);
    ImVec2 lamp=point(857,205);
    for (int i=10;i>0;--i)
        dl->AddCircleFilled(lamp,(6+i*6)*k*(.85f+.22f*pulse),IM_COL32(255,188,54,(int)(4+12*pulse)),40);
    dl->AddCircleFilled(lamp, (8+3*pulse)*k, IM_COL32(255,253,205,(int)(90+150*pulse)),24);
}

inline void artwork(ImDrawList *dl, ImTextureID image, int width, int height, ImVec2 size, bool contain) {
    ImVec2 crop = artwork_crop(width, height, size);
    dl->AddImage(image, ImVec2(0, 0), size, crop, ImVec2(1 - crop.x, 1 - crop.y),
                 contain ? IM_COL32(70, 88, 84, 255) : IM_COL32_WHITE);
    if (contain) {
        ImVec2 at = artwork_fit_origin(width, height, size);
        dl->AddImage(image, at, ImVec2(size.x - at.x, size.y - at.y));
    }
    if (!contain && width == 1672 && height == 941) coast(dl, size, crop);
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

inline void about(ImVec2 size, float scale, ImFont *title, ImFont *body, const char *close_label) {
    if (!ImGui::IsPopupOpen("##about_app")) return;
    float s = fminf(scale, fminf(size.x/800, size.y/520));
    ImGui::SetNextWindowPos(ImVec2(size.x*.5f,size.y*.5f),ImGuiCond_Always,ImVec2(.5f,.5f));
    ImGui::SetNextWindowSize(ImVec2(718*s,448*s));
    ImGui::PushStyleColor(ImGuiCol_ModalWindowDimBg,IM_COL32(2,16,20,161));
    if (ImGui::BeginPopupModal("##about_app",nullptr,ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                               ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings)) {
        ImDrawList *dl=ImGui::GetWindowDrawList();
        ImVec2 origin=ImGui::GetWindowPos();
        auto p=[&](float x,float y){return ImVec2(origin.x+x*s,origin.y+y*s);};
        dl->AddRectFilled(p(6,6),p(712,442),IM_COL32(7,38,36,255),28*s);
        dl->AddRect(p(7,7),p(711,441),edge,27*s,0,2*s);
        dl->AddRect(p(13,13),p(705,435),IM_COL32(225,196,119,68),22*s);
        dl->AddCircleFilled(p(93,95),46*s,IM_COL32(20,76,63,255),48);
        dl->AddCircle(p(93,95),46*s,edge,48,2*s);
        text(dl,title,39*s,p(68,70),ink,"AR",53*s);
        text(dl,body,19*s,p(163,42),mint,"AWAKENOWLINK   /   ANDROID",470*s);
        text(dl,title,48*s,p(161,64),IM_COL32(255,227,158,255),"Antônio Rafael",500*s);
        text(dl,body,24*s,p(163,121),ink,"Software developer",480*s);
        dl->AddLine(p(49,171),p(669,171),IM_COL32(215,184,113,112),s);
        auto line=[&](float y,const char *label,const char *detail){
            dl->AddCircleFilled(p(55,y+15),3*s,edge);
            text(dl,body,24*s,p(72,y),ink,label,146*s);
            text(dl,body,23*s,p(233,y),IM_COL32(185,218,204,255),detail,429*s);
        };
        line(196,"Android","Mobile apps with Kotlin and Flutter");
        line(243,"Desktop","Software in C#, Python and C++");
        line(290,"Web","Websites and web applications");
        if (action("##site","Portfolio",body,p(48,355),s,226*s,true))
            SDL_OpenURL("https://www.antoniorafael.com.br/");
        if (action("##github","GitHub",body,p(288,355),s,186*s,false))
            SDL_OpenURL("https://github.com/Ald3b4r4n");
        if (action("##return",close_label,body,p(488,355),s,181*s,false) ||
            ImGui::IsKeyPressed(ImGuiKey_Escape) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor();
}
}  // namespace awakenowlink
