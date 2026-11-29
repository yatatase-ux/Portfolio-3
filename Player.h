#pragma once
#include "MPlayer.h"
#include "VPlayer.h"
#include "CPlayer.h"

class Camera;

// Model・Controller・View を持って、順番に呼ぶだけのクラス
// (外から見た使い方は、分ける前と同じ)
class Player
{
	// メンバは書いた順に作られるので、model を view より先に置く
	MPlayer      model;
	CPlayer controller;
	VPlayer       view;

public:
	Player(KeyAction& arg_key, Stage& arg_stage, GravityDir gra);

	void GravityChange(GravityDir gravityDir) { model.GravityChange(gravityDir); }

	void Input();
	void Update();
	void Draw(const Camera& camera) const;

	PlayerState GetState() const { return model.GetState(); }
	FloatXYZ    GetPos()   const { return model.GetPos(); }

	// ゴールの演出を始める(慣性をなくす)
	void StartClear() { model.SetNoInertia(true); }

	// 自動で動かす(walk が true なら右へ歩く、false ならその場に止まる)
	// 重力・当たり判定・アニメーションは、いつもの Update をそのまま使う
	void AutoWalk(bool walk);

	// ポーズの絵にする
	void StartPose() { view.SetPose(true); }

	// 演出の段階を進めるために、SceneInGame が聞く
	bool IsOnGround() const { return model.IsOnGround(); }
};