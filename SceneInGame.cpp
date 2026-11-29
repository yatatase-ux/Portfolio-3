#include "SceneInGame.h"
#include "SceneInclude.h"
#include "SceneMainMenu.h"
#include "SceneEnd.h"

// ---- クリア演出の時間(フレーム数。60 で 1 秒) ----
static constexpr int   POSE_TIME = 60;    // ポーズを見せる時間
static constexpr int   CLOSE_TIME = 60;    // 黒い円が閉じるまでの時間
static constexpr int   WAIT_TIME = 45;    // 真っ黒のまま待つ時間(1呼吸)
static constexpr float STOP_CELLS = 2.0f;  // 右端から何マス手前で止まるか

// 引数付きのコンストラクタは SCENE_CONST マクロが使えないので普通に書く
// 受け取ったステージ名をメンバに保存するだけ(読み込みは Enter で行う)
SceneInGame::SceneInGame(const std::string& arg_stageName)
	: stageName(arg_stageName)
{
	
}

SCENE_ENTER(SceneInGame)
{
	// ---- ステージ ----
	stage = std::make_unique<Stage>();
	if (!stage->Load(stageName))
	{
		// 読み込めなかったら、メニューに戻る(空のステージで遊ばないように)
		manager->ChangeState(std::make_unique<SceneMainMenu>());
		return;
	}
	// ---- 重力操作 ----
	mGravity = std::make_unique<GravityManager>(stageName, manager->GetKey(), stage->GetStartGravity());
	stage->SetGravityDir(mGravity->GetCurrentGravity());
	// ---- カメラ ----
	camera = std::make_unique<Camera>();
	// ---- プレイヤー ----
	player = std::make_unique<Player>(manager->GetKey(), *stage, mGravity->GetCurrentGravity());

	// ---- InGameの変数 ----
	pState = InGameState::Playing;
	cState = ClearState::Walk;
	clearTimer = 0;
	effectActive = false;
	effectFrame = 0;

	LoadDivGraph("Data/image/Effect/goal_effect.png", 81, 9, 9, 3978 / 9, 4050 / 9, goalEffect);

}

SCENE_UPDATE(SceneInGame)
{
	switch(pState)
	{
	case InGameState::Playing:
	{
		// ---- 重力変更 ----
		if (mGravity->Input())
		{
			player->GravityChange(mGravity->GetCurrentGravity());
			stage->SetGravityDir(mGravity->GetCurrentGravity());
		}
		mGravity->Update();

		// ---- プレイヤー ----
		player->Input();
		player->Update();

		// ---- ミス時 ----
		if (player->GetState() == PlayerState::Dead)
		{
			pState = InGameState::Missing;
			manager->ChangeState(std::make_unique<SceneEnd>(PlayerState::Dead));
			return;
		}
		// ---- クリア時 ----
		if (player->GetState() == PlayerState::Clear)
		{
			// 見下ろしでゴールしたら、ポーズが見えるように下重力にする
			if (mGravity->ClearChange())
			{
				ApplyGravity();
			}

			// 慣性をなくす(決まった位置でピタッと止まれるように)
			player->StartClear();

			// ゴールした位置にエフェクトを出す(ワールド座標で覚えるので、カメラが動いても残る)
			const FloatXYZ pos = player->GetPos();
			effectPos = { pos.x, pos.y };
			effectFrame = 0;
			effectActive = true;

			pState = InGameState::Clearing;
			cState = ClearState::Walk;
			break;
		}
		break;
	}

	case InGameState::Clearing:
	{
		if (Clear())
		{
			manager->ChangeState(std::make_unique<SceneEnd>(PlayerState::Clear));
			return;
		}
		break;
	}

	case InGameState::Missing:
	{
//		player->Miss();
		break;
	}
	}

	camera->Follow(player->GetPos(), stage->GetStageSize());
}

