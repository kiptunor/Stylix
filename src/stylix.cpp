#include "stylix.h"
#include "../assets/IconsFontAwesome6.h"
#include "styleManager.h"
#include "themeEditor.h"
#include "theme_IO.h"
#include "ui_preview.h"

#include <GLFW/glfw3.h>
#include <ImGuiFileDialog.h>
#include <cstdio>














namespace Stylix
{

static const char *WINDOW_TITLE            = "Stylix - ImGui Theme Editor";

static bool        showSaveDialog          = false;
static bool        showOpenDialog          = false;
static bool        showLoadReferenceDialog = false;
static bool        showAboutDialog         = false;

// If editing/making a theme, update the title to show the current theme name and unsaved changes
void               UpdateWindowTitle(const ThemeContext &ctx)
{
    std::string title = WINDOW_TITLE;
    if(!ctx.currentThemeName.empty())
        title += " - " + ctx.currentThemeName;

    if(ctx.isDirty)
        title += " *";

    GLFWwindow *window = glfwGetCurrentContext();
    if(window)
        glfwSetWindowTitle(window, title.c_str());
}

void Initialize(ThemeContext &ctx)
{
    ctx.defaultStyle         = ImGui::GetStyle(); // Save the default editor style
    ctx.currentStyle         = ImGuiStyle();
    ctx.reference.savedStyle = ImGuiStyle();
    ctx.currentThemeName     = "Untitled";
    ctx.isDirty              = false;
    StyleManager::CreateDefaultTheme(ctx.currentStyle);
    ctx.reference.savedStyle                 = ctx.currentStyle;
    ctx.reference.name                       = "Reference";
    PreviewUI::trigger_initial_style_Setting = true;
}

void RenderMainUI(ThemeContext &ctx)
{
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize, ImGuiCond_Always);

    ImGui::Begin("Stylix", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_MenuBar);

