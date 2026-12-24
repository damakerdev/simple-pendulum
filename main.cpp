#include "raylib.h"
int main(void)
{
    const int width = 800;
    const int height = 450;
    InitWindow(width,height,"testing");
    SetTargetFPS(60);
    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(RAYWHITE);
        EndDrawing();
    } 
    CloseWindow();
    return 0;
}