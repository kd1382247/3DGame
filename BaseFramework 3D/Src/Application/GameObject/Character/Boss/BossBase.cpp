#include "BossBase.h"

#include"../../../System/GameObjectFinder/GameObjectFinder.h"

#include"../Player/Player.h"

#include"../../Camera/TPSCamera/TPSCamera.h"

#include"../../FlyText/FlyTextManager.h"

#include"../../../System/TimeManager/TimeManager.h"

namespace
{
	// 撃破した瞬間のヒットストップの最低時間(秒)
	// (攻撃側の値がこれより短くても、ボスを倒した手応えが出るようにする)
	constexpr float kMinKillHitStop = 0.3f;

	// 撃破演出のカメラが、よろけ続ける時間の上限(秒)
	// (演出は死亡アニメーションが終わるとEndDefeatDirectionで終わる。これは終わりの合図が来なかった時の保険)
	constexpr float kDefeatStaggerLimit = 3.0f;
}

void BossBase::Init()
{
	// カテゴリーをセット
	SetObjectCategory(ObjectCategory::Character);
	m_bumpPushRate = 0.0f;
}

void BossBase::PostUpdate()
{
	CharacterBase::PostUpdate();
}

void BossBase::SetUpReference()
{
	m_wpPlayer = GameObjectFinder::Instance().FindObject<Player>();

	m_wpCamera = GameObjectFinder::Instance().FindObject<TPSCamera>();
}

void BossBase::DrawInspectorHeader()
{
	CharacterBase::DrawInspectorHeader();

	// 対応する部屋(None のときは、部屋に関係なく動く)
	m_roomLink.DrawCombo();
}

void BossBase::DrawInspector()
{
	DrawParameterInspector();
}

nlohmann::json BossBase::SaveData() const
{
	// 位置・回転・大きさなどの共通データ
	nlohmann::json json = CharacterBase::SaveData();

	// 自分が設置された部屋の名前(選んでいない時は空 = None)
	m_roomLink.SaveData(json);

	return json;
}

void BossBase::LoadData(const nlohmann::json& json)
{
	CharacterBase::LoadData(json);

	// キーが無い古いステージは、部屋と紐づけない(None)まま動く
	m_roomLink.LoadData(json);
}

void BossBase::OnHit(const AttackInfo attackInfo)
{
	ApplyDamage(attackInfo);
}

bool BossBase::ApplyDamage(const AttackInfo& attackInfo)
{
	const bool isDead = m_health.TakeDamage(attackInfo.m_damage);

	FlyTextManager::Instance().CreateDamateText(attackInfo.m_damage, GetPos(),m_flyTextPath);

	PlayHitEffect();

	// 倒した瞬間だけ、ヒットストップとスロー演出をする
	if (isDead)
	{
		TimeManager::Instance().StartHitStop(std::max(attackInfo.m_killHitStop, kMinKillHitStop));
		TimeManager::Instance().StartSlowMotion(0.3f,2.0f);
	}

	return isDead;
}

void BossBase::UpdateMove()
{
	
	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	Math::Vector3 targetDir = spPlayer->GetPos() - GetPos();

	// X・Z平面だけで移動・到着判定する
	targetDir.y = 0.0f;

	SetMoveDir(targetDir);

	float distance = targetDir.Length();

	// 到達判定の距離は、キャラの大きさに合わせる
	const float sizeScale = GetSizeScale();


	if (m_hasReachedTarget)
	{
		if (distance > m_reachDistanceMargin * sizeScale)
		{
			m_hasReachedTarget = false;
			PlayWalkAnimation();
		}
		else
		{
			PlayIdleAnimation();
			return;
		}
	}
	else
	{
		if (distance < m_reachDistance * sizeScale)
		{
			m_hasReachedTarget = true;

			PlayIdleAnimation();

			return;
		}
		else
		{
			PlayWalkAnimation();
		}
	}

	float moveSpeed = GetMoveSpeed();

	if (distance < moveSpeed)
	{
		moveSpeed = distance;
	}

	targetDir.Normalize();


	Math::Vector3 move = targetDir * (moveSpeed * 60.0f) * m_deltaTime;

	AddPendingMove(move);
}

