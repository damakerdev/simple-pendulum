#include "raylib.h"

struct Anchor {
    int x;
    int y;
};

int main(void)
{
    const int width = 800;
    const int height = 600;
    const int rad = 30;
    Anchor mount = { width/2, 200};
    float bobx=width/2.0f;
    float boby=mount.y+height/3;
    float bobvelY=0.0f;
    const float restLength = 100.0f;
    const float k = 20.0f;
    const float mass = 5.0f;
    bool isDragging= false;

    InitWindow(width,height,"testing");
    SetTargetFPS(60);
    while(!WindowShouldClose()){

        float dt = GetFrameTime();
        if(dt>0.05f){
            dt=0.05f;
        }
        BeginDrawing();
        ClearBackground(BLACK);
        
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
        DrawText(TextFormat("Mass: %.2f",mass),20,110,20,WHITE);
        DrawText(TextFormat("Spring Const: %.2f",k),20,140,20,WHITE);


        DrawLine(mount.x,mount.y,(int)bobx,(int)boby,WHITE);
        DrawCircle(mount.x,mount.y,5,WHITE);
        DrawCircle((int)bobx,(int)boby,rad,RED);
        EndDrawing();
    } 
    CloseWindow();
    return 0;
}