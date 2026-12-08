#include "CactasDummy.h"

#include"../../../../System/CollisionManager/CollisionManager.h"

#include"../../../HPBar/EnemyHPBar/EnemyHPBarManager.h"

#include"State/States/CactasDummyNormalState.h"
#include"State/States/CactasDummyDamageState.h"
#include"State/States/CactasDummyDownState.h"
#include"State/States/CactasDummyDieState.h"

void CactasDummy::Init()
{
	if (!m_spModel)
	{
		// パラメータ初期化(当たり判定の大きさに使うので、モデル生成より先に読み込む)
		m_parameter.Init();

		ApplyParameter();

		InitCharacterModel("Asset/Models/Enemy/CactasDummy/CactasDummy.gltf", "CactasDummy", "CactasDummy");

		// アニメーションクラス初期化
		m_animation.Init(m_spModel);

		m_stateMachine.Start(this);
		m_stateMachine.ChangeState<CactasDummyNormalState>();
	}

	EnemyBase::Init();

	CollisionManager::Instance().RegisterObject(CollisionLayer::CharacterBump, shared_from_this());

	SetPos({ 0.0f,0.0f,0.0f });
}

void CactasDummy::Update()
{
	// 元の位置を記録する
	UpdateHomePos();

	// 出てくる間は、大きくなるだけ (落ちている途中なら、重力だけは続ける)
	if (IsSpawning())
	{
		UpdateSpawn();

		UpdateGravity();

		return;
	}

	// HPが減ったまま時間が経ったら、全回復する
	UpdateAutoHeal();

	UpdateGravity();

	m_stateMachine.Update();
}

void CactasDummy::PostUpdate()
{
	UpdateAnimation();

	EnemyBase::PostUpdate();
}

void CactasDummy::SetUpReference()
{
	EnemyBase::SetUpReference();

	// HPBarを生成
	EnemyHPBarManager::Instance().
		CreateHPBar(shared_from_this(), Math::Vector3(-0.7f, 1.5f, 0.0f));
}

void CactasDummy::DrawParameterInspector()
{
	m_parameter.DrawInspecter();

	// 当たり判定球の変更をすぐに反映
	const auto& bumpParam = m_parameter.GetParam();
	SetBumpSphere(bumpParam.m_bumpSphereOffsetY, bumpParam.m_bumpSphereRadius);

	// 到達距離・攻撃などの変更もすぐに反映
	ApplyParameter();
}

void CactasDummy::OnStartVanish()
{
	m_stateMachine.ChangeState<CactasDummyDieState>();
}

void CactasDummy::PlayAnimation(CactasAnimationType type)
{
	m_animation.Play(type);
}

void CactasDummy::RePlayAnimation(CactasAnimationType type)
{
	m_animation.RePlay(type);
}

void CactasDummy::ApplyParameter()
{
	const auto& param = m_parameter.GetParam();

	// スフィアの高さと半径
	m_bumpSphereOffsetY = param.m_bumpSphereOffsetY;
	m_bumpSphereRadius = param.m_bumpSphereRadius;

	// 最大HPだけ変えて、今のHPには触らない(Inspectorで毎フレーム呼ばれても、復活待ちのHPが戻らないように)
	if (m_health.GetMaxHP() != param.m_maxHP)
	{
		m_health.Init(param.m_maxHP);
	}

	// 当たり判定(押し戻し)球の大きさをパラメータから反映
	SetBumpSphere(param.m_bumpSphereOffsetY, param.m_bumpSphereRadius);

	// 重力加速度をパラメータから反映
	SetGravityAcceleration(param.m_gravityAcceleration);

	m_reachDistance = param.m_reachDistance;
	m_reachDistanceMargin = param.m_reachDistanceMargin;
	m_attackCooldownDuration = param.m_attackCooldown;

	// 近接攻撃パラメータをセット
	m_meleeAttack.m_attackTiming.hitStart = param.m_hitStartFrame;
	m_meleeAttack.m_attackTiming.hitEnd = param.m_hitEndFrame;
	m_meleeAttack.m_sphereRadius = param.m_hitRadius;
	m_meleeAttack.m_forwardOffset = param.m_hitForwardOffset;
	m_meleeAttack.m_knockBackPower = param.m_knockBackPower;
}

void CactasDummy::UpdateAnimation()
{
	m_animation.Update(m_deltaTime);
}

void CactasDummy::OnHit(const AttackInfo attackInfo)
{
	// HPが0の間は攻撃を受け付けない
	if (!CanReceiveHit())
	{
		return;
	}

	// どの攻撃で当てられたかを記録する (HPを減らす前に行う。倒された時の攻撃も数えるため)
	RecordHit();

	// 被弾したら、離れている時間はやり直し
	ResetAwayTimer();
	ResetHealTimer();

	if (ApplyDamage(attackInfo))
	{
		m_stateMachine.ChangeState<CactasDummyDownState>();
	}
	else
	{
		m_stateMachine.ChangeState<CactasDummyDamageState>();
		RePlayAnimation(CactasAnimationType::GetHit);
	}
}
