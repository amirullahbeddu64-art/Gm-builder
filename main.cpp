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

#define LOG_TAG "GM_MODS"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

void DrawLine(float x1, float y1, float x2, float y2) {
    GLfloat v[] = { x1, y1, 0.0f, x2, y2, 0.0f };
    glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, v);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f); glLineWidth(2.0f); glDrawArrays(GL_LINES, 0, 2);
    glDisableClientState(GL_VERTEX_ARRAY);
}

typedef EGLBoolean (*eglSwapBuffers_t)(EGLDisplay, EGLSurface);
eglSwapBuffers_t orig_eglSwapBuffers;

EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surf) {
    static bool init = false;
    if (!init) {
        IMGUI_CHECKVERSION(); ImGui::CreateContext();
        ImGui_ImplOpenGL3_Init("#version 300 es"); ImGui_ImplAndroid_Init(surf);
        init = true;
    }
    glViewport(0, 0, 1080, 2400); 
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrthof(0, 1080, 2400, 0, -1, 1); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    
    ImGui_ImplOpenGL3_NewFrame(); ImGui_ImplAndroid_NewFrame(); ImGui::NewFrame();
    DrawMenu();
    
    if (master_switch && esp_line) DrawLine(540, 2400, 540, 1200);
    
    ImGui::Render(); ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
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
