#include "themeEditor.h"
#include "plog_includes.h"
#include <cfloat>
#include <cstdio>
#include <cstring>














#define IM_CLAMP(V, MN, MX) ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))
// clang-format off
const char *colorLabels[] =
{
    "Text",
    "TextDisabled",
    "WindowBg",
    "ChildBg",
    "PopupBg",
    "Border",
    "BorderShadow",
    "FrameBg",
    "FrameBgHovered",
    "FrameBgActive",
    "TitleBg",
    "TitleBgActive",
    "TitleBgCollapsed",
    "MenuBarBg",
    "ScrollbarBg",
    "ScrollbarGrab",
    "ScrollbarGrabHovered",
    "ScrollbarGrabActive",
    "CheckMark",
    "CheckboxSelectedBg",
    "SliderGrab",
    "SliderGrabActive",
    "Button",
    "ButtonHovered",
    "ButtonActive",
    "Header",
    "HeaderHovered",
    "HeaderActive",
    "Separator",
    "SeparatorHovered",
    "SeparatorActive",
    "ResizeGrip",
    "ResizeGripHovered",
    "ResizeGripActive",
    "InputTextCursor",
    "TabHovered",
    "Tab",
    "TabSelected",
    "TabSelectedOverline",
    "TabDimmed",
    "TabDimmedSelected",
    "TabDimmedSelectedOverline",
    "PlotLines",
    "PlotLinesHovered",
    "PlotHistogram",
    "PlotHistogramHovered",
    "TableHeaderBg",
    "TableBorderStrong",
    "TableBorderLight",
    "TableRowBg",
    "TableRowBgAlt",
    "TextLink",
    "TextSelectedBg",
    "TreeLines",
    "DragDropTarget",
    "DragDropTargetBg",
    "UnsavedMarker",
    "NavCursor",
    "NavWindowingHighlight",
    "NavWindowingDimBg",
    "ModalWindowDimBg"
};
// clang-format on


struct ImageViewerData
{
    ImU32  ImageBgColor = IM_COL32(100, 100, 100, 255);
    ImU32  GridColor    = IM_COL32(255, 255, 255, 100);
    bool   GridEnabled  = true;
    bool   ViewReset    = true;
    ImVec2 ViewOffset; // in image space
    float  Zoom    = 10.0f;
    float  ZoomMin = 1.0f;
    float  ZoomMax = 10000.0f;
};


namespace ThemeEditor
{

static EditorCategory s_currentCategory = EditorCategory::Sizes;
static const char    *s_categoryNames[] = { "Sizes", "Colors", "Fonts", "Rendering" };

static bool           ColorEditor(const char *label, ImVec4 *color, bool heading = false)
{
    ImVec4 col     = *color;
    bool   changed = false;
    char   buf[64];

    char   id[256];
    snprintf(id, sizeof(id), "%s", label);
    if(ImGui::ColorEdit4(id, (float *)&col, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_AlphaPreviewHalf | ImGuiColorEditFlags_NoSidePreview))
    {
        *color  = col;
        changed = true;
    }

    return changed;
}

static void StyleEditFloat(const char *label, float *value, float min = 0.0f, float max = 0.0f, const char *format = "%.0f")
{
    // ImGui::Text("%s", label);
    // ImGui::SameLine(120.0f);
    // ImGui::PushItemWidth(-1.0f);
    float temp = *value;
    char  id[256];
    snprintf(id, sizeof(id), "%s", label);
    if(ImGui::SliderFloat(id, &temp, min, max, format))
    {
        // Enforce minimum values for critical style parameters
        if(strcmp(label, "GrabMinSize") == 0 && temp < 1.0f)
            temp = 1.0f;

        *value = temp;
    }
    // ImGui::PopItemWidth();
}

static void StyleEditVec2(const char *label, ImVec2 *value, float min = 0.0f, float max = 0.0f)
{
    ImVec2 temp = *value;
    char   id[256];
    snprintf(id, sizeof(id), "%s", label);
    if(ImGui::SliderFloat2(id, (float *)&temp, min, max > min ? max : FLT_MAX, "%.02f"))
    {
        *value = temp;
    }
}

static void StyleEditDirection(const char *label, ImGuiDir direction)
{
    
}

static void ImageViewer_DrawOptions(ImageViewerData *data)
{
    ImGui::SetNextItemShortcut(ImGuiKey_G, ImGuiInputFlags_Tooltip); // | ImGuiInputFlags_RouteGlobal
    ImGui::Checkbox("Grid", &data->GridEnabled);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.0f);
    float zoom_100 = data->Zoom * 100.0f;
    if(ImGui::DragFloat("##Zoom", &zoom_100, 5.0f, data->ZoomMin * 100.0f, data->ZoomMax * 100.0f, "%.0f%%", ImGuiSliderFlags_AlwaysClamp))
        data->Zoom = zoom_100 / 100.0f;
}

