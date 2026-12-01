#pragma once

#include <imgui.h>
#include <string>














namespace ThemeIO
{


void        ShowOpenDialog();
std::string GetSaveDialogResult();
std::string GetOpenDialogResult();
// void        SaveTheme(const std::string &path, const ImGuiStyle &style, const std::string &name);
// void        LoadTheme(const std::string &path, ImGuiStyle &style, std::string &name);

} // namespace ThemeIO