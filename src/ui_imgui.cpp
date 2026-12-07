#include "ui_imgui.h"

#include <imgui.h>
#include <imgui_impl_xsdk.h>


extern "C" int iptv_imgui_init(void)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.IniFilename = nullptr;

    ImGui::StyleColorsDark();
    ImGuiStyle &style = ImGui::GetStyle();
    style.FontSizeBase = 19.0f;
    style.WindowRounding = 7.0f;
    style.FrameRounding = 4.0f;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.055f, 0.067f, 0.09f, 0.94f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.09f, 0.12f, 1.0f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.72f, 0.02f, 0.07f, 1.0f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.90f, 0.04f, 0.08f, 1.0f);

    if (!ImGui_ImplXsdk_Init()) {
        ImGui::DestroyContext();
        return 0;
    }
    return 1;
}

extern "C" int iptv_imgui_frame(uint32_t width, uint32_t height, int current_screen, const char *section, const INPUT_GAMEPAD *gamepad)
{
    if (gamepad != nullptr)
        ImGui_ImplXsdk_ProcessGamepad(gamepad);
    ImGui_ImplXsdk_NewFrame(width, height);
    ImGui::NewFrame();

    int requested_screen = -1;

    ImGui::SetNextWindowPos(ImVec2(42.0f, 18.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2((float)width - 84.0f, 76.0f), ImGuiCond_Always);
    ImGui::Begin("##iptv_status", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoInputs |
        ImGuiWindowFlags_NoFocusOnAppearing);
    ImGui::TextColored(ImVec4(0.91f, 0.04f, 0.08f, 1.0f), "XBOX IPTV");
    ImGui::SameLine();
    ImGui::TextDisabled("| %s", section != nullptr ? section : "INICIO");
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(42.0f, 104.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2((float)width - 84.0f, 62.0f), ImGuiCond_Always);
    ImGui::Begin("##iptv_navigation", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
    const char *labels[] = { "INICIO", "TV AO VIVO", "MINHAS LISTAS", "FAVORITOS", "AJUSTES" };
    const int screens[] = { 0, 1, 2, 3, 4 };
    const float available = ImGui::GetContentRegionAvail().x;
    const float button_width = (available - 4.0f * ImGui::GetStyle().ItemSpacing.x) / 5.0f;
    for (int i = 0; i < 5; ++i) {
        if (i != 0)
            ImGui::SameLine();
        if (current_screen == screens[i])
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.02f, 0.07f, 1.0f));
        if (ImGui::Button(labels[i], ImVec2(button_width, 38.0f)))
            requested_screen = screens[i];
        if (current_screen == screens[i])
            ImGui::PopStyleColor();
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplXsdk_RenderDrawData(ImGui::GetDrawData());
    return requested_screen;
}

extern "C" void iptv_imgui_shutdown(void)
{
    ImGui_ImplXsdk_Shutdown();
    ImGui::DestroyContext();
}