static void ImageViewer_DrawCanvas(ImageViewerData *data, ImVec2 canvas_size, ImTextureRef image_tex_ref, int image_w, int image_h)
{
    ImGuiIO         &io          = ImGui::GetIO();
    ImGuiPlatformIO &platform_io = ImGui::GetPlatformIO();
    ImDrawList      *draw_list   = ImGui::GetWindowDrawList();
    IM_ASSERT(canvas_size.x >= 0.0f && canvas_size.y >= 0.0f);

    // Layout canvas
    ImGui::InvisibleButton("##Canvas", canvas_size);
    ImVec2 canvas_min = ImGui::GetItemRectMin();
    ImVec2 canvas_max = ImGui::GetItemRectMax();

    if(data->ViewReset)
        data->ViewOffset = ImVec2((canvas_size.x * 0.5f / data->Zoom) - 0.5f, (canvas_size.y * 0.5f / data->Zoom) - 0.5f); // Add half a pixel padding

    data->ViewReset = false;

    // Handle inputs
    if(ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY))
        if(io.MouseWheel != 0.0f)
            data->Zoom = IM_CLAMP(data->Zoom * (1.0f + io.MouseWheel * 0.10f), data->ZoomMin, data->ZoomMax);

    float zoom = data->Zoom; // (float)(int)ViewZoom;

    if(ImGui::IsItemActive() && ImGui::IsMouseDragging(0))
    {
        data->ViewOffset.x -= io.MouseDelta.x / zoom;
        data->ViewOffset.y -= io.MouseDelta.y / zoom;
    }

    // Display image
    ImVec2 image_min, image_max;
    image_min.x = (float)(int)((canvas_min.x - (data->ViewOffset.x * zoom)) + (canvas_size.x * 0.5f));
    image_min.y = (float)(int)((canvas_min.y - (data->ViewOffset.y * zoom)) + (canvas_size.y * 0.5f));
    image_max.x = (float)(int)(image_min.x + image_w * zoom);
    image_max.y = (float)(int)(image_min.y + image_h * zoom);
    draw_list->PushClipRect(canvas_min, canvas_max, true);
    draw_list->AddRectFilled(image_min, image_max, data->ImageBgColor);
    if(platform_io.DrawCallback_SetSamplerNearest != NULL)
        draw_list->AddCallback(platform_io.DrawCallback_SetSamplerNearest);

    draw_list->AddImage(image_tex_ref, image_min, image_max);

    if(platform_io.DrawCallback_SetSamplerLinear != NULL)
        draw_list->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear);

    draw_list->AddRect(ImVec2(canvas_min.x - 0.0f, canvas_min.y - 0.0f), ImVec2(canvas_max.x + 0.0f, canvas_max.y + 0.0f), IM_COL32(255, 255, 255, 255));

    // Display grid lines for visible pixels
    if(data->GridEnabled && zoom > 6.0f)
    {
        const float step = (float)zoom;

        for(int px = (int)((canvas_min.x - image_min.x) / step); px <= (int)((canvas_max.x - image_min.x) / step); px++)
            draw_list->AddLineV(image_min.x + px * step, canvas_min.y, canvas_max.y, data->GridColor, 1.0f);

        for(int py = (int)((canvas_min.y - image_min.y) / step); py <= (int)((canvas_max.y - image_min.y) / step); py++)
            draw_list->AddLineH(canvas_min.x, canvas_max.x, image_min.y + py * step, data->GridColor, 1.0f);
    }
    draw_list->PopClipRect();
}