    if(ImGui::BeginMenuBar())
    {
        if(ImGui::BeginMenu(ICON_FA_FILE " File"))
        {
            if(ImGui::MenuItem(ICON_FA_FILE " New Theme"))
            {
                StyleManager::CreateDefaultTheme(ctx.currentStyle);
                ctx.currentThemeName = "Untitled";
                ctx.isDirty          = false;
            }
            if(ImGui::MenuItem(ICON_FA_FILE_EXPORT " Save Theme"))
            {
                IGFD::FileDialogConfig config;
                config.path  = ".";
                config.flags = ImGuiFileDialogFlags_HideColumnType;
                ImGuiFileDialog::Instance()->OpenDialog("SaveStyleFD", "Save Style to file", ".imst", config);
            }

            if(ImGui::MenuItem(ICON_FA_FILE_IMPORT " Load Theme"))
            {
                IGFD::FileDialogConfig config;
                config.path  = ".";
                config.flags = ImGuiFileDialogFlags_HideColumnType;
                ImGuiFileDialog::Instance()->OpenDialog("LoadStyleFD", "Load Style from file", ".imst", config);
            }

            ImGui::Separator();
            if(ImGui::MenuItem(ICON_FA_RIGHT_FROM_BRACKET " Exit"))
                exit(0);

            ImGui::EndMenu();
        }

        if(ImGui::BeginMenu("Reference"))
        {
            if(ImGui::MenuItem(ICON_FA_BOOKMARK " Save Reference"))
            {
                ctx.reference.savedStyle = ctx.currentStyle;
                ctx.reference.name       = "Current";
            }
            if(ImGui::MenuItem(ICON_FA_ARROW_ROTATE_LEFT " Revert to Reference"))
                ctx.currentStyle = ctx.reference.savedStyle;

            ImGui::Separator();
            if(ImGui::MenuItem(ICON_FA_FOLDER_OPEN " Load Reference..."))
                showLoadReferenceDialog = true;

            ImGui::EndMenu();
        }

        if(ImGui::BeginMenu("Presets"))
        {
            if(ImGui::MenuItem(ICON_FA_MOON " Dark"))
            {
                StyleManager::ApplyDarkPreset(ctx.currentStyle);
                ctx.isDirty = true;
            }
            if(ImGui::MenuItem(ICON_FA_SUN " Light"))
            {
                StyleManager::ApplyLightPreset(ctx.currentStyle);
                ctx.isDirty = true;
            }
            if(ImGui::MenuItem(ICON_FA_PALETTE " Classic"))
            {
                StyleManager::ApplyClassicPreset(ctx.currentStyle);
                ctx.isDirty = true;
            }
            if(ImGui::MenuItem(ICON_FA_MOON " Moonlight"))
            {
                StyleManager::ApplyMoonlightPreset(ctx.currentStyle);
                ctx.isDirty = true;
            }

            ImGui::EndMenu();
        }

        if(ImGui::BeginMenu("Help"))
        {
            if(ImGui::MenuItem(ICON_FA_QUESTION " About Stylix"))
                showAboutDialog = true;

            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }

    if(showAboutDialog)
    {
        if(ImGui::Begin("About Stylix", &showAboutDialog, 0))
        {
            ImGui::Text("Stylix v1.0.0");
            ImGui::Separator();
            ImGui::Text("Dear ImGui Theme Editor and Maker for Linux");
            ImGui::Text("Built with Dear ImGui %s", IMGUI_VERSION);
            ImGui::Separator();
        }
        ImGui::End();
        //showAboutDialog = false;
    }

    if(showLoadReferenceDialog)
    {
        ThemeIO::ShowOpenDialog();
        std::string path = ThemeIO::GetOpenDialogResult();
        if(!path.empty())
        {
            // ThemeIO::LoadTheme(path, ctx.reference.savedStyle, ctx.reference.name);
            showLoadReferenceDialog = false;
        }
        else if(!ImGui::IsPopupOpen("Open Theme"))
            showLoadReferenceDialog = false; // Dialog was closed without opening
    }

    if(ImGuiFileDialog::Instance()->Display("SaveStyleFD", 0, ImVec2(700, 500), ImVec2(FLT_MAX, FLT_MAX)))
    {
        if(ImGuiFileDialog::Instance()->IsOk())
        {
            std::string filePathName = ImGuiFileDialog::Instance()->GetFilePathName();

            // Export the style to the specified file
            PreviewUI::ExportStyle(filePathName);
        }
        ImGuiFileDialog::Instance()->Close();
    }

    if(ImGuiFileDialog::Instance()->Display("LoadStyleFD", 0, ImVec2(700, 500), ImVec2(FLT_MAX, FLT_MAX)))
    {
        if(ImGuiFileDialog::Instance()->IsOk())
        {
            std::string filePathName = ImGuiFileDialog::Instance()->GetFilePathName();

            // Import and set the style from file
            PreviewUI::ImportStyleFromFile(filePathName);
        }
        ImGuiFileDialog::Instance()->Close();
    }

    const float MIN_PANEL_WIDTH = 280.0f;
    float       panelWidth      = ImGui::GetContentRegionAvail().x * 0.35f;

    if(panelWidth < MIN_PANEL_WIDTH)
        panelWidth = MIN_PANEL_WIDTH;
    if(panelWidth > 400.0f)
        panelWidth = 400.0f;

    ImVec2 availSize   = ImGui::GetContentRegionAvail();
    float  editorWidth = availSize.x * 0.35f;

    if(editorWidth < 280.0f)
        editorWidth = 210.0f;
    if(editorWidth > 400.0f)
        editorWidth = 410.0f;

    ImGui::BeginChild("EditorPanel", ImVec2(editorWidth, availSize.y), 0, ImGuiWindowFlags_HorizontalScrollbar);
    ThemeEditor::RenderEditor(ctx.defaultStyle, ctx.currentStyle, ctx.isDirty);
    ImGui::EndChild();

    ImGui::SameLine();

    PreviewUI::RenderPreview(ctx.currentStyle);

    UpdateWindowTitle(ctx);

    ImGui::End();
}

void Shutdown(ThemeContext &ctx)
{
    IM_UNUSED(ctx);
}

} // namespace Stylix