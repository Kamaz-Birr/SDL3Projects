#pragma once

#define NUM_CUBE_POINTS (9 * 9 * 9)

extern float scale_factor;

typedef struct {
	float x;
	float y;
} Vector2D;

typedef struct {
	float x;
	float y;
	float z;
} Vector3D;

Vector3D cube_points[];
Vector3D camera_pos;

Vector2D project(Vector3D point3D);
