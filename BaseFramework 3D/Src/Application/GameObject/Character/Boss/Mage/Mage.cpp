#include "Mage.h"

#include"../../../../System/CollisionManager/CollisionManager.h"

#include"../../Player/Player.h"

#include"../../../../Scene/SceneManager.h"

#include"../../../Gimmick/EnemySpawner/EnemySpawnerManager.h"
#include"MageMagicCircle/MageMagicCircleManager.h"
#include"MageMagicSector/MageMagicSectorManager.h"
#include"MageBeam/MageBeamManager.h"
#include"MageBeam/MageBeamDesc.h"
#include"MageBolt/MageBoltManager.h"
#include"MageBolt/MageBoltDesc.h"

#include"../../../Gimmick/Room/Room.h"
#include"../../../Gimmick/Room/RoomManager.h"

#include"../../../HPBar/BossHPBar/BossHPBar.h"

#include"State/States/MageNormalState.h"
#include"State/States/MageIntroState.h"
#include"State/States/MageDieState.h"
#include"State/States/MageDamageState.h"

namespace
{
	// Parameterのエフェクト設定 → 魔法円のエフェクト設定
	MageMagicCircleEffect ToCircleEffect(const MageParameter::EffectParam& effect)
	{
		MageMagicCircleEffect result;

		result.fileName = effect.m_fileName;
		result.size = effect.m_size;
		result.speed = effect.m_speed;
		result.startFrame = static_cast<float>(effect.m_startFrame);
		result.endFrame = static_cast<float>(effect.m_endFrame);

		return result;
	}
}

void Mage::Init()
{
	if (!m_spModel)
	{
		// パラメータ初期化(当たり判定の大きさに使うので、モデル生成より先に読み込む)
		m_parameter.Init();

		ApplyParameter();

		InitCharacterModel("Asset/Models/Boss/Mage/Mage.gltf", "Mage", "Mage");

		// アニメーションクラス初期化
		m_animation.Init(m_spModel);
		
		m_stateMachine.Start(this);
		m_stateMachine.ChangeState<MageIntroState>();
	}

	BossBase::Init();

	CollisionManager::Instance().RegisterObject(CollisionLayer::CharacterBump, shared_from_this());

	SetPos({ 0.0f,0.0f,0.0f });
	SetScale(m_parameter.GetParam().m_scale);
}

void Mage::Update()
{
	if (!m_initPos)
	{
		m_roomCenter = GetPos();
		m_initPos = true;
	}

	// デバッグキー
	if(!m_stateMachine.IsState<MageIntroState>()&&
		!m_stateMachine.IsState<MageDieState>())
	{
		if (GetAsyncKeyState('1') & 0x8000)
		{
			m_stateMachine.ChangeState<MageDieState>();
			m_health.Kill();
		}

		UpdateDebugPatternKey();
	}

	UpdateGravity();

	m_stateMachine.Update();
}

void Mage::PostUpdate()
{
	BossBase::PostUpdate();

	UpdateAnimation();

	DrawBumpDebugSphere();

}

void Mage::SetUpReference()
{
	BossBase::SetUpReference();
}

void Mage::CreateHPBar()
{
	std::shared_ptr<BossHPBar>hpBar = std::make_shared<BossHPBar>();

	hpBar->SetNamePrateParam(GetFactoryClassName(), 229, 30);
	hpBar->Init();
	hpBar->SetBoss(std::dynamic_pointer_cast<BossBase>(shared_from_this()));

	SceneManager::Instance().AddObject(hpBar);
}

void Mage::DrawParameterInspector()
{
	m_parameter.DrawInspecter();

	// 当たり判定球の変更をすぐに反映
	const auto& bumpParam = m_parameter.GetParam();
	SetBumpSphere(bumpParam.m_bumpSphereOffsetY, bumpParam.m_bumpSphereRadius);
}

void Mage::PlayWalkAnimation()
{
	PlayAnimation(MageAnimationType::Walk);
}

void Mage::PlayIdleAnimation()
{
	PlayAnimation(MageAnimationType::Idle);
}

