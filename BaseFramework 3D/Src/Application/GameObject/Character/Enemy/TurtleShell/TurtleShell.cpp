#include "TurtleShell.h"

#include"../../../../System/CollisionManager/CollisionManager.h"
#include"../../../../System/CollisionManager/CollisionMath/CollisionMath.h"
#include"../../../../System/CollisionManager/IObstacle/IObstacle.h"
#include"../../../Stage/Collision/AABBCollision/AABBCollisionManager.h"
#include"../../../Stage/Collision/AABBCollision/AABBCollision.h"



#include"../../../Effect/EffectManager.h"

#include"../../../HPBar/EnemyHPBar/EnemyHPBarManager.h"

#include"../../Player/Player.h"

#include"State/States/TurtleShellWaitingState.h"
#include"State/States/TurtleShellNormalState.h"
#include"State/States/TurtleShellDamageState.h"
#include"State/States/TurtleShellDieState.h"

void TurtleShell::Init()
{
	if (!m_spModel)
	{
		// パラメータ初期化(当たり判定の大きさに使うので、モデル生成より先に読み込む)
		m_parameter.Init();

		ApplyParameter();
		
		InitCharacterModel("Asset/Models/Enemy/TurtleShell/TurtleShell.gltf", "TurtleShell", "TurtleShell");

		// アニメーションクラス初期化
		m_animation.Init(m_spModel);

		m_stateMachine.Start(this);
		m_stateMachine.ChangeState<TurtleShellWaitingState>();
	}

	EnemyBase::Init();

	CollisionManager::Instance().RegisterObject(CollisionLayer::CharacterBump, shared_from_this());

	SetPos({ 0.0f,0.0f,0.0f });
}

void TurtleShell::Update()
{
	UpdateGravity();

	m_stateMachine.Update();
}

void TurtleShell::PostUpdate()
{

	UpdateAnimation();

	EnemyBase::PostUpdate();
}

void TurtleShell::DrawParameterInspector()
{
	m_parameter.DrawInspecter();

	// 当たり判定球の変更をすぐに反映
	const auto& bumpParam = m_parameter.GetParam();
	SetBumpSphere(bumpParam.m_bumpSphereOffsetY, bumpParam.m_bumpSphereRadius);
}

void TurtleShell::SetUpReference()
{
	EnemyBase::SetUpReference();

	// HPBarを生成
	EnemyHPBarManager::Instance().
		CreateHPBar(shared_from_this(), Math::Vector3(-0.7f, 1.5f, 0.0f));
}

void TurtleShell::PlayAnimation(TurtleShellAnimationType type)
{
	m_animation.Play(type);
}

void TurtleShell::RePlayAnimation(TurtleShellAnimationType type)
{
	m_animation.RePlay(type);
}

void TurtleShell::FaceDirectionImmediately(const Math::Vector3& dir)
{
	// 水平方向だけを見る
	Math::Vector3 horizontalDir = dir;
	horizontalDir.y = 0.0f;

	if (horizontalDir.LengthSquared() <= 0.000001f)
	{
		return;
	}

	horizontalDir.Normalize();

	// 前方向(Backward)が horizontalDir を向くY回転の角度を求める(Y回転した時の前方向は (sin, 0, cos))
	float yaw = DirectX::XMConvertToDegrees(std::atan2(horizontalDir.x, horizontalDir.z));

	// 0〜360度に収める(UpdateFacingDirection と同じ範囲)
	if (yaw < 0.0f)
	{
		yaw += 360.0f;
	}

	// 移動方向も揃えておく(次の UpdateFacingDirection で元の向きに戻ろうとしないように)
	SetMoveDir(horizontalDir);

	SetRotation(Math::Vector3(0.0f, yaw, 0.0f));
}

void TurtleShell::StartSpinAttack()
{
	// 回転攻撃の持続時間
	m_spinAttackRemaining = m_spinAttackDuration;

	m_hitCooldownRemaining = m_hitCooldownDuration;

	m_bumpPushRate = 0.0f;

	m_hitTarget = false;
}

void TurtleShell::EndSpinAttack()
{
	m_bumpPushRate = 1.0f;

	m_attackFlg = false;
	m_attackCooldown = m_attackCooldownDuration;

	FaceDirectionImmediately(GetMoveDir());

}

void TurtleShell::StartDizzy()
{
	m_dizzyRemaining = m_dizzyDuration;

	EffectManager::Instance().CreateEffect("Stun", shared_from_this(),Math::Vector3(0,1.2,0));
}

void TurtleShell::EndDizzy()
{
	m_attackFlg = false;
	m_attackCooldown = m_attackCooldownDuration;
}

void TurtleShell::UpdateAttackCollision()
{

	auto spPlayer = m_wpPlayer.lock();
	if (!spPlayer)
	{
		return;
	}

	// 攻撃が当たっていたら
	if (m_hitTarget)
	{
		HitCoolDownRemaining();
		return;
	}

	const auto& param = m_parameter.GetParam();

	DirectX::BoundingSphere sphere;

	sphere.Center = GetBodyCenter();
	sphere.Radius = param.m_spinHitRadius * GetSizeScale();

	KdCollider::SphereInfo sphereInfo(KdCollider::TypeBump, sphere);

	if (spPlayer->Intersects(sphereInfo, nullptr))
	{
		AttackPlayer(spPlayer, param.m_knockBackPower, param.m_attackPow);

		m_hitTarget = true;
	}

	m_pDebugWire->AddDebugSphere(sphere.Center, sphere.Radius, kGreenColor);

}

