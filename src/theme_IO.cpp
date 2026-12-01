#include "theme_IO.h"



#include <cstdio>
#include <cstdlib>
#include <fstream>














static bool FileExists(const std::string &path)
{
    std::ifstream file(path);
    return file.good();
}

static std::string s_lastOpenPath;
static char        s_inputBuffer[256] = "";
static bool        s_saveDialogOpen   = false;
static bool        s_openDialogOpen   = false;
static std::string s_saveResult       = "";
static std::string s_openResult       = "";



std::string        ThemeIO::GetSaveDialogResult()
{
    std::string result = s_saveResult;
    if(!s_saveDialogOpen)
        s_saveResult = ""; // Clear result when dialog is closed
    
    return result;
}

void ThemeIO::ShowOpenDialog()
{
    if(!s_openDialogOpen)
    {
        s_openDialogOpen = true;
        s_openResult     = "";
        ImGui::OpenPopup("Open Theme");
    }

    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(400, 200), ImGuiCond_Appearing);

    if(ImGui::BeginPopupModal("Open Theme", NULL, ImGuiWindowFlags_NoResize))
    {
        ImGui::Text("Enter theme file path:");
        ImGui::InputText("##openpath", s_inputBuffer, sizeof(s_inputBuffer));

        if(!s_lastOpenPath.empty())
            ImGui::Text("(Default: %s)", s_lastOpenPath.c_str());
        

        ImGui::Separator();

        if(ImGui::Button("Open"))
        {
            std::string path = s_inputBuffer;
            if(path.empty() && !s_lastOpenPath.empty())
                path = s_lastOpenPath;
            

            if(!path.empty() && FileExists(path))
            {
                s_lastOpenPath = path;
                s_openResult   = path;
                ImGui::CloseCurrentPopup();
                s_openDialogOpen = false;
            }
        }

        ImGui::SameLine();

        if(ImGui::Button("Cancel"))
        {
            s_openResult = "";
            ImGui::CloseCurrentPopup();
            s_openDialogOpen = false;
        }

        ImGui::EndPopup();
    }
}

std::string ThemeIO::GetOpenDialogResult()
{
    std::string result = s_openResult;
    if(!s_openDialogOpen)
        s_openResult = ""; // Clear result when dialog is closed
    
    return result;
}