void BossBase::SetTargetDir()
{

	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	Math::Vector3 targetDir = spPlayer->GetPos() - GetPos();

	// X・Z平面だけで移動・到着判定する
	targetDir.y = 0.0f;

	SetMoveDir(targetDir);
}

void BossBase::HoldIdle()
{
	PlayIdleAnimation();
}

void BossBase::StartCameraIntro()
{
	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return;
	}

	// ボスの正面(キャラの前方向は、ワールド行列のBackward)へカメラが回り込む
	Math::Vector3 bossForward = Math::Vector3::TransformNormal(Math::Vector3::Backward, m_mWorld);

	TPSCamera::BossIntroParam param;
	spCamera->StartBossIntro(GetPos(), bossForward, param);
}

void BossBase::StartDefeatDirection()
{
	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return;
	}

	// ボスの正面(キャラの前方向は、ワールド行列のBackward)へカメラが回り込む
	TPSCamera::BossIntroParam param;
	param.staggerDuration = kDefeatStaggerLimit;

	spCamera->StartBossDefeat(GetPos(),param);
}

void BossBase::EndDefeatDirection()
{
	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return;
	}

	// カメラが元の位置に戻り始める
	spCamera->EndBossDefeat();
}

void BossBase::StartCameraRoar()
{
	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return;
	}

	spCamera->StartRoar();
}

bool BossBase::IsCameraIntroHold()
{
	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return true; 
	}
	
	return spCamera->IsBossIntroHold();

}

bool BossBase::IsBossIntroPlaying()
{

	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return false;
	}

	return spCamera->IsBossIntroPlaying();
}

bool BossBase::IsRoomCombat()
{
	// 部屋と紐づいているか
	if (!IsRoomHasLink()) { return false; }

	auto spRoom = m_roomLink.GetRoom();

	if (!spRoom) { return false; }

	// 戦闘中ならtrueを返す
	return spRoom->IsCombat();
}

void BossBase::PlayDeathSmoke()
{

	KdEffekseerManager::Instance().
		Play("Common/Smoke/Smoke_purple.efkefc", GetPos(), 1.0f, 0.7f, false);

	// SEを流す
	KdAudioManager::Instance().PlaySE("Asset/Data/Sound/SE/Enemy/Death/Death.wav");
}


bool BossBase::IsSecondPhase()const
{
	return m_health.GetCurrentHP() <= m_health.GetMaxHP() / 2;
}

int BossBase::LotteryPattern(const std::vector<float>& weights)const
{
	float total = 0.0f;

	for (const float weight : weights)
	{
		if (weight > 0.0f)
		{
			total += weight;
		}
	}

	if (total <= 0.0f)
	{
		return -1;
	}

	float lot = KdRandom::GetFloat(0.0f, total);

	float sum = 0.0f;

	for (size_t i = 0; i < weights.size(); i++)
	{
		if (weights[i] <= 0.0f)
		{
			continue;
		}

		sum += weights[i];

		if (lot <= sum)
		{
			return static_cast<int>(i);
		}
	}

	return -1;
}

void BossBase::PlayHitEffect()
{

	auto spPlayer = m_wpPlayer.lock();

	Math::Vector3 playerPos = {};

	if (spPlayer)
	{
		playerPos = spPlayer->GetPos();
	}

	Math::Vector3 bossDir = playerPos - GetPos();

	bossDir.y = 0.0f;
	if (bossDir.LengthSquared() <= 0.000001f)
	{
		bossDir = Math::Vector3::Backward;
	}
	bossDir.Normalize();

	// ボスから見てプレイヤーの方向に、エフェクトの位置を持っていく
	// エフェクトの位置は、キャラの大きさに合わせる
	Math::Vector3 effectPos = GetPos() + bossDir * (0.8f * GetSizeScale()) + Math::Vector3(0.0f, 0.8f * GetScale().y, 0.0f);


	KdEffekseerManager::Instance().
		Play("Common/Hit/Slash_hit.efkefc", effectPos, 0.3f, 0.8f, false);

	KdEffekseerManager::Instance().
		Play("Common/Hit/Star_hit.efkefc", effectPos, 0.3f, 0.6f, false);

	KdEffekseerManager::Instance().
		Play("Common/Hit/Flash_hit.efkefc", effectPos, 0.4f, 0.6f, false);
}
