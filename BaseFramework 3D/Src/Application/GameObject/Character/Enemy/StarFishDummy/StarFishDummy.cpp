#include "StarFishDummy.h"

#include"../../../../System/CollisionManager/CollisionManager.h"

#include"../../../HPBar/EnemyHPBar/EnemyHPBarManager.h"

#include"../../../EnergyBullet/EnergyBulletManager.h"

#include"../../Player/Player.h"

#include"State/States/StarFishDummyNormalState.h"
#include"State/States/StarFishDummyDamageState.h"
#include"State/States/StarFishDummyDownState.h"
#include"State/States/StarFishDummyDieState.h"

void StarFishDummy::Init()
{
	if (!m_spModel)
	{
		// パラメータ初期化(当たり判定の大きさに使うので、モデル生成より先に読み込む)
		m_parameter.Init();

		ApplyParameter();

		InitCharacterModel("Asset/Models/Enemy/StarFishDummy/StarFishDummy.gltf", "StarFishDummy", "StarFishDummy");

		// アニメーションクラス初期化
		m_animation.Init(m_spModel);

		m_stateMachine.Start(this);
		m_stateMachine.ChangeState<StarFishDummyNormalState>();
	}

	EnemyBase::Init();

	CollisionManager::Instance().RegisterObject(CollisionLayer::CharacterBump, shared_from_this());

	SetPos({ 0.0f,0.0f,0.0f });
}

void StarFishDummy::Update()
{
	// 元の位置と向きを記録する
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

void StarFishDummy::PostUpdate()
{
	EnemyBase::PostUpdate();

	UpdateAnimation();

	DrawBumpDebugSphere();
}

void StarFishDummy::DrawParameterInspector()
{
	m_parameter.DrawInspecter();

	// 当たり判定球の変更をすぐに反映
	const auto& bumpParam = m_parameter.GetParam();
	SetBumpSphere(bumpParam.m_bumpSphereOffsetY, bumpParam.m_bumpSphereRadius);

	// 到達距離・攻撃などの変更もすぐに反映
	ApplyParameter();
}

void StarFishDummy::SetUpReference()
{
	EnemyBase::SetUpReference();

	// HPBarを生成
	EnemyHPBarManager::Instance().
		CreateHPBar(shared_from_this(), Math::Vector3(-0.7f, 1.5f, 0.0f));
}

void StarFishDummy::OnHit(const AttackInfo attackInfo)
{
	// HPが0の間は攻撃を受け付けない
	if (!CanReceiveHit())
	{
		return;
	}

	// 被弾したら、離れている時間はやり直し
	ResetAwayTimer();
	ResetHealTimer();

	if (ApplyDamage(attackInfo))
	{
		m_stateMachine.ChangeState<StarFishDummyDownState>();
	}
	else
	{
		m_stateMachine.ChangeState<StarFishDummyDamageState>();
		RePlayAnimation(StarFishAnimationType::GetHit);
	}
}

void StarFishDummy::OnStartVanish()
{
	m_stateMachine.ChangeState<StarFishDummyDieState>();
}

void StarFishDummy::PlayAnimation(StarFishAnimationType type)
{
	m_animation.Play(type);
}

void StarFishDummy::RePlayAnimation(StarFishAnimationType type)
{
	m_animation.RePlay(type);
}

void StarFishDummy::StartAttack()
{
	m_hitTarget = false;
	m_hasFiredBullet = false;

	// 攻撃アニメーション開始からのフレーム数
	m_animFrame = 0.0f;

	Math::Vector3 effectPos = GetPos() + Math::Vector3(0.0f, 0.5f, 0.0f);
	effectPos += m_mWorld.Backward() * 0.3f;

	KdEffekseerManager::Instance().Play("Enemy/Shot/Shot.efkefc", effectPos, 0.3f, 1.4f);
}

void StarFishDummy::ApplyParameter()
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

	// 重力加速度をパラメータから反映
	SetGravityAcceleration(param.m_gravityAcceleration);

	m_attackCooldownDuration = param.m_attackCooldown;

	// この距離まで近づいたら攻撃(Energy弾を発射)する
	m_reachDistance = param.m_reachDistance;
	m_reachDistanceMargin = param.m_reachDistanceMargin;
}

void StarFishDummy::UpdateAnimation()
{
	m_animation.Update(m_deltaTime);
}

void StarFishDummy::FireEnergyBullet()
{
	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	// 正面方向(水平)を作る
	Math::Vector3 attackDir = m_mWorld.Backward();
	attackDir.y = 0;

	if (attackDir.LengthSquared() > 0.000001f)
	{
		attackDir.Normalize();
	}

	const auto& param = m_parameter.GetParam();

	// 発射位置(口元の高さ・少し前方)
	Math::Vector3 spawnPos = GetPos() + Math::Vector3(0.0f, param.m_bulletSpawnHeight, 0.0f) + attackDir * param.m_bulletSpawnForward;

	// プレイヤーへ向かう方向(発射時に一度だけ決定)
	Math::Vector3 dir = (spPlayer->GetPos() + Math::Vector3(0.0f, param.m_bulletAimHeight, 0.0f)) - spawnPos;

	if (dir.LengthSquared() > 0.000001f)
	{
		dir.Normalize();
	}

	EnergyBulletManager::Instance().CreateEnergyBullet(
		std::dynamic_pointer_cast<CharacterBase>(shared_from_this()),
		spawnPos,
		dir,
		param.m_bulletSpeed,
		param.m_bulletRadius,
		param.m_attackPower,
		param.m_bulletKnockBack,
		param.m_bulletLifeTime);
}

void StarFishDummy::UpdateBulletFireTiming()
{
	m_animFrame += 60.0f * m_deltaTime;

	if (m_animFrame < m_parameter.GetParam().m_bulletFireFrame)
	{
		return;
	}

	// アニメーションのタイミングで発射
	FireEnergyBullet();

	m_hasFiredBullet = true;
}