void Mage::ApplyParameter()
{
	const auto& param = m_parameter.GetParam();

	m_health.Init(param.m_maxHP);

	// スフィアの高さと半径
	m_bumpSphereOffsetY = param.m_bumpSphereOffsetY;
	m_bumpSphereRadius = param.m_bumpSphereRadius;

	// 重力加速度をパラメータから反映
	SetGravityAcceleration(param.m_gravityAcceleration);

	m_reachDistance = param.m_reachDistance;
	m_reachDistanceMargin = param.m_reachDistanceMargin;

	m_attackCooldownDuration = param.m_attackCooldown;
	m_attackCooldown = m_attackCooldownDuration;

}

void Mage::UpdateAnimation()
{
	m_animation.Update(m_deltaTime);
}

void Mage::PlayAnimation(MageAnimationType type)
{
	m_animation.Play(type);
}

void Mage::RePlayAnimation(MageAnimationType type)
{
	m_animation.RePlay(type);
}

void Mage::OnHit(const AttackInfo attackInfo)
{
	// 倒された後は攻撃を受けない
	if (m_health.IsDead())
	{
		return;
	}

	// 倒された時は、撃破ヒットストップが入って、やられ状態へ切り替わる
	if (ApplyDamage(attackInfo))
	{
		m_stateMachine.ChangeState<MageDieState>();
	}
	else
	{
		// ひるみ中に被弾したときは、アニメーションを最初から再生し直す
		if (m_stateMachine.IsState<MageDamageState>())
		{
			RePlayAnimation(MageAnimationType::GetHit);
			return;
		}

		if(m_stateMachine.IsState<MageNormalState>())
		{
			m_stateMachine.ChangeState<MageDamageState>();
		}
	}
}

void Mage::UpdateAttack()
{
	m_attackCooldown -= m_deltaTime;

	if (m_attackCooldown <= 0.0f)
	{
		m_attackFlg = true;
	}
}

void Mage::EndAttack()
{
	m_attackFlg = false;
	m_attackCooldown = m_attackCooldownDuration;
}

void Mage::CancelAllAttacks()
{
	MageMagicCircleManager::Instance().CancelAll();
	MageMagicSectorManager::Instance().CancelAll();
	MageBeamManager::Instance().CancelAll();
	MageBoltManager::Instance().CancelAll();
}

void Mage::UpdateDebugPatternKey()
{
	// 4〜9キーに、攻撃パターンをMageAttackPatternの並び順で割り当てる
	static const char* kPatternNames[] =
	{
		"Summon", "TargetCircle", "ForwardSector", "Bolt", "NovaCircle", "Beam"
	};

	static_assert(sizeof(kPatternNames) / sizeof(kPatternNames[0]) == static_cast<size_t>(MageAttackPattern::Num),
		"MageAttackPatternを増減したら、kPatternNamesも合わせる");

	// 0キー : 固定を解除して、通常の抽選に戻す
	if (GetAsyncKeyState('0') & 0x8000)
	{
		if (m_debugFixedPattern.has_value())
		{
			m_debugFixedPattern.reset();

			KdDebugGUI::Instance().AddLog("Mage debug : attack pattern = Random\n");
		}

		return;
	}

	// 4〜9キー : そのパターンに固定する
	for (int i = 0; i < static_cast<int>(MageAttackPattern::Num); ++i)
	{
		// 9キーまでしか割り当てられない
		if ('4' + i > '9')
		{
			break;
		}

		if (!(GetAsyncKeyState('4' + i) & 0x8000))
		{
			continue;
		}

		const auto pattern = static_cast<MageAttackPattern>(i);

		// 押しっぱなしの間にログが出続けないよう、変わったときだけ出す
		if (m_debugFixedPattern != pattern)
		{
			m_debugFixedPattern = pattern;

			KdDebugGUI::Instance().AddLog("Mage debug : attack pattern = %s\n", kPatternNames[i]);
		}

		return;
	}
}

