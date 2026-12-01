#pragma once

#include"../EnemyBase.h"

#include"Animation/TurtleShellAnimationType.h"
#include"Animation/TurtleShellAnimation.h"
#include"Parameter/TurtleShellParameter.h"
#include"../../StateMachine/StateMachine.h"

class TurtleShell :public EnemyBase
{
public:

	TurtleShell() {}
	~TurtleShell()override {}

	void Init()override;
	void Update()override;
	void PostUpdate()override;

	void SetUpReference()override;


	bool IsAttack()const { return IsAttackReady(); }
	bool IsLaunch()const { return m_launchFlg; }

	// パラメータのゲッター
	float GetTurnSpeed()const override { return m_parameter.GetParam().m_turnSpeed; }
	float GetMoveSpeed()const override { return m_parameter.GetParam().m_moveSpeed; }


	bool IsAnimationFinished()const { return m_animation.IsFinished(); }


	void PlayAnimation(TurtleShellAnimationType type);
	void RePlayAnimation(TurtleShellAnimationType type);

	// 指定した方向を、1回呼ぶだけですぐに向く(UpdateFacingDirection は少しずつ向く)
	// 向きは水平方向だけを見る。長さが0に近い方向を渡した時は何もしない
	void FaceDirectionImmediately(const Math::Vector3& dir);

	// 攻撃

	void UpdateSpinAttackMove();
	bool SpinAttackRemaining();
	void StartSpinAttack();
	void EndSpinAttack();

	// スタン
	bool DizyyRemaining();
	void StartDizzy();
	void EndDizzy();


	// 攻撃判定
	void UpdateAttackCollision();

	void OnHit(const AttackInfo attackInfo)override;


private:

	// パラメータの適用
	void ApplyParameter();

	void HitCoolDownRemaining();

	void UpdateAnimation();

	void PlayWalkAnimation() override;
	void PlayIdleAnimation() override;

	void DrawParameterInspector() override;


private:


	float m_spinAttackDuration = 0;
	float m_spinAttackRemaining = 0;

	float m_dizzyDuration = 0;
	float m_dizzyRemaining = 0;

	Math::Vector3          m_targetPos = {};

	// アニメーションクラス
	TurtleShellAnimation   m_animation;

	// パラメータクラス
	TurtleShellParameter   m_parameter;

	// ステートマシン
	StateMachine<TurtleShell> m_stateMachine;


	float m_hitCooldownDuration = 0.0f;
	float m_hitCooldownRemaining = 0.0f;

};