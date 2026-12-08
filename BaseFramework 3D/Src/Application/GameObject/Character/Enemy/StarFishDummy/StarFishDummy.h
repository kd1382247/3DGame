#pragma once

#include"../Dummy/DummyBase.h"

// アニメーションは、本物のStarFishと同じものを使う(同じモデル・同じアニメーション名)
#include"../StarFish/Animation/StarFishAnimation.h"
#include"Parameter/StarFishDummyParameter.h"

#include"../../StateMachine/StateMachine.h"

//==================================================================
// チュートリアル用のStarFishのダミー
//  ・その場から動かず、近づいたプレイヤーにEnergy弾を撃つ
//  ・HPが0になると、数秒後にHPが全回復して復活する
//  ・攻撃を受けるとノックバックし、元の位置から離れたら、数秒後にlerpで元の位置へ戻る
//  ・向きは、プレイヤーが近づいたら向き、離れたら元に戻る
//==================================================================
class StarFishDummy :public DummyBase
{
public:

	StarFishDummy() {}
	~StarFishDummy()override {}

	void Init()override;
	void Update()override;
	void PostUpdate()override;

	void SetUpReference()override;

	bool IsAttack()const { return IsAttackReady(); }

	// パラメータのゲッター
	float GetTurnSpeed()const override { return m_parameter.GetParam().m_turnSpeed; }
	int   GetAttackPower()const override { return static_cast<int>(m_parameter.GetParam().m_attackPower); }

	float GetReviveTime()const override { return m_parameter.GetParam().m_reviveTime; }
	float GetHealWaitTime()const override { return m_parameter.GetParam().m_healWaitTime; }
	float GetFaceDistance()const override { return m_parameter.GetParam().m_faceDistance; }

	float GetReturnStartDistance()const override { return m_parameter.GetParam().m_returnStartDistance; }
	float GetReturnWaitTime()const override { return m_parameter.GetParam().m_returnWaitTime; }
	float GetReturnDuration()const override { return m_parameter.GetParam().m_returnDuration; }

	void PlayAnimation(StarFishAnimationType type);
	void RePlayAnimation(StarFishAnimationType type);

	bool IsAnimationFinished()const { return m_animation.IsFinished(); }

	void StartAttack();

	void OnHit(const AttackInfo attackInfo)override;

	// Energy弾を発射する(UpdateBulletFireTiming()から、攻撃アニメーションが発射フレームまで進んだ時に呼ばれる)
	void FireEnergyBullet();

	// 発射フレームまで進んだかを見て、達していたらFireEnergyBullet()を呼ぶ
	void UpdateBulletFireTiming();
	bool HasFiredBullet()const { return m_hasFiredBullet; }

private:

	// 消え始める時に、やられ状態へ切り替える
	void OnStartVanish()override;

	// パラメータの適用
	void ApplyParameter();

	void UpdateAnimation();

	void DrawParameterInspector() override;

private:

	// アニメーションクラス
	StarFishAnimation   m_animation;

	// パラメータクラス
	StarFishDummyParameter   m_parameter;

	// ステートマシン
	StateMachine<StarFishDummy> m_stateMachine;

	// Energy弾をすでに発射したか(攻撃1回につき1発)
	bool  m_hasFiredBullet = false;

	// ※攻撃アニメーション開始から何フレームでEnergy弾を発射するかは、
	//   Parameterの BulletFireFrame で決める
};
