#include "raylib.h"
#include "rlgl.h"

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
	Mesh terrainMesh = GenMeshHeightmap(heightmap, (Vector3){ 64, 8, 64 });
	UnloadImage(heightmap);

	Model terrain = LoadModelFromMesh(terrainMesh);
	Texture2D grass = LoadTexture("assets/texture/dark-grass.png");
	SetTextureFilter(grass, TEXTURE_FILTER_BILINEAR);
	terrain.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = grass;

	Mesh skyMesh = GenMeshCube(200.0f, 200.0f, 200.0f);
	Model skybox = LoadModelFromMesh(skyMesh);
	Texture2D skytex = LoadTexture("assets/texture/sky.png"); /* still haven't drawn sky.png, tbd */
	SetTextureFilter(skytex, TEXTURE_FILTER_BILINEAR);
	skybox.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = skytex;

	while (!WindowShouldClose()) {
		UpdateCamera(&cam, CAMERA_FIRST_PERSON);
		BeginDrawing();
		ClearBackground(LIGHTGRAY);
		BeginMode3D(cam);

		rlDisableBackfaceCulling();
		DrawModel(skybox, cam.position, 1.0f, WHITE);
		rlEnableBackfaceCulling();

		DrawModel(terrain, (Vector3){ -32, 0, -32 }, 1.0f, WHITE);
		EndMode3D();
		EndDrawing();
	}

	UnloadTexture(skytex);
	UnloadTexture(grass);
	UnloadModel(skybox);
	UnloadModel(terrain);
	CloseWindow();
	return 0;
}
