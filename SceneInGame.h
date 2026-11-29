#pragma once
#include "SceneBase.h"
#include <memory>
#include "GravityManager.h"
#include "Player.h"
#include "Stage.h"
#include "Camera.h"

enum class InGameState
{
	Playing,    // 遊んでいる最中(操作できる)
	Clearing,   // クリアの演出中(自動で歩く、エフェクト、ズーム)
	Missing,    // ミスの演出中(あとで作るなら)
};

enum class ClearState
{
	Walk,    // 右端の手前まで自動で歩く
	Pose,    // ポーズを見せる
	Close,   // 黒い円が閉じていく
	Wait,    // 真っ黒のまま少し待つ
};

class SceneInGame : public SceneBase
{
	// どのステージを遊ぶか("Stage0" など)
	// コンストラクタで受け取り、Enter で Load に渡す
	std::string stageName;

	std::unique_ptr<Stage> stage;
	std::unique_ptr<GravityManager> mGravity;
	std::unique_ptr<Camera> camera;
	std::unique_ptr<Player> player;

	InGameState pState;

	ClearState cState;
	int clearTimer = 0;                     // 今の段階の残り時間(フレーム)
	// ---- ゴールのエフェクト ----
	static constexpr int GOAL_EFFECT_FRAMES = 81;   // コマの数(横9 × 縦9)
	int  goalEffect[GOAL_EFFECT_FRAMES];            // エフェクトの画像
	bool effectActive = false;                      // エフェクトを出しているか
	int  effectFrame = 0;                           // 今のコマ
	FloatXY effectPos = { 0.0f, 0.0f };             // エフェクトを出す位置(ワールド座標)

	// 今の重力を、プレイヤーとステージに伝える(切り替えのたびにここを通す)
	void ApplyGravity();

public:

	// ステージ名を受け取るコンストラクタ(マクロとは別に宣言する)
	// explicit: 文字列から勝手に SceneInGame へ変換されるのを防ぐ
	explicit SceneInGame(const std::string& arg_stageName);

	SCENE_CLASS(SceneInGame);

private:
	bool Clear();
	void Miss();
};

