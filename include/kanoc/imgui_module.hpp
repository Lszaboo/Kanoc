#pragma once

#include "imgui.h"
#include <string>
#include <vulkan/vulkan_core.h>
#include "kanoc/glfw_module.hpp"
#include "kanoc/jsonfile.hpp"
#include "kanoc/vk_module.hpp"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"

class ImGuiModule{
    public:
        // fields
        ImGui_ImplVulkan_InitInfo initInfo = {};
        VkDescriptorPool pool = {VK_NULL_HANDLE};
        ImGuiIO* io = nullptr;
        ImGuiStyle* style = nullptr;

        // functions
        void Init(GLFWModule &glfw, VkModule &vk, const std::string& workingPath, bool multisample=false);
        void initDesriptorPool(VkModule &vk);
        void Load(JSONFile& f);

        float getGuiScale();
        void setGuiScale(float scale);

        void beginFrame();
        void endFrame();
        void RecordRenderCommands(uint32_t &frameIndex, VkModule &vk);
        void recreateImGui(VkModule &vk);

        void Save(JSONFile& f);
        void Destroy(VkModule &vk);

        void InitAndLoad(GLFWModule& glfw, VkModule& vk, const std::string& workingPath, JSONFile& f, bool multisample=false);
        void SaveAndDestroy(JSONFile& f, VkModule& vk);

        void updateSettingsGui();

    protected:
        ImFont* textFont;
        ImFont* iconFont;

        float guiScale;
        std::vector<float> guiScaleOptions;
        std::vector<std::string> guiScaleOptionNames;
};
