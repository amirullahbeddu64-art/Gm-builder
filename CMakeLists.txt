cmake_minimum_required(VERSION 3.18)
project(gmmods)

set(CMAKE_SHARED_LINKER_FLAGS "-Wl,-z,max-page-size=16384")

# Kita cari file .S yang ada di folder And64InlineHook
file(GLOB AND64_SRC "And64InlineHook/*.S")

add_library(gmmods SHARED 
    main.cpp 
    menu.cpp 
    imgui/imgui.cpp 
    imgui/imgui_draw.cpp 
    imgui/imgui_tables.cpp 
    imgui/imgui_widgets.cpp 
    imgui/backends/imgui_impl_opengl3.cpp 
    imgui/backends/imgui_impl_android.cpp
    And64InlineHook/And64InlineHook.cpp
    ${AND64_SRC}
)

target_include_directories(gmmods PRIVATE imgui imgui/backends And64InlineHook)

find_library(log-lib log)
find_library(EGL-lib EGL)
find_library(GLES-lib GLESv3)
find_library(android-lib android)
find_library(dl-lib dl)

target_link_libraries(gmmods ${log-lib} ${EGL-lib} ${GLES-lib} ${android-lib} ${dl-lib})
