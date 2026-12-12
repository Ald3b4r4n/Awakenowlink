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
    // SDL's monotonic clock keeps moving even when input is idle.
    double seconds = SDL_GetTicksNS() * 1e-9;
    float t = (float)fmod(seconds, 3600.);
    // Sample a wind-driven surface in perspective. Only the sun path catches
    // warm specular highlights. The rest reflects blue sky and dark troughs.
    auto sat = [](float v) { return fmaxf(0, fminf(1, v)); };
    auto grid = [&](int cols, int rows, auto sample) {
        dl->PrimReserve(cols*rows*6, (cols+1)*(rows+1));
        const unsigned base = dl->_VtxCurrentIdx;
        const ImVec2 uv = ImGui::GetFontTexUvWhitePixel();
        for (int j=0; j<=rows; ++j) {
            for (int i=0; i<=cols; ++i) {
                ImVec2 pos;
                ImU32 color = sample(float(i)/cols, float(j)/rows, pos);
                dl->PrimWriteVtx(pos, uv, color);
                if (!i || !j) continue;
                unsigned b = base + j*(cols+1) + i, a = b-cols-2;
                dl->PrimWriteIdx(a); dl->PrimWriteIdx(a+1); dl->PrimWriteIdx(b);
                dl->PrimWriteIdx(a); dl->PrimWriteIdx(b); dl->PrimWriteIdx(b-1);
            }
        }
    };
    grid(86, 124, [&](float u, float v, ImVec2 &pos) {
        float x=1130+542*u, y=177+v*(214+v*318);
        pos=point(x,y);
        float shore = 1130+76*sat((y-380)/230);
        float mask = sat((x-shore)/56)*sat((y-177)/25)*sat((709-y)/82);
        mask *= 1-sat((222-y)/16)*sat((1350-x)/40);
        float z=v*535;
        float swell=sinf(.024f*x+.061f*z-1.36f*t);
        float slope=.47f*sinf(.043f*x+.33f*z-2.15f*t+1.5f*swell)
                   +.33f*sinf(.071f*x-.48f*z+2.96f*t)
                   +.20f*sinf(.129f*x+.51f*z+1.87f*t);
        float dx=(x-1423+18*swell)/(53+v*75);
        float glint=sat(1-dx*dx)*sat((slope-.31f)*1.8f)*(1-.82f*v);
        glint *= glint;
        float sky=sat(slope*.7f+.3f);
        float alpha=mask*(.25f*fabsf(slope)+.72f*glint);
        return IM_COL32((int)(16+79*sky+159*glint), (int)(60+116*sky+51*glint),
                        (int)(83+115*sky-43*glint), (int)(255*alpha));
    });
    for (int i=0; i<3; ++i) {
        float x = 946 + (float)fmod(seconds*(20+i*5)+278*i, 838.);
        float y = 120 + i*12;
        float fade = fminf(1,(x-946)/100);
        for (int j=-4; j<=4; ++j) {
            float r = 21 + 8*cosf(j*1.6f+i);
            for (int layer=0; layer<3; ++layer)
                dl->AddEllipseFilled(point(x+18*j,y+5*sinf(j*2.f)),ImVec2((r+layer*4)*k,(r*.48f+layer*2)*k),
                                     IM_COL32(255,226,207,(int)(33*fade)),0,16);
        }
    }
    // Small separate leaf clusters pivot around their stems.
    const float stems[][2] = {{572,340},{606,300},{703,322},{668,359},{1017,346},{1090,316},
                              {1125,363},{1067,371},{585,467},{724,514},{980,480},{1081,534}};
    for (auto &stem : stems) {
        float x=stem[0], y=stem[1];
        float wind=.48f*sinf(t*1.8f-x*.014f)+.18f*sinf(t*3.3f+y);
        for (int j=-1; j<=1; ++j) {
            float angle=wind+j*.87f;
            float len=10.f+j;
            auto leaf=point(x+len*sinf(angle),y-len*cosf(angle));
            dl->AddEllipseFilled(leaf, ImVec2(5*k,len*k), j==1 ? IM_COL32(193,196,82,178) :
                                 IM_COL32(92,144,79,200),angle,12);
        }
    }
    // Project the rotating lantern through haze. A smooth radial falloff
    // avoids hard triangle edges and a bright seam across the tower.
    float spin = (float)fmod(seconds * .93, 6.283185307);
    float reach = cosf(spin), facing = sinf(spin);
    float pulse = .5f + .5f*facing;
    ImVec2 lamp=point(857,205);
    if (fabsf(reach) > .025f) {
        grid(28, 22, [&](float u, float v, ImVec2 &pos) {
            float side=2*v-1, spread=13+u*112;
            pos=point(857+1000*u*reach,205+u*124*facing+side*spread);
            float core=1-side*side;
            float haze=core*core*(.36f+.64f*core*core);
            float energy=haze*fabsf(reach)*(1-u)*(1-u)*(.43f+.21f*pulse);
            return IM_COL32(255,226,157,(int)(255*energy));
        });
    }
    float flash=pulse*pulse*pulse*pulse;
    for (int i=20;i>0;--i) {
        float r=i*.05f;
        float intensity=(1-r)*(.5f+flash+.025f*sinf(7*t));
        dl->AddCircleFilled(lamp,(11+r*(64+59*flash))*k,
                            IM_COL32(255,182,56,(int)(intensity*21)),48);
    }
    dl->AddCircleFilled(lamp,(8+6*flash)*k,IM_COL32(255,252,215,(int)(125+128*flash)),32);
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
    if (!contain) coast(dl, size, crop);
}

