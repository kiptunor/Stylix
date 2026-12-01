#pragma once

#include <imgui.h>














namespace Stylix
{

class StyleManager
{
  public:
    static void        CreateDefaultTheme(ImGuiStyle &style);
    static void        ApplyDarkPreset(ImGuiStyle &style);
    static void        ApplyLightPreset(ImGuiStyle &style);
    static void        ApplyClassicPreset(ImGuiStyle &style);
    static void        ApplyMoonlightPreset(ImGuiStyle &style);
    static void        CopyStyle(const ImGuiStyle &src, ImGuiStyle &dst);
};

} // namespace Stylix