MageAttackPattern Mage::SelectAttackPattern()
{
	// デバッグキーで固定されているときは、抽選せずにそのパターンを返す
	// (HP50%以下限定などの条件も無視する)
	if (m_debugFixedPattern.has_value())
	{
		return *m_debugFixedPattern;
	}

	std::vector<float> weights(static_cast<size_t>(MageAttackPattern::Num), 1.0f);

	// HP50%を超えている間は、後半専用パターンを除外する
	if (!IsSecondPhase())
	{
		weights[static_cast<size_t>(MageAttackPattern::Beam)] = 0.0f;
	}
	else
	{
		weights[static_cast<size_t>(MageAttackPattern::Bolt)] = 0.0f;
	}

	// プレイヤーに到達していない場合は近接系の攻撃は抽選されない
	if (!HasReachedTarget())
	{
		weights[static_cast<size_t>(MageAttackPattern::ForwardSector)] = 0.0f;
	}

	// プレイヤーとの距離が近ければ選ばれない
	if (GetTargetDir().Length() <= m_parameter.GetParam().m_reachDistance)
	{
		weights[static_cast<size_t>(MageAttackPattern::Bolt)] = 0.0f;
	}

	// 敵が部屋にいる場合生成しない
	if (auto room = RoomManager::Instance().GetCurrentRoom())
	{
		if (room->CountAliveEnemies() >= 1)
		{
			weights[static_cast<size_t>(MageAttackPattern::Summon)] = 0.0f;
		}
	}

	int index = LotteryPattern(weights);

	if (index < 0)
	{
		return MageAttackPattern::Bolt;
	}

	return static_cast<MageAttackPattern>(index);
}

void Mage::RequestSummon()
{
	const auto& param = m_parameter.GetParam().m_summon;

	EnemySpawnerRequest request;

	request.count = param.m_count;
	request.interval = param.m_spawnInterval;

	// ボスのいる部屋のスポナーに、敵の生成を頼む
	EnemySpawnerManager::Instance().RequestSpawn(GetPos(), request);
}

std::shared_ptr<MageMagicCircle> Mage::CastTargetCircle()
{
	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return nullptr;
	}

	Math::Vector3 targetPos = spPlayer->GetPos();

	targetPos.y = GetPos().y;

	const auto& param = m_parameter.GetParam().m_targetCircle;

	MageMagicCircleDesc desc;

	desc.pos = targetPos;
	desc.radius = param.m_radius;
	desc.telegraphTime = param.m_telegraph;
	desc.hitDelay = param.m_hitDelay;
	desc.hitEndProgress = param.m_hitEndProgress;
	desc.damage = param.m_damage;
	desc.effect = ToCircleEffect(param.m_effect);
	desc.sePath = param.m_sePath;

	return MageMagicCircleManager::Instance().CreateMagicCircle(desc);
}

std::shared_ptr<MageMagicSector> Mage::CastForwardSector()
{
	const auto& param = m_parameter.GetParam().m_forwardSector;

	MageMagicSectorDesc desc;

	desc.pos = GetPos();
	desc.dir = m_mWorld.Backward();
	desc.angleDeg = param.m_angle;
	desc.radius = param.m_radius;
	desc.telegraphTime = param.m_telegraph;
	desc.hitDelay = param.m_hitDelay;
	desc.hitEndProgress = param.m_hitEndProgress;
	desc.damage = param.m_damage;

	const auto& effect = param.m_effect;

	desc.effect.fileName = effect.m_fileName;
	desc.effect.size = effect.m_size;
	desc.effect.speed = effect.m_speed;
	desc.effect.startFrame = static_cast<float>(effect.m_startFrame);
	desc.effect.endFrame = static_cast<float>(effect.m_endFrame);
	desc.effect.rotation = GetEffectRotation(effect.m_rotationY);

	return MageMagicSectorManager::Instance().CreateMagicSector(desc);
}

