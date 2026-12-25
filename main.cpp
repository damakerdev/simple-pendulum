#include "raylib.h"

#include "imgui.h"
#include "rlImGui.h"

struct Anchor {
    int x;
    int y;
};

int main(void)
{
    const int width = 1280;
    const int height = 720;
    const int rad = 30;
    Anchor mount = { width/2, 200};
    float bobx=width/2.0f;
    float boby=mount.y+height/3;
    float bobvelY=0.0f;
    float restLength = 100.0f;
    float k =15.0f;
    float mass = 5.0f;
    bool isDragging= false;

    Color bg = GetColor(0x1D1F28FF);
    Color primary = GetColor(0xFD2E48FF);
    
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(width,height,"testing");
    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
    rlImGuiSetup(true);
    while(!WindowShouldClose()){

        float dt = GetFrameTime();
        if(dt>0.05f){
            dt=0.05f;
        }
        BeginDrawing();
        ClearBackground(bg);

        rlImGuiBegin();
        // ImGui::ShowDemoWindow();
        
        if(IsMouseButtonDown(MOUSE_LEFT_BUTTON)){
            isDragging=true;
            Vector2 mouse=GetMousePosition();
            boby=mouse.y;
            bobvelY=0.0f;
        } else {
            isDragging=false;
        }

        float stretch = boby - (mount.y+restLength);
        float force = -k * stretch;
        float accel = force/mass;
        if(!isDragging)
        {
            bobvelY+=accel*dt;
            boby+=bobvelY*dt;
        }       

        ImGui::Begin("Settings");
        ImGui::SliderFloat("Mass",&mass,0.0f,20.0f);
        ImGui::SliderFloat("Spring Const",&k,0.0f,100.0f);
        ImGui::Text("Stretch: %.2f",stretch);
        ImGui::Text("Force: %.2f",force);
        ImGui::Text("VelocityY: %.2f",bobvelY);
        ImGui::End();
        rlImGuiEnd();        
        DrawLine(mount.x,mount.y,(int)bobx,(int)boby,WHITE);
        DrawCircle(mount.x,mount.y,6,WHITE);
        DrawCircle((int)bobx,(int)boby,rad,primary);
        EndDrawing();
    } 
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}