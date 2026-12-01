#include "ui_preview.h"
#include "plog_includes.h"


#include <imgui_styles.h>

namespace PreviewUI
{

static bool        s_showDemo           = true;

static bool        trigger_style_export = false;
static std::string style_filename;

static bool        trigger_style_import = false;
static std::string import_filename;

bool               trigger_initial_style_Setting = false;














void               RenderPreview(ImGuiStyle &style)
{
    ImGui::BeginChild("PreviewPanel", ImVec2(0, 0), true, ImGuiWindowFlags_None);

    ImGui::Text("Live Preview - Moonlight Theme Demo");
    ImGui::Separator();


    // Save current style
    ImGuiStyle originalStyle = ImGui::GetStyle();

    // Apply edited style only for this preview
    if(ImGui::IsItemEdited() || trigger_initial_style_Setting)
        ImGui::GetStyle() = style;


    if(trigger_style_export)
    {
        ImGui::SaveStylesTo(style_filename.c_str()); // The powerful feature
        trigger_style_export = false;
    }

    if(trigger_style_import)
    {
        ImGui::LoadStyleFrom(import_filename.c_str()); // The powerful feature
        style                = ImGui::GetStyle();
        trigger_style_import = false;
    }

    // Show the complete ImGui demo window from the moonlightUI folder
    ImGui::ShowDemoWindow(&s_showDemo);

    // Restore original style
    if(ImGui::IsItemEdited() || trigger_initial_style_Setting)
        ImGui::GetStyle() = originalStyle;

    ImGui::EndChild();
}

void ExportStyle(std::string filename)
{
    trigger_style_export = true;
    style_filename       = filename;
}

void ImportStyleFromFile(std::string filename)
{
    trigger_style_import = true;
    import_filename      = filename;
}

} // namespace PreviewUI