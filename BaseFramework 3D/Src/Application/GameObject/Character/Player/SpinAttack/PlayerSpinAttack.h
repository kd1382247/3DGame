#pragma once

#include"../Parameter/PlayerParameter.h"
#include"../PlayerActionTiming.h"

// 必殺技(突進)の状態を持つクラス
// Playerのことは知らない。カメラの向きなど必要な情報は引数で受け取る
class PlayerSpinAttack
{
public:

	// パラメータの参照を受け取る(使う側が持つ)
	void Init(const PlayerParameter::SpinAttackParam& param) { m_pParam = &param; }

	// 突進する方向をセットする(必殺技の開始時に、カメラの前方向などを渡す)
	void SetMoveDir(const Math::Vector3& dir) { m_spinMoveDir = dir; }
	const Math::Vector3& GetMoveDir()const { return m_spinMoveDir; }


	// 突進の1フレームぶんの移動量
	Math::Vector3 CalcMoveVector(const float deltaTime) const;

	// 攻撃判定・トレイルのフレーム区間
	const PlayerActionTiming& GetTiming() const;

	const PlayerParameter::HitParam& GetHitParam()const { return m_pParam->m_hitParam; }

	// 多段ヒットの間隔(フレーム数)
	float GetHitCooldownDuration() const { return m_pParam->m_hitCooldownDuration; }

	// 回転切の移動前の位置
	void SetPrePos(const Math::Vector3& prePos) { m_prePos = prePos; }
	const Math::Vector3& GetPrePos()const { return m_prePos; }


private:

	// パラメータ(Playerが持つPlayerParameterの中身を参照する)
	const PlayerParameter::SpinAttackParam* m_pParam = nullptr;

	Math::Vector3   m_spinMoveDir = {};

	Math::Vector3   m_prePos = {};

};
