#include "raylib.h"

int
main(void)
{
    InitWindow(800, 600, "test");
    SetTargetFPS(60);
    HideCursor();

    Camera3D cam = { 0 };
    cam.position = (Vector3){ 20.0f, 15.0f, 20.0f };
    cam.target   = (Vector3){ 0.0f, 0.0f, 0.0f };
    cam.up       = (Vector3){ 0.0f, 1.0f, 0.0f };
    cam.fovy     = 60.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    Image heightmap = LoadImage("assets/texture/heightmap.png");
    Mesh mesh = GenMeshHeightmap(heightmap, (Vector3){ 64, 8, 64 });
    Model terrain = LoadModelFromMesh(mesh);
    UnloadImage(heightmap);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKBLUE);

        BeginMode3D(cam);
            DrawModel(terrain, (Vector3){ -32, 0, -32 }, 1.0f, DARKGREEN);
        EndMode3D();

        EndDrawing();
    }

    UnloadModel(terrain);
    CloseWindow();
    return 0;
}