bool SceneInGame::Clear()
{
	switch (cState)
	{
	case ClearState::Walk:
	{
		// 右端から STOP_CELLS マス手前で止まる
		const float stopX = stage->GetStageSize().x - CELL_SIZE * STOP_CELLS;
		const bool reached = (player->GetPos().x >= stopX);

		// 着くまでは歩き、着いたら止まる(慣性がないので、その場でピタッと止まる)
		player->AutoWalk(!reached);

		// 着いていて、地面の上にいたらポーズへ
		// (見下ろしから切り替えた直後は落ちている途中なので、着地を待つ)
		if (reached && player->IsOnGround())
		{
			player->StartPose();
			cState = ClearState::Pose;
			clearTimer = POSE_TIME;
		}
		break;
	}

	case ClearState::Pose:
	{
		// 止まったまま(重力やアニメーションの更新は続ける)
		player->AutoWalk(false);

		clearTimer--;
		if (clearTimer <= 0)
		{
			cState = ClearState::Close;
			clearTimer = CLOSE_TIME;
		}
		break;
	}

	case ClearState::Close:
	{
		player->AutoWalk(false);

		clearTimer--;
		if (clearTimer <= 0)
		{
			cState = ClearState::Wait;
			clearTimer = WAIT_TIME;
		}
		break;
	}

	case ClearState::Wait:
	{
		clearTimer--;
		if (clearTimer <= 0)
		{
			// 1呼吸おいたら、結果の画面へ
			return true;
		}
		break;
	}
	}
	
	if(effectFrame < 81) effectFrame++;

	return false;
}

void SceneInGame::Miss()
{

}

SCENE_EXIT(SceneInGame)
{
	for (int i = 0; i < GOAL_EFFECT_FRAMES; i++)
	{
		DeleteGraph(goalEffect[i]);
	}
}

SCENE_DRAW(SceneInGame)
{
	// 読み込みに失敗して、プレイヤーが作られていないときは何もしない
	if (!player) return;

	stage->Draw(*camera);
	player->Draw(*camera);

	// ---- ゴールのエフェクト(ワールド座標 → 画面の座標にして描く) ----
	if (effectActive)
	{
		const FloatXY sPos = camera->WorldToScreen(effectPos);
		DrawRotaGraphF(sPos.x + 10.0f, sPos.y, 0.75, 0.0, goalEffect[effectFrame], TRUE);
	}

//	mGravity->Draw();

	// ---- 黒い円で画面を閉じる(何よりも最後に描く) ----
	if (pState == InGameState::Clearing &&
		(cState == ClearState::Close || cState == ClearState::Wait))
	{
		if (cState == ClearState::Wait)
		{
			// 閉じきったあとは、画面全体を黒にする
			DrawBox(0, 0, 1280, 720, GetColor(0, 0, 0), TRUE);
		}
		else
		{
			// 画面のどこが中心でも覆えるように、対角線の長さを最大の半径にする
			const float cover = std::sqrt(1280.0f * 1280.0f + 720.0f * 720.0f);

			// 残り時間の割合(1 → 0)
			const float t = static_cast<float>(clearTimer) / CLOSE_TIME;

			// 最初はゆっくり、最後に速く閉じる
			const float holeR = cover * (1.0f - (1.0f - t) * (1.0f - t));

			// 穴の中心はプレイヤー
			const FloatXYZ pos = player->GetPos();
			const FloatXY center = camera->WorldToScreen({ pos.x, pos.y });

			// 線の太さを画面を覆うほど太くした円 = 穴の外側を全部黒く塗る
			// 線の内側の端が、ちょうど holeR になるようにする
			const float thickness = cover * 2.0f;
			DrawCircleAA(center.x, center.y, holeR + thickness / 2.0f, 128,
				GetColor(0, 0, 0), FALSE, thickness);
		}
	}
}

void SceneInGame::ApplyGravity()
{
	// 今の重力を、プレイヤーとステージに伝える
	player->GravityChange(mGravity->GetCurrentGravity());
	stage->SetGravityDir(mGravity->GetCurrentGravity());
}