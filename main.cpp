#include <Novice.h>
#include "Ball.h"
#include "Grid.h"
#include "Function.h"
const char kWindowTitle[] = "LE2B_05_カシワギハルカ_MT3_04-04";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);
	Grid grid;

	Vector3 cameraScale = {1.0f, 1.0f, 1.0f};
	Vector3 cameraRotate = {0.0f, 0.0f, 0.0f};
	Vector3 cameraTranslate = {0.0f, 1.0f, -5.0f};

	Function fn;

	Plane plane{};

	Ball ball;

	MassBall massBall;

	plane.normal = fn.Normalize({-0.2f, 0.9f, -0.3f});
	plane.distance = 0.0f;

	massBall.position = {0.8f, 1.2f, 0.3f};
	massBall.velocity = {0.0f, 0.0f, 0.0f};
	massBall.radius = 0.1f;
	massBall.mass = 2.0f;
	massBall.color = 0xffffffff; 
	massBall.acceleration = {0.0f, -9.8f, 0.0f};

	float deltaTime = 1.0f / 60.0f; 
	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
		ImGui::Begin("Camera");
		ImGui::SliderFloat3("Scale", &cameraScale.x, 0.1f, 5.0f);
		ImGui::SliderFloat3("Rotate", &cameraRotate.x, -3.14f, 3.14f);
		ImGui::SliderFloat3("Translate", &cameraTranslate.x, -10.0f, 10.0f);
		ImGui::End();

		ImGui::Begin("MassBall");
		ImGui::SliderFloat3("Position", &massBall.position.x, -10.0f, 10.0f);
		ImGui::SliderFloat("Radius", &massBall.radius, 0.01f, 1.0f);
		ImGui::SliderFloat("Mass", &massBall.mass, 0.1f, 10.0f);
		
		if (ImGui::Button("Reset")) {
			massBall.position = {0.8f, 1.2f, 0.3f};
			massBall.velocity = {0.0f, 0.0f, 0.0f};
			massBall.acceleration = {0.0f, -9.8f, 0.0f};
		}
		
		ImGui::End();

		///
		/// ↑更新処理ここまで
		///
		Matrix4x4 viewMatrix = fn.Inverse(fn.MakeAffineMatrix(cameraScale, cameraRotate, cameraTranslate));
		Matrix4x4 projMatrix = fn.MakePerspectiveFovMatrix(1.0f, 1280.0f / 720.0f, 0.1f, 100.0f);
		Matrix4x4 viewProj = Multiply(viewMatrix, projMatrix);
		Matrix4x4 viewport = fn.MakeViewportMatrix(0, 0, 1280, 720, 0, 1);

		if (massBall.position.y > -2.0f) {
		massBall.velocity = Add(massBall.velocity, Multiply(deltaTime,massBall.acceleration));
		massBall.position = Add(massBall.position, Multiply(deltaTime, massBall.velocity));
		}
		
		if (ball.IsCollision(Sphere{massBall.position, massBall.radius}, plane)) {
			Vector3 reflected = Reflect(massBall.velocity, plane.normal);
			Vector3 projectToNormal = fn.Project(reflected, plane.normal);
			Vector3 movingDiection = reflected - projectToNormal;
			massBall.velocity = Add(Multiply(0.8f, projectToNormal), movingDiection);
		}



		///
		/// ↓描画処理ここから
		///
		grid.DrawGrid(viewProj, viewport);

		ball.Draw(Sphere{massBall.position, massBall.radius}, viewProj, viewport, massBall.color);
		ball.DrawPlane(plane, viewProj, viewport, 0xffffffff);

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
