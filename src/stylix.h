#pragma once

#include "imgui.h"
#include <string>














namespace Stylix
{

struct StyleReference
{
    ImGuiStyle  savedStyle;
    std::string name;
};

struct ThemeContext
{
    ImGuiStyle     defaultStyle;
    ImGuiStyle     currentStyle;
    StyleReference reference;
    std::string    currentThemeName;
    bool           isDirty;
};

void Initialize(ThemeContext &ctx);
void RenderMainUI(ThemeContext &ctx);
void Shutdown(ThemeContext &ctx);

} // namespace Stylix