void TurtleShell::OnHit(const AttackInfo attackInfo)
{

	AttackInfo info = attackInfo;

	if (ApplyDamage(attackInfo))
	{
		m_stateMachine.ChangeState<TurtleShellDieState>();
	}
	else
	{
		m_stateMachine.ChangeState<TurtleShellDamageState>();
		RePlayAnimation(TurtleShellAnimationType::GetHit);
	}
	
}

void TurtleShell::UpdateSpinAttackMove()
{

	auto spPlayer = m_wpPlayer.lock();
	if (spPlayer)
	{
		m_targetPos = spPlayer->GetPos();
	}


	Math::Vector3 moveDir = GetMoveDir();

	if (moveDir.LengthSquared() <= 0.000001f)
	{
		return;
	}

	moveDir.Normalize();


	// 回転中は、通常の移動速度に SpinSpeedBonus を足した速さで動く
	const float spinSpeed = m_parameter.GetParam().m_moveSpeed + m_parameter.GetParam().m_spinSpeedBonus;
	Math::Vector3 move = moveDir * spinSpeed * 60.0f * m_deltaTime;

	for (auto aabb : AABBCollisionManager::Instance().GetAABBCollisionList())
	{
		if (!aabb)
		{
			continue;
		}

		const auto& box = aabb->GetBox();

		Math::Vector3 boxCenter = box.Center;
		Math::Vector3 boxExtents = box.Extents;

		Math::Vector3 boxMin = boxCenter - boxExtents;
		Math::Vector3 boxMax = boxCenter + boxExtents;

		float toi = 0.0f;
		Math::Vector3 normal = Math::Vector3::Zero;

		bool hit = CollisionMath::SphereSweepVsAABB(
			GetBumpSphere().Center,
			move,
			GetBumpSphere().Radius,
			boxMin,
			boxMax,
			toi,
			normal);

		if (!hit)
		{
			continue;
		}

		float dot = moveDir.Dot(normal);

		if (dot < 0.0f)
		{
			Math::Vector3 reflectDir = moveDir - 2.0f * dot * normal;

			if (reflectDir.LengthSquared() > 0.000001f)
			{
				reflectDir.Normalize();
				moveDir = reflectDir;
				SetMoveDir(moveDir);
			}
		}

		break;
	}

	for (auto weakObj : CollisionManager::Instance().GetObjects(CollisionLayer::Gate))
	{
		auto obstacle = dynamic_cast<const IObstacle*>(weakObj.lock().get());

		if (!obstacle)
		{
			continue;
		}

		float toi = 0.0f;
		Math::Vector3 normal = Math::Vector3::Zero;

		bool hit = obstacle->SweepSphere(
			GetBumpSphere().Center,
			move,
			GetBumpSphere().Radius,
			toi,
			normal);

		if (!hit)
		{
			continue;
		}

		float dot = moveDir.Dot(normal);

		if (dot < 0.0f)
		{
			Math::Vector3 reflectDir = moveDir - 2.0f * dot * normal;

			if (reflectDir.LengthSquared() > 0.000001f)
			{
				reflectDir.Normalize();
				moveDir = reflectDir;
				SetMoveDir(moveDir);
			}
		}

		break;
	}

	move = moveDir * spinSpeed * 60.0f * m_deltaTime;
	AddPendingMove(move);

}

bool TurtleShell::SpinAttackRemaining()
{

	m_spinAttackRemaining -= m_deltaTime;

	if (m_spinAttackRemaining <= 0)
	{
		return true;
	}

	return false;
}

bool TurtleShell::DizyyRemaining()
{
	m_dizzyRemaining -= m_deltaTime;

	if (m_dizzyRemaining <= 0)
	{
		return true;
	}

	return false;
}

void TurtleShell::ApplyParameter()
{
	const auto& param = m_parameter.GetParam();

	// スフィアの高さと半径
	m_bumpSphereOffsetY = param.m_bumpSphereOffsetY;
	m_bumpSphereRadius = param.m_bumpSphereRadius;

	m_health.Init(param.m_maxHP);

	// 重力加速度をパラメータから反映
	SetGravityAcceleration(param.m_gravityAcceleration);

	m_reachDistance = param.m_reachDistance;
	m_reachDistanceMargin = param.m_reachDistanceMargin;
	m_attackCooldownDuration = param.m_attackCooldown;
	m_dizzyDuration = param.m_dizzyDuration;
	m_spinAttackDuration = param.m_spinDuration;
	m_hitCooldownDuration = param.m_spinHitCooldown;

}

void TurtleShell::HitCoolDownRemaining()
{
	m_hitCooldownRemaining -= m_deltaTime;

	if (m_hitCooldownRemaining<= 0)
	{
		m_hitCooldownRemaining = m_hitCooldownDuration;
		m_hitTarget = false;
	}
}

void TurtleShell::UpdateAnimation()
{
	m_animation.Update(m_deltaTime);
}

void TurtleShell::PlayWalkAnimation()
{
	PlayAnimation(TurtleShellAnimationType::Walk);
}

void TurtleShell::PlayIdleAnimation()
{
	PlayAnimation(TurtleShellAnimationType::Idle);
}