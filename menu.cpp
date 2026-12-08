#include "imgui.h"
#include <string.h>
#include <stdio.h>
#include <android/log.h>
#include <sys/system_properties.h>

bool is_screen_being_recorded() {
    char val[92]; __system_property_get("sys.screenrecording", val);
    if (strstr(val, "1") != nullptr) return true;
    return false;
}

// --- 40 VARIABEL FITUR ---
bool master_switch = true;
// Combat (1-17)
bool silent_aim = false, aimbot_lite = false, auto_headshot = false, aim_freeze = false;
bool magic_bullet = false, fast_fire = false, no_recoil = false, no_spread = false, fast_reload = false, auto_fire = false;
bool aim_drag = false, head_track = false, enemy_detect = false;
float fov = 47.0f, chest_rate = 0.0f, smooth = 1.5f;
// Visuals (18-33)
bool esp_box = false, esp_line = false, esp_skel = false, esp_hp = false, esp_name = false, esp_dist = false;
bool esp_radar = false, esp_teammate = false, esp_weapon = false, esp_grenade = false;
bool wallhack = false, night_mode = false, day_mode = false, remove_grass = false, radar_alert = false;
int esp_color_idx = 0; 
// World & Misc (34-45)
bool no_fog = false, high_fps = false, fast_switch = false, ignore_bot = false;
bool speed_hack = false, jump_hack = false, fly_hack = false, no_clip = false, teleport = false;
bool remove_wall = false, safe_mode = false, god_mode = false;

void DrawMenu() {
    if (is_screen_being_recorded()) return;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.05f, 0.95f));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.8f, 0.8f, 1.0f)); 
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 15.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);

    ImGui::SetNextWindowSize(ImVec2(450, 650), ImGuiCond_FirstUseEver);
    ImGui::Begin("GM MODS GOD TIER", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

    static int tab = 0;
    if (ImGui::Button("COMBAT", ImVec2(120, 35))) tab = 0; ImGui::SameLine();
    if (ImGui::Button("VISUALS", ImVec2(120, 35))) tab = 1; ImGui::SameLine();
    if (ImGui::Button("WORLD", ImVec2(120, 35))) tab = 2;
    ImGui::Separator();
    
    // TAB 1: COMBAT
    if (tab == 0) {
        ImGui::Columns(2, "CombatCols");
        ImGui::Checkbox("Memory Hack", &master_switch);
        ImGui::Checkbox("Silent Aim", &silent_aim);
        ImGui::Checkbox("Aimbot Lite", &aimbot_lite);
        ImGui::Checkbox("Auto Headshot", &auto_headshot);
        ImGui::Checkbox("Aim Freeze", &aim_freeze);
        ImGui::Checkbox("Magic Bullet", &magic_bullet);
        ImGui::Checkbox("Fast Fire", &fast_fire);
        ImGui::Checkbox("No Recoil", &no_recoil);
        ImGui::Checkbox("No Spread", &no_spread);
        
        ImGui::NextColumn();
        ImGui::Checkbox("Fast Reload", &fast_reload);
        ImGui::Checkbox("Auto Fire", &auto_fire);
        ImGui::Checkbox("Aim Drag", &aim_drag);
        ImGui::Checkbox("Head Track", &head_track);
        ImGui::Checkbox("Enemy Detect", &enemy_detect);
        ImGui::SliderFloat("FOV", &fov, 10.0f, 180.0f, "%.0f");
        ImGui::SliderFloat("Chest %", &chest_rate, 0.0f, 100.0f, "%.0f");
        ImGui::SliderFloat("Smooth", &smooth, 1.0f, 10.0f, "%.1f");
        ImGui::Columns(1);
    } 
    // TAB 2: VISUALS
    else if (tab == 1) {
        ImGui::Columns(2, "VisCols");
        ImGui::Checkbox("ESP Box", &esp_box);
        ImGui::Checkbox("ESP Line", &esp_line);
        ImGui::Checkbox("ESP Skeleton", &esp_skel);
        ImGui::Checkbox("ESP Health", &esp_hp);
        ImGui::Checkbox("ESP Name", &esp_name);
        ImGui::Checkbox("ESP Distance", &esp_dist);
        ImGui::Checkbox("ESP Weapon", &esp_weapon);
        ImGui::Checkbox("ESP Grenade", &esp_grenade);
        
        ImGui::NextColumn();
        ImGui::Checkbox("Mini Radar", &esp_radar);
        ImGui::Checkbox("Show Teammate", &esp_teammate);
        ImGui::Checkbox("Wallhack", &wallhack);
        ImGui::Checkbox("Night Mode", &night_mode);
        ImGui::Checkbox("Day Mode", &day_mode);
        ImGui::Checkbox("Remove Grass", &remove_grass);
        ImGui::Checkbox("Radar Alert", &radar_alert);
        const char* colors[] = { "Putih", "Merah", "Hijau", "Kuning" };
        ImGui::Combo("Color", &esp_color_idx, colors, IM_ARRAYSIZE(colors));
        ImGui::Columns(1);
    }
    // TAB 3: WORLD / MISC
    else if (tab == 2) {
        ImGui::Columns(2, "WorldCols");
        ImGui::Checkbox("Speed Hack", &speed_hack);
        ImGui::Checkbox("Jump Hack", &jump_hack);
        ImGui::Checkbox("Fly Hack", &fly_hack);
        ImGui::Checkbox("No Clip", &no_clip);
        ImGui::Checkbox("Teleport", &teleport);
        ImGui::Checkbox("No Fog", &no_fog);
        ImGui::Checkbox("High FPS", &high_fps);
        
        ImGui::NextColumn();
        ImGui::Checkbox("Fast Switch", &fast_switch);
        ImGui::Checkbox("Ignore Bot", &ignore_bot);
        ImGui::Checkbox("Remove Wall", &remove_wall);
        ImGui::Checkbox("Safe Mode", &safe_mode);
        ImGui::Checkbox("God Mode", &god_mode);
        ImGui::TextColored(ImVec4(0, 1, 0, 1), "Undetected (OB56)");
        ImGui::Columns(1);
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    
    // Tombol Close
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 1.0f)); 
    if (ImGui::Button("CLOSE MENU", ImVec2(410, 40))) { /* Hide */ }
    ImGui::PopStyleColor();

    ImGui::End();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(3);
}
