#include "vector.h"

float scale_factor = 512.0f;

Vector3D cube_points[NUM_CUBE_POINTS];
Vector3D camera_pos = { 0.0f, 0.0f, -5.0f };

Vector2D project(Vector3D point3D) {
	point3D.z -= camera_pos.z; // Adjust for camera position
	Vector2D point2D;
	point2D.x = (point3D.x * scale_factor) / point3D.z;
	point2D.y = (point3D.y * scale_factor) / point3D.z;

	return point2D;
}