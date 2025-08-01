#pragma once
#include <Novice.h>
#include "Function.h"
#include "imgui.h"
#define _USE_MATH_DEFINES
#include <cmath>




class Ball {

	
	

	Function fn;
	


public:

	Ball();
	void Update();
	void Draw(const Sphere& sphere,const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);
	void Imgui();
	bool IsCollision(const Sphere sphere, const Plane& plane);
	bool IsCollision(const Sphere s1, const Sphere s2);
	bool IsCollision(const Segment& segment, const Plane& plane);
	bool IsCollision(const Plane& plane, const Segment& segment);
	
	bool IsCollision(const Capsule& capsule, const Plane& plane, Vector3& pushOutVec);

	
	void SetCenter(Vector3 v);
	Vector3 Perpendicular(const Vector3& vector);
	void DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);


};