inline void heading(ImFont *font, ImVec2 at, float s, float width, ImTextureID logo, float aspect) {
    if (logo) {
        float w = fminf(442*s, width), h = w/aspect;
        float x = fmaxf(18*s, at.x + (325*s-w)*.5f), y = 150*s-h*.5f;
        ImDrawList *dl = ImGui::GetWindowDrawList();
        dl->AddImage(logo, ImVec2(x+2*s,y+4*s), ImVec2(x+w+2*s,y+h+4*s),
                     ImVec2(0,0), ImVec2(1,1), IM_COL32(0,15,12,170));
        dl->AddImage(logo, ImVec2(x,y), ImVec2(x+w,y+h));
        return;
    }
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
    if (!strcmp(id, "##play_main")) {
        dl->AddRect(ImVec2(at.x+4*s,at.y+4*s), ImVec2(end.x-4*s,end.y-4*s),
                    IM_COL32(185,130,52,205), 12*s, 0, 1.5f*s);
        for (int side=0; side<2; ++side) {
            float x = side ? end.x : at.x;
            float y=at.y+25*s, r=11*s;
            dl->AddQuadFilled(ImVec2(x-r,y),ImVec2(x,y-r),ImVec2(x+r,y),ImVec2(x,y+r),edge);
            dl->AddQuadFilled(ImVec2(x-r*.6f,y),ImVec2(x,y-r*.6f),ImVec2(x+r*.6f,y),ImVec2(x,y+r*.6f),fill);
            dl->AddCircleFilled(ImVec2(x,y),2*s,edge);
        }
    } else if (!strcmp(id, "##settings_main")) {
        ImVec2 c(at.x+26*s,at.y+25*s);
        dl->AddCircle(c,7*s,edge,24,4*s);
        for (int i=0;i<8;i++) {
            float x=cosf(i*.785398f)*s, y=sinf(i*.785398f)*s;
            dl->AddLine(ImVec2(c.x+7*x,c.y+7*y),ImVec2(c.x+12*x,c.y+12*y),edge,4*s);
        }
    } else if (!strcmp(id, "##about_main")) {
        ImVec2 c(at.x+26*s,at.y+25*s);
        dl->AddCircle(c,10*s,edge,24,2*s);
        dl->AddCircleFilled(ImVec2(c.x,c.y-4*s),1.6f*s,edge);
        dl->AddLine(c,ImVec2(c.x,c.y+6*s),edge,2.5f*s);
    }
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