void Mage::FireBolt()
{
	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	// パラメータを取得
	const auto& param = m_parameter.GetParam().m_bolt;

	// 発射位置をセット
	Math::Vector3 spawnPos = GetPos() + Math::Vector3(0.0f, param.m_spawnHeight, 0.0f);

	// 位置を少し前方にする
	spawnPos += m_mWorld.Backward() * 1.5f;

	// 飛ばす方向を作る
	Math::Vector3 dir = (spPlayer->GetPos() + Math::Vector3(0.0f, param.m_aimHeight, 0.0f)) - spawnPos;

	// 正規化
	if (dir.LengthSquared() > 0.000001f)
	{
		dir.Normalize();
	}

	MageBoltDesc desc;

	// パラメータをセット
	desc.pos = spawnPos;
	desc.dir = dir;
	desc.speed = param.m_speed;
	desc.radius = param.m_radius;
	desc.damage = param.m_damage;
	desc.knockBackPower = param.m_knockBack;
	desc.lifeTime = param.m_lifeTime;

	// マネージャー経由で弾を作る
	MageBoltManager::Instance().CreateBolt(
		std::dynamic_pointer_cast<CharacterBase>(shared_from_this()),
		desc);
}

std::shared_ptr<MageMagicCircle> Mage::CastNovaCircle()
{
	const auto& param = m_parameter.GetParam().m_novaCircle;

	MageMagicCircleDesc desc;

	desc.pos = GetPos();
	desc.radius = param.m_radius;
	desc.telegraphTime=0.0f;
	desc.hitDelay = param.m_hitDelay;
	desc.hitEndProgress = param.m_hitEndProgress;
	desc.damage = param.m_damage;
	desc.effect = ToCircleEffect(param.m_effect);
	desc.sePath = param.m_sePath;

	return MageMagicCircleManager::Instance().CreateMagicCircle(desc);
}

Math::Vector3 Mage::GetEffectRotation(const float value)const
{
	// エフェクト側の初期正面とキャラクターの正面が180度ズレているため補正
	Math::Vector3 rotation = GetRotation();
	rotation.y += value;

	return rotation;
}

std::shared_ptr<MageBeam> Mage::FireBeam(const MageParameter::Beam& param)
{
	MageBeamDesc desc;

	GetBeamPose(param, desc.pos, desc.dir);

	desc.length = param.m_length;
	desc.width = param.m_width;
	desc.damage = param.m_damage;
	desc.duration = param.m_duration;
	desc.hitDelay = param.m_hitDelay;
	desc.hitInterval = param.m_hitInterval;

	const auto& effect = param.m_beamEffect;

	desc.effect.fileName = effect.m_fileName;
	desc.effect.size = effect.m_size;
	desc.effect.speed = effect.m_speed;
	desc.effect.startFrame = static_cast<float>(effect.m_startFrame);
	desc.effect.endFrame = static_cast<float>(effect.m_endFrame);
	desc.effect.rotation = GetEffectRotation(effect.m_rotationY);
	desc.effect.effectPos = GetAttackEffectPos(effect);

	return MageBeamManager::Instance().CreateBeam(desc);
}

void Mage::GetBeamPose(const MageParameter::Beam& param, Math::Vector3& outPos, Math::Vector3& outDir)const
{
	// ボス中心ではなく、ボスの前方に押し出した位置を基準にする
	outDir = m_mWorld.Backward();
	outPos = GetPos() + outDir * param.m_forwardOffset;
}

Math::Vector3 Mage::GetAttackEffectPos(const MageParameter::EffectParam& effect)const
{
	return (GetPos() + Math::Vector3(0.0f, effect.m_heightOffset, 0.0f)) + m_mWorld.Backward() * effect.m_forwardOffset;
}

std::weak_ptr<KdEffekseerObject> Mage::PlayAttackEffect(const MageParameter::EffectParam& effect)const
{
	return KdEffekseerManager::Instance().Play(
		effect.m_fileName,
		GetAttackEffectPos(effect),
		effect.m_size,
		effect.m_speed,
		false,
		effect.m_startFrame,
		effect.m_endFrame,
		GetEffectRotation(effect.m_rotationY));
}

Math::Vector3 Mage::GetTargetDir()
{
	auto spPlayer = m_wpPlayer.lock();
	if (!spPlayer)
	{
		return Math::Vector3::Zero;
	}

	Math::Vector3 dir = spPlayer->GetPos() - GetPos();

	return dir;
}