cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Kanoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE)
  list(APPEND CMAKE_PREFIX_PATH "$ENV{VK_CMAKE_LOC}")
else()
  list(APPEND CMAKE_PREFIX_PATH "$ENV{VULKAN_SDK}")
endif()

# find packages from OS
find_package(Vulkan REQUIRED)
find_package(glm REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Ktx REQUIRED)

# find pacgakes from VULKAN_SDK
find_package(slang CONFIG REQUIRED)

include(FetchContent)

macro(kanoc_setup_imgui)
  # pull imgui from github
  FetchContent_Declare(
      imgui
      GIT_REPOSITORY https://github.com/ocornut/imgui.git
      GIT_TAG v1.93.0
  )
  FetchContent_MakeAvailable(imgui)

  # assemble imgui files
  add_library(imgui STATIC
      ${imgui_SOURCE_DIR}/imgui.cpp
      ${imgui_SOURCE_DIR}/imgui_draw.cpp
      ${imgui_SOURCE_DIR}/imgui_tables.cpp
      ${imgui_SOURCE_DIR}/imgui_widgets.cpp
      ${imgui_SOURCE_DIR}/imgui_demo.cpp
      # GLFW + Vulkan backend
      ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
      ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp
  )

  # include imgui in build
  target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
  )

  # link imgui with vulkan and glfw
  target_link_libraries(imgui PUBLIC
      Vulkan::Vulkan
      glfw
  )

  # finally, add imgui
  add_library(imgui::imgui ALIAS imgui)
endmacro()

macro(kanoc_setup_implot)
  FetchContent_Declare(
    implot
    GIT_REPOSITORY https://github.com/epezent/implot.git
    GIT_TAG v1.0
  )
  FetchContent_MakeAvailable(implot)

  add_library(implot STATIC
    ${implot_SOURCE_DIR}/implot.cpp
    ${implot_SOURCE_DIR}/implot_items.cpp
    ${implot_SOURCE_DIR}/implot_demo.cpp
  )

  target_include_directories(implot PUBLIC
    ${implot_SOURCE_DIR}
  )

  target_link_libraries(implot PUBLIC
    imgui
  )

  add_library(implot::implot ALIAS implot)
endmacro()

macro(kanoc_setup_vma)
  # pull VMA from github
  FetchContent_Declare(
      VulkanMemoryAllocator
      GIT_REPOSITORY https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator.git
      GIT_TAG v3.3.0
  )
  FetchContent_MakeAvailable(VulkanMemoryAllocator)
endmacro()

macro(kanoc_setup_tinyobjloader)
  # pull tinyobjloader from github
  FetchContent_Declare(
      tinyobjloader
      GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
      GIT_TAG v2.0.0rc13
  )
  FetchContent_MakeAvailable(tinyobjloader)
endmacro()

macro(kanoc_setup_json)

FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)

endmacro()

kanoc_setup_imgui()
kanoc_setup_vma()
kanoc_setup_tinyobjloader()
kanoc_setup_implot()
kanoc_setup_json()

# Find library *.cpp files in src/
file(GLOB_RECURSE SRC_FILES
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# Assemble library *.cpp files.
add_library(Kanoc STATIC
  ${SRC_FILES}
)

# Search for library headers here.
target_include_directories(Kanoc PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include/
)

# Link the library with it's dependencies.
target_link_libraries(Kanoc PUBLIC
    Vulkan::Vulkan
    glm::glm
    glfw
    imgui::imgui
    GPUOpen::VulkanMemoryAllocator
    tinyobjloader
    ktx
    slang::slang
    implot::implot
    nlohmann_json::nlohmann_json
)

add_library(Kanoc::Kanoc ALIAS Kanoc)

# Generic copy command.
# Copy from SRCDIR/FLDR to TRGT/FLDR
macro(kanoc_copy SRCDIR TRGT FLDR)
  add_custom_command(TARGET ${TRGT} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${SRCDIR}/${FLDR}
        $<TARGET_FILE_DIR:${TRGT}>/${FLDR}

    COMMENT "Copied from ${SRCDIR}/${FLDR} to ${TRGT}-${FLDR}!"
  )
endmacro()

# Save the directory of Kanoc.
set(KANOC_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "")

# Call from App CMake, to copy everything needed for Kanoc to work.
function(kanoc_copy_all_to_build TRGT)
  # Copy fonts to target's build.
  kanoc_copy(${KANOC_DIR} ${TRGT} fonts)
endfunction()

macro(kanoc_shader_copy SRCDIR TRGT FLDR)
  add_custom_target(ShaderCopy ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${SRCDIR}/${FLDR}
        $<TARGET_FILE_DIR:${TRGT}>/${FLDR}

    COMMENT "Copied from ${SRCDIR}/${FLDR} to ${TRGT}-${FLDR}!"
  )
endmacro()
