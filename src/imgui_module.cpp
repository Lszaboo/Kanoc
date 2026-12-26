#include "kanoc/imgui_module.hpp"
#include "kanoc/cmd_helpers.hpp"
#include "kanoc/jsonfile.hpp"
#include "kanoc/vk_module.hpp"
#include "kanoc/chk.hpp"
#include "imgui.h"
#include "implot.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"
#include "nlohmann/json_fwd.hpp"
#include <cstddef>
#include <format>
#include <vulkan/vulkan_core.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void ImGuiModule::Init(GLFWModule &glfw, VkModule &vk, const std::string& workingPath, bool multisample){
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot::CreateContext();

    io = &(ImGui::GetIO());
    style = &(ImGui::GetStyle());
    ImGui::StyleColorsClassic();

    style->AntiAliasedLines = false;
    style->AntiAliasedLinesUseTex = false;

    initDesriptorPool(vk);

    // Setup Platform/Renderer bindings
    ImGui_ImplGlfw_InitForVulkan(glfw.window, true);
    initInfo.Instance = vk.vk.instance;
    initInfo.PhysicalDevice = vk.vk.ldevice.physical;
    initInfo.Device = vk.vk.ldevice.handle;
    initInfo.QueueFamily = vk.queue.idx;
    initInfo.Queue = vk.queue.handle;
    initInfo.PipelineCache = VK_NULL_HANDLE;
    initInfo.DescriptorPool = pool;
    initInfo.Allocator = nullptr;
    initInfo.MinImageCount = vk.ssc.swapchainci.minImageCount;
    initInfo.ImageCount = vk.ssc.count;
    initInfo.CheckVkResultFn = chk;
    initInfo.UseDynamicRendering = true;
    initInfo.PipelineInfoMain.PipelineRenderingCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO_KHR,
        .colorAttachmentCount = 1,
        .pColorAttachmentFormats = &vk.ssc.swapchainci.imageFormat,
        .depthAttachmentFormat = vk.ssc.depth.imageci.format,
    };
    if (multisample) {
        initInfo.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_4_BIT;
    }
    ImGui_ImplVulkan_Init(&initInfo);

    std::string textFontPath = workingPath + "/fonts/Roboto.ttf";
    textFont = io->Fonts->AddFontFromFileTTF(textFontPath.c_str(),18);

    std::string iconFontPath = workingPath + "/fonts/MaterialSymbolsRounded.ttf";
    iconFont = io->Fonts->AddFontFromFileTTF(iconFontPath.c_str(),26);
}

void ImGuiModule::Load(JSONFile &f){
    // Disable .ini and load from disk.
    io->IniFilename = nullptr;
    std::string iniStr = f.exists({"imgui", "ini"}) ? f.j["imgui"]["ini"] : "";
    ImGui::LoadIniSettingsFromMemory(iniStr.c_str(), iniStr.size());

    // Load scale from disk.
    guiScaleOptions = {
        0.5, 0.75, 1.0, 1.25, 1.5, 2.0
    };
    for (auto& scale : guiScaleOptions) {
        guiScaleOptionNames.push_back(std::format(
            "{0:.2f}x##SCALES", scale
        ));
    }
    float scale = f.exists({"imgui", "guiScale"}) ? static_cast<float>(f.j["imgui"]["guiScale"]) : 1.0;
    setGuiScale(scale);
}

float ImGuiModule::getGuiScale(){
    return guiScale;
}

void ImGuiModule::setGuiScale(float scale){
    guiScale = scale;
    style->FontScaleDpi = guiScale;
}

void ImGuiModule::initDesriptorPool(VkModule &vk){
    VkDescriptorPoolSize pool_sizes[] = {
        // type                             count
        { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, IMGUI_IMPL_VULKAN_MINIMUM_SAMPLED_IMAGE_POOL_SIZE },
        { VK_DESCRIPTOR_TYPE_SAMPLER, IMGUI_IMPL_VULKAN_MINIMUM_SAMPLER_POOL_SIZE },
    };
    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
    pool_info.maxSets = 0;
    for (VkDescriptorPoolSize& pool_size : pool_sizes)
    pool_info.maxSets += pool_size.descriptorCount;
    pool_info.poolSizeCount = (uint32_t)IM_COUNTOF(pool_sizes);
    pool_info.pPoolSizes = pool_sizes;
    chk(vkCreateDescriptorPool(vk.vk.ldevice.handle, &pool_info, nullptr, &pool));
}

void ImGuiModule::beginFrame(){
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::PushFont(textFont);
}

void ImGuiModule::endFrame(){
    ImGui::PopFont();

    // FIXME: add actual autosaving.
    // if (io->WantSaveIniSettings){
    //     CMD_PRINT("Autoasaving...");
    //     io->WantSaveIniSettings = false;
    // }
}

void ImGuiModule::RecordRenderCommands(uint32_t &frameIndex, VkModule &vk){
    ImGui::Render();
    ImDrawData *data = ImGui::GetDrawData();
    ImGui_ImplVulkan_RenderDrawData(data, vk.frameCommandBuffers[frameIndex]);
}

void ImGuiModule::Save(JSONFile& f){
    size_t saveStrSize = 0;
    const char* saveStr = ImGui::SaveIniSettingsToMemory(&saveStrSize);
    f.j["imgui"]["ini"] = std::string(saveStr, saveStrSize);
    f.j["imgui"]["guiScale"] = guiScale;
    io->WantSaveIniSettings = false;
}

void ImGuiModule::Destroy(VkModule& vk){
    vkDeviceWaitIdle(vk.vk.ldevice.handle);

    ImGui_ImplVulkan_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImPlot::DestroyContext();
    ImGui::DestroyContext();

    vkDestroyDescriptorPool(vk.vk.ldevice.handle, pool, nullptr);
}

void ImGuiModule::InitAndLoad(GLFWModule& glfw, VkModule& vk, const std::string& workingPath, JSONFile& f, bool multisample){
    Init(glfw, vk, workingPath, multisample);
    Load(f);
}

void ImGuiModule::SaveAndDestroy(JSONFile& f, VkModule& vk){
    Save(f);
    Destroy(vk);
}

void ImGuiModule::recreateImGui(VkModule &vk){
    ImGui_ImplVulkan_SetMinImageCount(vk.ssc.swapchainci.minImageCount);
}

void ImGuiModule::updateSettingsGui(){
    ImGui::Text("Set ImGui scale:");
    ImGui::Separator();
    for (int i=0; i<guiScaleOptions.size(); i++) {
        float scale = guiScaleOptions[i];
        std::string name = guiScaleOptionNames[i];

        ImGui::SameLine();
        if (ImGui::RadioButton(name.c_str(), scale == getGuiScale())) {
            setGuiScale(scale);
        }
    }
}
