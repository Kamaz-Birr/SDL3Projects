#include "vector.h"

float scale_factor = 128.0f;

Vector3D cube_points[NUM_CUBE_POINTS];

Vector2D project_ortho(Vector3D point3D) {
	Vector2D point2D;
	point2D.x = point3D.x * scale_factor;
	point2D.y = point3D.y * scale_factor;

	return point2D;
}