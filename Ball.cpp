#include "Ball.h"
#include <cmath> // fabsf
Ball::Ball() {



}

    void Ball::Draw(const Sphere& sphere, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewPortMatrix, uint32_t color) {
	    const uint32_t kSubdivision = 20;
	    const float kLonEvery = 2.0f * float(M_PI) / float(kSubdivision);
	    const float kLatEvery = float(M_PI) / float(kSubdivision);

	    for (uint32_t latIndex = 0; latIndex < kSubdivision; ++latIndex) {
		    float lat = -float(M_PI) / 2.0f + kLatEvery * latIndex;

		    for (uint32_t lonIndex = 0; lonIndex < kSubdivision; ++lonIndex) {
			    float lon = lonIndex * kLonEvery;

			    // 球面座標をワールド座標に変換
			    Vector3 a = {sphere.radius * cosf(lat) * cosf(lon), sphere.radius * sinf(lat), sphere.radius * cosf(lat) * sinf(lon)};
			    Vector3 b = {sphere.radius * cosf(lat + kLatEvery) * cosf(lon), sphere.radius * sinf(lat + kLatEvery), sphere.radius * cosf(lat + kLatEvery) * sinf(lon)};
			    Vector3 c = {sphere.radius * cosf(lat + kLatEvery) * cosf(lon + kLonEvery), sphere.radius * sinf(lat + kLatEvery), sphere.radius * cosf(lat + kLatEvery) * sinf(lon + kLonEvery)};

			    // 球の中心を加える（ワールド座標化）
			    a = Add(a, sphere.center);
			    b = Add(b, sphere.center);
			    c = Add(c, sphere.center);

			    // WVP → Viewport の順でスクリーン座標へ変換
			    a = fn.Transform(a, viewProjectionMatrix);
			    a = fn.Transform(a, viewPortMatrix);
			    b = fn.Transform(b, viewProjectionMatrix);
			    b = fn.Transform(b, viewPortMatrix);
			    c = fn.Transform(c, viewProjectionMatrix);
			    c = fn.Transform(c, viewPortMatrix);

			    // 描画
			    Novice::DrawLine(static_cast<int>(a.x), static_cast<int>(a.y), static_cast<int>(b.x), static_cast<int>(b.y), color);
			    Novice::DrawLine(static_cast<int>(b.x), static_cast<int>(b.y), static_cast<int>(c.x), static_cast<int>(c.y), color);
		    }
	    }
    }

    bool Ball::IsCollision(const Sphere s1, const Sphere s2) { 
	float distance = fn.Length(Subtract(s2.center, s1.center));
	if (distance<=s1.radius+s2.radius) {
	
	return true;

	}	
	
	
	return false; 
}

bool Ball::IsCollision(const Sphere sphere,const Plane& plane) {
	float distance = plane.normal.x * sphere.center.x + plane.normal.y * sphere.center.y + plane.normal.z * sphere.center.z - plane.distance;
	return std::abs(distance) <= sphere.radius;
}
// Capsule（線分segment, 半径radius）とPlaneの衝突判定
bool Ball::IsCollision(const Capsule& capsule, const Plane& plane, Vector3& pushOutVec) {
	
	// セグメント上で平面に最も近い点（＝両端のどちらか、もしくは線分途中）
	// →セグメント両端の平面距離を調べる。端点間に符号反転があれば交差。
	Vector3 a = capsule.segment.origin;
	Vector3 b = capsule.segment.origin + capsule.segment.diff;
	float da = fn.Dot(plane.normal, a) - plane.distance;
	float db = fn.Dot(plane.normal, b) - plane.distance;

	// 線分上の最近接点を算出
	float t = da / (da - db); // 線分パラメータ
	t = fn.Clamp(t, 0.0f, 1.0f);
	Vector3 closest = a + (capsule.segment.diff * t);

	// その点と平面の距離
	float dist = fn.Dot(plane.normal, closest) - plane.distance;

	if (std::abs(dist) <= capsule.radius) {
		// めり込み補正ベクトル（半径ちょうどまで押し戻す）
		pushOutVec = plane.normal * (capsule.radius - dist);
		return true;
	}
	return false;
}

bool Ball::IsCollision(const Segment& segment, const Plane& plane) {

	Vector3 planeN = fn.Normalize(plane.normal);

	float distStart = fn.Dot(planeN, segment.origin) - plane.distance;

	Vector3 endPoint = {segment.origin.x + segment.diff.x, segment.origin.y + segment.diff.y, segment.origin.z + segment.diff.z};
	float distEnd = fn.Dot(planeN, endPoint) - plane.distance;

	const float epsilon = 1e-6f;
	if (std::abs(distStart) < epsilon || std::abs(distEnd) < epsilon) {
		return true;
	}

	if (distStart * distEnd < 0.0f) {
		return true;
	}

	return false;
}

bool Ball::IsCollision(const Plane& plane, const Segment& segment) {
	Vector3 planeN = fn.Normalize(plane.normal);

	float distStart = fn.Dot(planeN, segment.origin) - plane.distance;

	Vector3 endPoint = {segment.origin.x + segment.diff.x, segment.origin.y + segment.diff.y, segment.origin.z + segment.diff.z};
	float distEnd = fn.Dot(planeN, endPoint) - plane.distance;

	const float epsilon = 1e-6f;
	if (std::abs(distStart) < epsilon || std::abs(distEnd) < epsilon) {
		return true;
	}

	if (distStart * distEnd < 0.0f) {
		return true;
	}

	return false;
}
Vector3 Ball::Perpendicular(const Vector3& vector) {
	if (vector.x != 0.0f || vector.y != 0.0f) {
		return {-vector.y, vector.x, 0.0f};
	}
	return {0.0f, -vector.z, vector.y};
}

void Ball::DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {

    // 平面の中心位置
	Vector3 center = Multiply(plane.distance,plane.normal);

	// u, vを計算
	Vector3 u = Perpendicular(plane.normal);
	Vector3 v = fn.Cross(plane.normal, u);

	// 正規化（Normalizeなしなので手動で）
	float uLen = sqrtf(u.x * u.x + u.y * u.y + u.z * u.z);
	float vLen = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	u = Multiply(1.0f / uLen, u);
	v = Multiply(1.0f / vLen, v);

	// サイズをかける
	float size = 2.0f;
	u = Multiply(size, u);
	v = Multiply(size, v);

	// 4つの頂点を作る
	Vector3 points[4];
	points[0] = Add(center, Add(u, v));                       // +u +v
	points[1] = Add(center, Subtract(u, v));                  // +u -v
	points[2] = Add(center, Subtract(Multiply(-1.0f, u), v)); // -u -v
	points[3] = Add(center, Add(Multiply(-1.0f, u), v));      // -u +v

	// 変換
	for (int i = 0; i < 4; ++i) {
		points[i] = fn.Transform(fn.Transform(points[i], viewProjectionMatrix), viewportMatrix);
	}

	    for (int i = 0; i < 4; ++i) {
		int next = (i + 1) % 4;
		Novice::DrawLine((int)points[i].x, (int)points[i].y, (int)points[next].x, (int)points[next].y, color);
	}
}