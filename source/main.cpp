#ifndef NDEBUG
#include <vld.h> // Visual Leak Detector, útil en modo Debug para detectar fugas de memoria
#endif

#include "raylib.h"
#include "Beyblade.h"

int main()
{
    //INIT
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "BEYBLADE!");

    //FRAME
    SetTargetFPS(60);

    Beyblade beyblade(
        { 400.0f, 300.0f },   // Posición inicial
        { 1.0f, 0.6f },       // Dirección inicial
        200.0f,               // Velocidad inicial
        64.0f,                // Radio
        "assets/beyblade.png"
    );

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        //EVENTOS
        beyblade.ControlVelocidad();

        //UPDATE
        beyblade.Update(deltaTime, screenWidth, screenHeight);

        //DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Flecha ARRIBA : Aumentar velocidad - Flecha ABAJO  : Disminuir velocidad", 20, 20, 18,DARKGRAY);

        beyblade.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

