#include "kanoc/settings_window.hpp"

#include "imgui.h"

void SettingsWindow::Load(){
    jfile.name = "Settings";
    jfile.Load("kanoc_settings.json");
}

bool SettingsWindow::BeginUpdate(){
    return ImGui::Begin("Settings");
}

void SettingsWindow::EndUpdate(){
    ImGui::End();
}

void SettingsWindow::Save(){
    jfile.Save("kanoc_settings.json");
}
