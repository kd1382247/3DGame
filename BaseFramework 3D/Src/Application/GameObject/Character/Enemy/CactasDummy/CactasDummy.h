#pragma once

#include"../Dummy/DummyBase.h"

// アニメーションは、本物のCactasと同じものを使う(同じモデル・同じアニメーション名)
#include"../Cactas/Animation/CactasAnimationType.h"
#include"../Cactas/Animation/CactasAnimation.h"
#include"Parameter/CactasDummyParameter.h"

#include"../../StateMachine/StateMachine.h"

//==================================================================
// チュートリアル用のCactasのダミー
//  ・その場から動かず、近づいたプレイヤーに近接攻撃をする(向きは、プレイヤーが近づいたら向き、離れたら元に戻る)
//  ・HPが0になると、数秒後にHPが全回復して復活する
//  ・ノックバックで元の位置から離れたら、数秒後にlerpで元の位置へ戻る
//==================================================================
class CactasDummy :public DummyBase
{
public:

	CactasDummy() {}
	~CactasDummy()override {}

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

	void PlayAnimation(CactasAnimationType type);
	void RePlayAnimation(CactasAnimationType type);

	bool IsAnimationFinished()const { return m_animation.IsFinished(); }

	void OnHit(const AttackInfo attackInfo) override;

private:

	// 消え始める時に、やられ状態へ切り替える
	void OnStartVanish()override;

	void ApplyParameter();

	void UpdateAnimation();

	void DrawParameterInspector() override;

private:

	// アニメーションクラス
	CactasAnimation   m_animation;

	// パラメータクラス
	CactasDummyParameter   m_parameter;

	// ステートマシン
	StateMachine<CactasDummy> m_stateMachine;
};
