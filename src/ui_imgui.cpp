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

extern "C" void iptv_imgui_frame(uint32_t width, uint32_t height, const IptvUiModel *model, const INPUT_GAMEPAD *gamepad, int *requested_screen_out, int *action_out, int *selected_item_out)
{
    if (gamepad != nullptr)
        ImGui_ImplXsdk_ProcessGamepad(gamepad);
    ImGui_ImplXsdk_NewFrame(width, height);
    ImGui::NewFrame();

    int requested_screen = -1;
    int action = 0;
    int selected_item = model != nullptr ? model->selected : 0;
    const int current_screen = model != nullptr ? model->screen : 0;
    const char *section = model != nullptr && model->heading != nullptr ? model->heading : "INICIO";

    ImGui::SetNextWindowPos(ImVec2(24.0f, 18.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2((float)width - 48.0f, 82.0f), ImGuiCond_Always);
    ImGui::Begin("##iptv_header", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing);
    ImGui::TextColored(ImVec4(0.91f, 0.04f, 0.08f, 1.0f), "XBOX IPTV");
    ImGui::SameLine();
    ImGui::TextDisabled("| %s", section);
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 205.0f);
    ImGui::TextDisabled("CONTROLE XBOX 360");
    const char *labels[] = { "INICIO", "TV AO VIVO", "MINHAS LISTAS", "FAVORITOS", "AJUSTES" };
    const int screens[] = { 0, 1, 2, 3, 4 };
    const float available = ImGui::GetContentRegionAvail().x;
    const float button_width = (available - 4.0f * ImGui::GetStyle().ItemSpacing.x) / 5.0f;
    for (int i = 0; i < 5; ++i) {
        if (i != 0)
            ImGui::SameLine();
        if (current_screen == screens[i])
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.02f, 0.07f, 1.0f));
        if (ImGui::Button(labels[i], ImVec2(button_width, 32.0f)))
            requested_screen = screens[i];
        if (current_screen == screens[i])
            ImGui::PopStyleColor();
    }
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2(24.0f, 112.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2((float)width - 48.0f, (float)height - 136.0f), ImGuiCond_Always);
    ImGui::Begin("##iptv_content", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings);
    ImGui::TextColored(ImVec4(0.91f, 0.04f, 0.08f, 1.0f), "%s",
        model != nullptr && model->heading != nullptr ? model->heading : "INICIO");
    if (model != nullptr && model->status != nullptr && model->status[0] != '\0') {
        ImGui::SameLine();
        ImGui::TextDisabled("| %s", model->status);
    }
    ImGui::Separator();

    if (current_screen == 0) {
        ImGui::Text("Sua central de entretenimento");
        ImGui::TextDisabled("Escolha uma seção para continuar.");
        ImGui::Spacing();
        if (ImGui::Button("TV AO VIVO", ImVec2(210.0f, 64.0f))) requested_screen = 1;
        ImGui::SameLine();
        if (ImGui::Button("MINHAS LISTAS USB", ImVec2(240.0f, 64.0f))) requested_screen = 2;
        ImGui::SameLine();
        if (ImGui::Button("FAVORITOS", ImVec2(210.0f, 64.0f))) requested_screen = 3;
        ImGui::SameLine();
        if (ImGui::Button("AJUSTES", ImVec2(180.0f, 64.0f))) requested_screen = 4;
        ImGui::Spacing();
        ImGui::TextDisabled("Listas M3U/M3U8 e favoritos são mantidos nos dispositivos USB.");
    } else {
        ImGui::BeginChild("##iptv_items", ImVec2(0.0f, -64.0f), true);
        if (model != nullptr && model->item_count > 0 && model->items != nullptr) {
            for (int i = 0; i < model->item_count; ++i) {
                if (selected_item == i)
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.02f, 0.07f, 1.0f));
                if (ImGui::Button(model->items[i] != nullptr ? model->items[i] : "(sem nome)",
                    ImVec2(-1.0f, 42.0f))) {
                    selected_item = i;
                    action = 1;
                }
                if (selected_item == i)
                    ImGui::PopStyleColor();
            }
        } else {
            ImGui::TextDisabled("Nenhum item para mostrar nesta seção.");
        }
        ImGui::EndChild();

        if (current_screen == 1) {
            if (ImGui::Button("BAIXAR / ATUALIZAR CATÁLOGO", ImVec2(300.0f, 42.0f))) action = 3;
        } else if (current_screen == 2) {
            if (ImGui::Button("ABRIR / SELECIONAR", ImVec2(230.0f, 42.0f))) action = 1;
            ImGui::SameLine();
            if (ImGui::Button("ATUALIZAR USB", ImVec2(190.0f, 42.0f))) action = 3;
        } else if (current_screen == 3 || current_screen == 5) {
            if (ImGui::Button(current_screen == 3 ? "REMOVER FAVORITO" : "ADICIONAR AOS FAVORITOS",
                ImVec2(260.0f, 42.0f))) action = 2;
            if (current_screen == 5) {
                ImGui::SameLine();
                if (ImGui::Button("RECARREGAR LISTA", ImVec2(220.0f, 42.0f))) action = 3;
            }
        } else if (current_screen == 4) {
            if (ImGui::Button("ATUALIZAR STATUS DA REDE", ImVec2(280.0f, 42.0f))) action = 3;
        }
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplXsdk_RenderDrawData(ImGui::GetDrawData());
    if (requested_screen_out != nullptr) *requested_screen_out = requested_screen;
    if (action_out != nullptr) *action_out = action;
    if (selected_item_out != nullptr) *selected_item_out = selected_item;
}

extern "C" void iptv_imgui_shutdown(void)
{
    ImGui_ImplXsdk_Shutdown();
    ImGui::DestroyContext();
}
