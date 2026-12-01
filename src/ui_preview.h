#pragma once

#include <imgui.h>
#include <string>














namespace PreviewUI
{

extern bool trigger_initial_style_Setting;

void        RenderPreview(ImGuiStyle &style);
void        ExportStyle(std::string filename);
void        ImportStyleFromFile(std::string filename);

} // namespace PreviewUI