static const char *GetTreeLinesFlagsName(ImGuiTreeNodeFlags flags)
{
    if(flags == ImGuiTreeNodeFlags_DrawLinesNone)
        return "DrawLinesNone";
    if(flags == ImGuiTreeNodeFlags_DrawLinesFull)
        return "DrawLinesFull";
    if(flags == ImGuiTreeNodeFlags_DrawLinesToNodes)
        return "DrawLinesToNodes";
    return "";
}

void RenderEditor(const ImGuiStyle &defaultStyle, ImGuiStyle &style, bool &dirty)
{
    IM_UNUSED(dirty);

    // Ensure editor uses default style
    ImGuiStyle currentStyle = ImGui::GetStyle();
    ImGui::GetStyle()       = defaultStyle;

    ImGui::Text("Theme Editor");
    ImGui::Separator();

    for(int i = 0; i < 4; i++)
    {
        if(i > 0)
            ImGui::SameLine();
        if(ImGui::RadioButton(s_categoryNames[i], (int *)&s_currentCategory, i))
            s_currentCategory = (EditorCategory)i;
    }

    ImGui::Separator();

    switch(s_currentCategory)
    {
    case EditorCategory::Sizes:
        RenderSizesPanel(style, dirty);
        break;
    case EditorCategory::Colors:
        RenderColorsPanel(style, dirty);
        break;
    case EditorCategory::Fonts:
        RenderFontsPanel(style, dirty);
        break;
    case EditorCategory::Rendering:
        RenderRenderingPanel(style, dirty);
        break;
    }

    // Restore the style (preview will override it if needed)
    ImGui::GetStyle() = currentStyle;
}

