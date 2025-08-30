/*
---------------------------------------------------------------
	code by : Diogo-Simao13

	this code uses the raylib library, a library to draw graphics!
	Raylib is based on open Gl and its made for C programming language
	but it also works with C++ and other languages.

	this code dont need you to install raylib, you can just run the executable file to play it.
---------------------------------------------------------------
*/

#include <raylib.h>
#include <iostream>
using namespace std;
#include <cmath>

typedef struct {
	float x, y, z;
	float angle;
	float look;
} Player; Player player;

//cos and sin formula to convert degrees to radians
float Cos(float angle) {
	return cos(angle * (3.14159 / 180.0));
}

float Sin(float angle) {
	return sin(angle * (3.14159 / 180.0));
}

void input() {

	int dx, dy;

	dx = Cos(player.angle) * 10.0;
	dy = Sin(player.angle) * 10.0;

	// Handle user input here
	if (IsKeyDown(KEY_W)) {
		player.x -= dx;
		player.y -= dy;
	}
	if (IsKeyDown(KEY_S)) {
		player.x += dx;
		player.y += dy;
	}
	if (IsKeyDown(KEY_A)) {
		player.angle -= 4;

		if (player.angle < 0) player.angle += 360;
	}
	if (IsKeyDown(KEY_D)) {
		player.angle += 4;

		if (player.angle >= 360) player.angle -= 360;
	}
	if (IsKeyDown(KEY_UP)) {
		player.look += 10;
	}
	if (IsKeyDown(KEY_DOWN)) {
		player.look -= 10;
	}
	if (IsKeyDown(KEY_LEFT)) {
		player.z += 4;
	}
	if (IsKeyDown(KEY_RIGHT)) {
		player.z -= 4;
	}
}

void Draw3D() {
    float CS = Cos(player.angle);
    float SN = Sin(player.angle);

    float dx = 0 - player.x;
    float dy = 0 - player.y;
    float dz = 0 - player.z;

    float transformedX = dx * CS - dy * SN;
    float transformedY = dx * SN + dy * CS;
    float transformedZ = dz;

	Vector3 points[] = {
		{40, 10, 0},
		{40, 40, 0},
		{10, 40, 0},
		{10, 10, 0},
		{40, 10, -40},
		{40, 40, -40},
		{10, 40, -40},
		{10, 10, -40},
	};

	for (int i = 0; i < 8; i++) {
		float dx = points[i].x - player.x;
		float dy = points[i].y - player.y;
		float dz = points[i].z - player.z;

		float transformedX = dx * CS - dy * SN;
		float transformedY = dx * SN + dy * CS;
		float transformedZ = dz;
		float scale = 200.0f / transformedY;
		int screenX = (int)(transformedX * scale + GetScreenWidth() / 2);
		int screenY = (int)(transformedZ * scale + GetScreenHeight() / 2 - player.look);
		if (transformedY <= 0) continue;
		DrawRectangle(screenX, screenY, 2, 2, YELLOW);
	}
}

void Init() {
	int x;
	InitWindow(800, 600, "");
	SetTargetFPS(20);

	// Initialize player
	player.x = 70;
	player.y = 110;
	player.z = 20;
	player.angle = 180;
	player.look = 0;
}

int main() {
	Init();
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);
		input();
		Draw3D();
		cout << "X: " << player.x << " Y: " << player.y << " Z: " << player.z << " Angle: " << player.angle << " Look: " << player.look << "\n";
		DrawText("Use WASD to move, arrow keys to look/move up and down", 10, 10, 20, RAYWHITE);
		EndDrawing();
	}
}