#include "raylib.h"

int
main(void)
{
	InitWindow(800, 600, "test");
	SetTargetFPS(180);
	DisableCursor();

	Camera3D cam = { 0 };
	cam.position = (Vector3){ 20.0f, 5.0f, 20.0f };
	cam.target   = (Vector3){ 0.0f, 0.0f, 0.0f };
	cam.up       = (Vector3){ 0.0f, 1.0f, 0.0f };
	cam.fovy     = 60.0f;
	cam.projection = CAMERA_PERSPECTIVE;

	Image heightmap = LoadImage("assets/texture/heightmap.png");
	Mesh mesh = GenMeshHeightmap(heightmap, (Vector3){ 64, 8, 64 });
	UnloadImage(heightmap);

	Model terrain = LoadModelFromMesh(mesh);
	Texture2D grass = LoadTexture("assets/texture/dark-grass.png");
	SetTextureFilter(grass, TEXTURE_FILTER_BILINEAR);
	terrain.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = grass;

	while (!WindowShouldClose()) {
		UpdateCamera(&cam, CAMERA_FIRST_PERSON);
		BeginDrawing();
		ClearBackground(LIGHTGRAY);
		BeginMode3D(cam);
		DrawModel(terrain, (Vector3){ -32, 0, -32 }, 1.0f, WHITE);
		EndMode3D();
		EndDrawing();
	}

	UnloadTexture(grass);
	UnloadModel(terrain);
	CloseWindow();
	return 0;
}