void RenderSizesPanel(ImGuiStyle &style, bool &dirty)
{
    IM_UNUSED(dirty);

    if(ImGui::CollapsingHeader("Padding/Spacing", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditVec2("WindowPadding", &style.WindowPadding, 0.0f, 50.0f);
        StyleEditVec2("FramePadding", &style.FramePadding, 0.0f, 50.0f);
        StyleEditVec2("ItemSpacing", &style.ItemSpacing, 0.0f, 50.0f);
        StyleEditVec2("ItemInnerSpacing", &style.ItemInnerSpacing, 0.0f, 50.0f);
    }

    if(ImGui::CollapsingHeader("Rounding", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditFloat("WindowRounding", &style.WindowRounding, 0.0f, 50.0f);
        StyleEditFloat("ChildRounding", &style.ChildRounding, 0.0f, 50.0f);
        StyleEditFloat("FrameRounding", &style.FrameRounding, 0.0f, 50.0f);
        StyleEditFloat("PopupRounding", &style.PopupRounding, 0.0f, 50.0f);
        StyleEditFloat("GrabRounding", &style.GrabRounding, 0.0f, 50.0f);
    }

    if(ImGui::CollapsingHeader("Borders", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditFloat("WindowBorderSize", &style.WindowBorderSize, 0.0f, 10.0f);
        StyleEditFloat("ChildBorderSize", &style.ChildBorderSize, 0.0f, 10.0f);
        StyleEditFloat("PopupBorderSize", &style.PopupBorderSize, 0.0f, 10.0f);
        StyleEditFloat("FrameBorderSize", &style.FrameBorderSize, 0.0f, 10.0f);
    }

    if(ImGui::CollapsingHeader("Layout", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditVec2("WindowMinSize", &style.WindowMinSize, 1.0f, 1000.0f);
        StyleEditVec2("ButtonTextAlign", &style.ButtonTextAlign, 0.0f, 1.0f);
        StyleEditVec2("SelectableTextAlign", &style.SelectableTextAlign, 0.0f, 1.0f);
    }

    if(ImGui::CollapsingHeader("Scrollbar", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditFloat("ScrollbarSize", &style.ScrollbarSize, 0.0f, 40.0f);
        StyleEditFloat("ScrollbarRounding", &style.ScrollbarRounding, 0.0f, 10.0f);
        StyleEditFloat("ScrollbarPadding", &style.ScrollbarPadding, 0.0f, 10.0f);
    }

    if(ImGui::CollapsingHeader("Tabs", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditFloat("TabBorderSize", &style.TabBorderSize, 0.0f, 14.0f);
        StyleEditFloat("TabBarBorderSize", &style.TabBarBorderSize, 0.0f, 6.0f);
        StyleEditFloat("TabBarOverlineSize", &style.TabBarOverlineSize, 0.0f, 10.0f);
        StyleEditFloat("TabMinWidthBase", &style.TabMinWidthBase, 0.0f, 80.0f);
        StyleEditFloat("TabMinWidthShrink", &style.TabMinWidthShrink, 0.0f, 10.0f);
        StyleEditFloat("TabCloseButtonMinWidthSelected", &style.TabCloseButtonMinWidthSelected, 0.0f, 80.0f);
        StyleEditFloat("TabCloseButtonMinWidthUnselected", &style.TabCloseButtonMinWidthUnselected, 0.0f, 80.0f);
        StyleEditFloat("TabRounding", &style.TabRounding, 0.0f, 28.0f);
    }

    if(ImGui::CollapsingHeader("Tables", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditVec2("CellPadding", &style.CellPadding, 1.0f, 30.0f);
        StyleEditVec2("TableAngledHeadersTextAlign", &style.TableAngledHeadersTextAlign, 1.0f, 30.0f);
        StyleEditFloat("TableAngledHeadersAngle", &style.TableAngledHeadersAngle, 1.0f, 30.0f);
    }

    if(ImGui::CollapsingHeader("Trees", ImGuiTreeNodeFlags_DefaultOpen))
    {
        bool combo_open = ImGui::BeginCombo("TreeLinesFlags", GetTreeLinesFlagsName(style.TreeLinesFlags));
        if(combo_open)
        {
            const ImGuiTreeNodeFlags options[] = { ImGuiTreeNodeFlags_DrawLinesNone, ImGuiTreeNodeFlags_DrawLinesFull, ImGuiTreeNodeFlags_DrawLinesToNodes };
            for(ImGuiTreeNodeFlags option : options)
                if(ImGui::Selectable(GetTreeLinesFlagsName(option), style.TreeLinesFlags == option))
                    style.TreeLinesFlags = option;

            ImGui::EndCombo();
        }
        StyleEditFloat("TreeLinesSize", &style.TreeLinesSize, 0.0f, 5.0f);
        StyleEditFloat("TreeLinesRounding", &style.TreeLinesRounding, 0.0f, 20.0f);
    }

    if(ImGui::CollapsingHeader("Windows", ImGuiTreeNodeFlags_DefaultOpen))
    {
        StyleEditVec2("WindowTitleAlign", &style.WindowTitleAlign, 0.00f, 1.00f);
        StyleEditFloat("WindowBorderHoverPadding", &style.WindowBorderHoverPadding, 1.0f, 20.0f);
        int window_menu_button_position = style.WindowMenuButtonPosition + 1;
        if(ImGui::Combo("WindowMenuButtonPosition", (int*)&window_menu_button_position, "None\0Left\0Right\0"))
            style.WindowMenuButtonPosition = (ImGuiDir)(window_menu_button_position - 1);
    }
}

void RenderColorsPanel(ImGuiStyle &style, bool &dirty)
{
    IM_UNUSED(dirty);

    static bool showAll = true;

    ImGui::Checkbox("Show all colors", &showAll);
    ImGui::Separator();

    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 2));



    // int colorCount = sizeof(colorLabels) / sizeof(colorLabels[0]);
    for(int i = 0; i < ImGuiCol_COUNT; i++)
    {
        // PLOG_DEBUG << "Color count: " << i;
        if(showAll || i < 15)
            ColorEditor(colorLabels[i], &style.Colors[i], true);
    }

    ImGui::PopStyleVar(2);
}

void RenderFontsPanel(ImGuiStyle &style, bool &dirty)
{
    IM_UNUSED(style);
    IM_UNUSED(dirty);

    ImFont *currentFont = ImGui::GetFont();
    if(currentFont)
    {
        ImGui::Text("Current Font: %s", currentFont->GetDebugName());
        ImGui::Text("Font Size: %.1f", currentFont->LegacySize);
    }
    ImGui::Separator();

    ImFontAtlas *atlas = ImGui::GetIO().Fonts;
    if(atlas->IsBuilt())
    {
        if(ImGui::CollapsingHeader("Font Atlas", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::Text("Texture Size: %d x %d", atlas->TexData->Width, atlas->TexData->Height);

            static float           scale       = 1.25f;

            // ImGui::SliderFloat("Texture Scale", &scale, 0.5f, 4.0f);

            float                  atlasWidth  = (float)atlas->TexData->Width;
            float                  atlasHeight = (float)atlas->TexData->Height;

            // ImGui::BeginChild("##texture_preview", ImVec2(0, 300), true, ImGuiWindowFlags_None | ImGuiWindowFlags_HorizontalScrollbar);

            // ImGui::Image(atlas->TexID, ImVec2(atlasWidth * scale, atlasHeight * scale), ImVec2(0, 0), ImVec2(1, 1), ImVec4(1, 1, 1, 1), ImVec4(1, 1, 1, 0.5f));

            static ImageViewerData image_viewer;
            ImVec2                 canvas_size(ImGui::GetContentRegionAvail().x, atlasHeight * 2.4f);
            ImageViewer_DrawOptions(&image_viewer);
            ImageViewer_DrawCanvas(&image_viewer, canvas_size, atlas->TexID, (int)atlasWidth, (int)atlasHeight);

            // ImGui::EndChild();
        }
    }

    if(ImGui::CollapsingHeader("Fonts##uid", ImGuiTreeNodeFlags_DefaultOpen))
    {
        for(int i = 0; i < atlas->Fonts.Size; i++)
        {
            ImFont *font = atlas->Fonts[i];
            if(font)
            {
                const char *name = font->GetDebugName();
                ImGui::Text("%d: %s (%.1fpx)", i, name, font->LegacySize);
            }
        }
    }

    ImGui::Separator();
    ImGui::TextWrapped("To add more fonts, load them via ImGui::GetIO().Fonts->AddFontFromFileTTF() before creating the window.");
}

void RenderRenderingPanel(ImGuiStyle &style, bool &dirty)
{
    IM_UNUSED(style);
    IM_UNUSED(dirty);

    if(ImGui::CollapsingHeader("Anti-aliasing", ImGuiTreeNodeFlags_DefaultOpen))
    {
        float aa = ImGui::GetIO().FontGlobalScale;
        ImGui::Text("Global Scale: %.1f", aa);
        ImGui::SameLine();
        if(ImGui::Button("Reset##aa"))
            ImGui::GetIO().FontGlobalScale = 1.0f;
    }

    if(ImGui::CollapsingHeader("Curves", ImGuiTreeNodeFlags_DefaultOpen))
    {
        float curveTol = 0.25f;
        ImGui::Text("Tessellation Tol: %.3f", curveTol);
    }

    if(ImGui::CollapsingHeader("Debug", ImGuiTreeNodeFlags_DefaultOpen))
        ImGui::Text("Debug: None");
}

} // namespace ThemeEditor