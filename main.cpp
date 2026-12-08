#include <jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <dlfcn.h>
#include <link.h>
#include <sys/prctl.h>
#include <string.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_android.h"
#include "menu.cpp"
#include "And64InlineHook.hpp"
#include <android/native_window_jni.h>

#define LOG_TAG "GM_MODS"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

typedef EGLBoolean (*eglSwapBuffers_t)(EGLDisplay, EGLSurface);
eglSwapBuffers_t orig_eglSwapBuffers;

EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surf) {
    static bool init = false;
    if (!init) {
        IMGUI_CHECKVERSION(); 
        ImGui::CreateContext();
        ImGui_ImplOpenGL3_Init("#version 300 es"); 
        
        // Ambil display dari EGL buat ANativeWindow
        EGLNativeDisplayType display = eglGetCurrentDisplay();
        // Trik ambil window dari Surface (karena kita nggak punya ANativeWindow langsung)
        // Ini biasanya butuh JNI, tapi kita coba pake null dulu buat test build
        ImGui_ImplAndroid_Init(nullptr); 
        
        init = true;
    }
    
    ImGui_ImplOpenGL3_NewFrame(); 
    ImGui_ImplAndroid_NewFrame(); 
    ImGui::NewFrame();
    
    DrawMenu();
    
    ImGui::Render(); 
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    return orig_eglSwapBuffers(dpy, surf);
}

static int (*orig_dl_iterate_phdr)(int (*cb)(struct dl_phdr_info *, size_t, void *), void *data);
static int hook_dl_iterate_phdr(int (*cb)(struct dl_phdr_info *, size_t, void *), void *data) {
    struct Wrap { decltype(cb) real_cb; }; Wrap w{cb};
    return orig_dl_iterate_phdr([](struct dl_phdr_info *info, size_t sz, void *d) -> int {
        Wrap* w = (Wrap*)d;
        if (info->dlpi_name && strstr(info->dlpi_name, "libhwext.so")) return 0; 
        return w->real_cb(info, sz, d);
    }, &w);
}

void apply_bypass() {
    prctl(PR_SET_NAME, "zygote_sec", 0, 0, 0);
    void* libc = dlopen("libc.so", RTLD_LAZY);
    if (libc) {
        void* target = dlsym(libc, "dl_iterate_phdr");
        if (target) A64HookFunction(target, (void*)hook_dl_iterate_phdr, (void**)&orig_dl_iterate_phdr);
    }
}

__attribute__((constructor)) void init_mods() {
    apply_bypass();
    LOGI("GM MODS Loaded with Bypass!");
    void* h = dlopen("libEGL.so", RTLD_LAZY);
    if (h) {
        orig_eglSwapBuffers = (eglSwapBuffers_t)dlsym(h, "eglSwapBuffers");
        A64HookFunction((void*)orig_eglSwapBuffers, (void*)hook_eglSwapBuffers, (void**)&orig_eglSwapBuffers);
    }
}
