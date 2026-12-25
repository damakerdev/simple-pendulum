#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

struct Anchor {
    int x;
    int y;
};

int main(void)
{
    const int width = 960;
    const int height = 540;
    const int rad = 20;
    Anchor mount = { width/2, 200};
    float bobx=width/2.0f;
    float boby=mount.y+height/3;
    float bobvelY=0.0f;
    float restLength = 100.0f;
    float k = 20.0f;
    float mass = 5.0f;
    bool isDragging= false;

    Color bg = GetColor(0x1D1F28FF);
    Color primary = GetColor(0xFD2E48FF);

    InitWindow(width,height,"testing");
    SetTargetFPS(60);
    while(!WindowShouldClose()){

        float dt = GetFrameTime();
        if(dt>0.05f){
            dt=0.05f;
        }
        BeginDrawing();
        ClearBackground(bg);
        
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
        
        DrawText(TextFormat("Stretch: %.2f",stretch),20,20,20,WHITE);
        DrawText(TextFormat("Force: %.2f",force),20,50,20,WHITE);
        DrawText(TextFormat("VelocityY: %.2f",bobvelY),20,80,20,WHITE);
        DrawText(TextFormat("Mass:"),20,110,20,WHITE);
        GuiSliderBar((Rectangle){80,110,100,20},"", TextFormat("%.2f",mass),&mass,0.5f,20.0f);
        DrawText(TextFormat("Spring Const: %.2f",k),20,170,20,WHITE);


        DrawLine(mount.x,mount.y,(int)bobx,(int)boby,WHITE);
        DrawCircle(mount.x,mount.y,5,WHITE);
        DrawCircle((int)bobx,(int)boby,rad,primary);
        EndDrawing();
    } 
    CloseWindow();
    return 0;
}