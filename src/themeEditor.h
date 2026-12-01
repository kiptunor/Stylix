#pragma once

#include <imgui.h>














namespace ThemeEditor
{

enum class EditorCategory
{
    Sizes,
    Colors,
    Fonts,
    Rendering
};

void RenderEditor(const ImGuiStyle &defaultStyle, ImGuiStyle &style, bool &dirty);
void RenderSizesPanel(ImGuiStyle &style, bool &dirty);
void RenderColorsPanel(ImGuiStyle &style, bool &dirty);
void RenderFontsPanel(ImGuiStyle &style, bool &dirty);
void RenderRenderingPanel(ImGuiStyle &style, bool &dirty);

} // namespace ThemeEditor