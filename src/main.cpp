#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>



#include <GLFW/glfw3.h>

#include <limits>



#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../assets/FA6FreeSolidFontData.h"
#include "../assets/IconsFontAwesome6.h"
#include "../assets/Tauri_Regular.ttf.h"

#include "plog_includes.h"
#include "stylix.h"














#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
#endif

#define FONT_AWESOME_ICON_SIZE 18

static void glfw_error_callback(int error, const char *description)
{
    PLOG_ERROR << "GLFW Error: " << error << ": " << description;
}

int main(int argc, char **argv)
{
    static plog::ColorConsoleAppender<plog::TxtFormatter> consoleAppender;
    plog::init(plog::verbose, &consoleAppender);
    // plog::init(plog::debug, "Hello.txt");


    if(!glfwInit())
    {
        PLOG_FATAL << "Failed to initialize GLFW !";
        return 1;
    }

    glfwSetErrorCallback(glfw_error_callback);

    const char *glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

#if __APPLE__
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(1280, 720, "Stylix - ImGui Theme Editor", nullptr, nullptr);
    if(window == nullptr)
    {
        PLOG_FATAL << "Failed to create GLFW window !";
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // ==========================
    // FONT SYSTEM (Stylix FIXED)
    // ==========================

    ImFontConfig ui_font_config;
    ui_font_config.FontDataOwnedByAtlas = false;
    io.Fonts->AddFontFromMemoryTTF((void *)Tauri_Regular, Tauri_Regular_len, 19.0f, &ui_font_config);

    ImFontConfig IconConfig             = {};
    IconConfig.MergeMode                = true;
    IconConfig.PixelSnapH               = true;

    static const ImWchar icon_ranges[]  = { 0xE000, 0xF8FF, 0 };

    // Better icon font
    static const ImWchar icons_ranges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
    ImFontConfig         icons_config;
    icons_config.MergeMode            = true;
    icons_config.PixelSnapH           = true;
    icons_config.FontDataOwnedByAtlas = false;
    float size                        = FONT_AWESOME_ICON_SIZE;

    icons_config.GlyphMaxAdvanceX     = std::numeric_limits<float>::max();
    icons_config.RasterizerMultiply   = 1.0f;
    icons_config.OversampleH          = 2;
    icons_config.OversampleV          = 1;
    icons_config.GlyphRanges          = icons_ranges;

    io.Fonts->AddFontFromMemoryCompressedTTF((void *)fa_solid_900_compressed_data, fa_solid_900_compressed_size, size, &icons_config, icons_ranges);

    // If icon font not found or loaded, we can still proceed with the base font, but some icons will be missing. You may want to log this or provide a fallback.
    if(!io.Fonts->Fonts.back())
        PLOG_ERROR << "Failed to load icon font. Some icons may not display correctly.";


    ImGui::StyleColorsDark();

    // Save the default editor style
    ImGuiStyle           defaultEditorStyle = ImGui::GetStyle();

    Stylix::ThemeContext ctx;
    Stylix::Initialize(ctx);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    ImVec4 clear_color = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);

    while(!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        Stylix::RenderMainUI(ctx);

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    Stylix::Shutdown(ctx);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}