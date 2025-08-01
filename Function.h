#pragma once
#include "Matrix4x4.h"
#include "Vector3.h"
#include <cstdint>

struct Line /*直線*/ {
	Vector3 origin; //!< 始点
	Vector3 diff;   //!< 終点への差分ベクトル
};
struct Ray /*半直線*/ {

	Vector3 origin; //!< 始点
	Vector3 diff;   //!< 終点への差分ベクトル
};
struct Segment /*線分*/ {

	Vector3 origin; //!< 始点
	Vector3 diff;   //!< 終点への差分ベクトル
};
struct Sphere {
	Vector3 center;
	float radius;
};

struct Plane {
	Vector3 normal;
	float distance;
};
struct AABB {
	Vector3 min;
	Vector3 max;
};

struct ControlPoints {

	Vector3 point0;
	Vector3 point1;
	Vector3 point2;

};
struct MassBall {
	Vector3 position;
	Vector3 velocity;
	Vector3 acceleration;
	float radius;
	float mass;
	int color;
};
struct Capsule{

	Segment segment; //!< セグメント（始点と終点）
	float radius;    //!< 半径


};

class Function {


public:

	float Dot(const Vector3& v1, const Vector3& v2);

	float Length(const Vector3& v);

	Vector3 Normalize(const Vector3& v);
	


	void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label);

	Matrix4x4 MakeRotateXMatrix(float radian);
	Matrix4x4 MakeRotateYMatrix(float radian);
	Matrix4x4 MakeRotateZMatrix(float radian);
	
	float InnerProduct(const Vector3& v1, const Vector3& v2);
	Vector3 Cross(const Vector3& v1, const Vector3& v2);
	void VectorScreenPrintf(int x, int y, const Vector3& vector, const char* label);

	Vector3 Transform(const Vector3& vector, const Matrix4x4& matrix4x4);
	Matrix4x4 Inverse(const Matrix4x4& m);
	Matrix4x4 MakeTranslateMatrix(Vector3 translate);
	Matrix4x4 MakeScaleMatrix(Vector3 scale);
	Matrix4x4 MakeAffineMatrix(Vector3 scale, Vector3 rotate, Vector3 translate);

	Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip);

	Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip);

	Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth);
	Matrix4x4 Transpose(const Matrix4x4& m);
	Matrix4x4 MakeIdentity();

	Vector3 Project(const Vector3& v1,const Vector3& v2);
	Vector3 ClossPoint(const Vector3& point, const Segment& segment);
	float Clamp(float value, float minVal, float maxVal);
	
};
Vector3 Add(const Vector3& v1, const Vector3& v2);
Vector3 Subtract(const Vector3& v1, const Vector3& v2);
Vector3 Multiply(float scalar, const Vector3& v);
Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2);
Vector3 Reflect(const Vector3& input, const Vector3& normal);
inline Vector3 operator+(const Vector3& v1, const Vector3& v2) { return Add(v1, v2); }
inline Vector3 operator-(const Vector3& v1, const Vector3& v2) { return Subtract(v1, v2); }
inline Vector3 operator*(float scalar, const Vector3& v) { return Multiply(scalar, v); }
inline Vector3 operator*(const Vector3& v, float scalar) { return Multiply(scalar, v); }
inline Vector3 operator*(const Vector3& v1, const Vector3& v2) { return {v1.x * v2.x, v1.y * v2.y, v1.z * v2.z}; }
inline Vector3 operator/(const Vector3& v, float scalar) {
	if (scalar == 0.0f) {
		return {0.0f, 0.0f, 0.0f}; // Avoid division by zero
	}
	return {v.x / scalar, v.y / scalar, v.z / scalar};
}
inline Vector3 operator/(const Vector3& v1, const Vector3& v2) { return {v1.x / v2.x, v1.y / v2.y, v1.z / v2.z}; }
inline Vector3 operator+=(Vector3& v1, const Vector3& v2) {
	v1 = Add(v1, v2);
	return v1;
}
inline Vector3 operator-=(Vector3& v1, const Vector3& v2) {
	v1 = Subtract(v1, v2);
	return v1;
}
inline Vector3 operator*=(Vector3& v, float scalar) {
	v = Multiply(scalar, v);
	return v;
}
inline Vector3 operator/=(Vector3& v, float scalar) {
	if (scalar == 0.0f) {
		return {0.0f, 0.0f, 0.0f}; // Avoid division by zero
	}
	v = {v.x / scalar, v.y / scalar, v.z / scalar};
	return v;
}
inline Vector3 operator*=(Vector3& v1, const Vector3& v2) {
	v1.x *= v2.x;
	v1.y *= v2.y;
	v1.z *= v2.z;
	return v1;
}
inline Vector3 operator/=(Vector3& v1, const Vector3& v2) {
	v1.x /= v2.x;
	v1.y /= v2.y;
	v1.z /= v2.z;
	return v1;
}
inline Matrix4x4 operator+(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result{};
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m1.m[i][j] + m2.m[i][j];
		}
	}
	return result;
}
inline Matrix4x4 operator-(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result{};
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m1.m[i][j] - m2.m[i][j];
		}
	}
	return result;
}
inline Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2) { return Multiply(m1, m2); }
inline Matrix4x4 operator*(const Matrix4x4& m, float scalar) {
	Matrix4x4 result{};
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m.m[i][j] * scalar;
		}
	}
	return result;
}
inline Matrix4x4 operator/(const Matrix4x4& m, float scalar) {
	if (scalar == 0.0f) {
		return {}; // Avoid division by zero
	}
	Matrix4x4 result{};
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m.m[i][j] / scalar;
		}
	}
	return result;
}
