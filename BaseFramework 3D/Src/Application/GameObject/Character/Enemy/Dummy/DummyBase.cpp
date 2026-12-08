#include "DummyBase.h"

#include"../../../../Editor/EditorManager.h"

#include"../../Player/Player.h"

#include"../../../../System/TimeManager/TimeManager.h"

void DummyBase::UpdateHomePos()
{
	// プレイ中は最初の1回だけ記録する(エディタ編集中は、動かした位置に追従させる)
	if (m_isHomeRecorded && !EditorManager::Instance().IsEditing())
	{
		return;
	}

	m_homePos = GetPos();

	// 元の向き(今のY回転が向いている水平方向)
	m_homeFacingDir = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(GetRotation().y)).Backward();

	m_isHomeRecorded = true;
}

float DummyBase::GetDistanceFromHome()const
{
	Math::Vector3 diff = GetPos() - m_homePos;

	// Y成分はいらない
	diff.y = 0.0f;

	return diff.Length();
}

void DummyBase::UpdateReach()
{
	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		m_hasReachedTarget = false;
		return;
	}

	Math::Vector3 toPlayer = spPlayer->GetPos() - GetPos();

	// Y成分はいらない
	toPlayer.y = 0.0f;

	const float distance = toPlayer.Length();

	// 到達判定の距離と、「離れた」とみなす距離は、キャラの大きさに合わせる
	const float reachDistance = GetReachDistance();
	const float leaveDistance = reachDistance + GetReachDistanceMargin();

	if (m_hasReachedTarget)
	{
		// 到達距離に余白を足した距離より離れたら、到達を解除
		if (distance > leaveDistance)
		{
			m_hasReachedTarget = false;
		}
	}
	else
	{
		if (distance < reachDistance)
		{
			m_hasReachedTarget = true;
		}
	}
}

void DummyBase::UpdateFacing()
{
	// 基本は元の向きの逆 (プレイヤーを向いていない時の向き)
	Math::Vector3 targetDir = -m_homeFacingDir;

	auto spPlayer = m_wpPlayer.lock();

	if (spPlayer)
	{
		Math::Vector3 toPlayer = spPlayer->GetPos() - GetPos();
		toPlayer.y = 0.0f;

		// プレイヤーが、向き始める距離より近くにいたら、プレイヤーの方を向く(距離はキャラの大きさに合わせる)
		if (toPlayer.Length() < GetFaceDistance() * GetSizeScale())
		{
			targetDir = toPlayer;
		}
		// プレイヤーを向いていなくて、元の位置から離れている(飛ばされた)時は、向きを変えない
		// (元の位置に戻ってから、元の向きに戻る)
		else if (GetDistanceFromHome() > GetReturnStartDistance())
		{
			return;
		}
	}

	SetMoveDir(targetDir);

	UpdateFacingDirection();
}

void DummyBase::RecordHit()
{
	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	switch (spPlayer->GetCurrentAttackType())
	{
	case Player::AttackType::NormalAttack:

		// コンボの最後(三段目)だけ数える
		if (spPlayer->GetAttack().IsLastCombo())
		{
			++m_finisherHitCount;
		}

		break;

	case Player::AttackType::SpinAttack:

		m_lastSpinHitId = spPlayer->GetSpinAttackId();

		break;

	default:
		break;
	}
}

void DummyBase::StartDown()
{
	m_downTimer = 0.0f;
	m_hasReachedTarget = false;

	// 攻撃の途中だった場合に備えて、攻撃関係の状態を元に戻す
	ResetAttackPulse();
	EndAttack();
}

bool DummyBase::UpdateDown()
{
	m_downTimer += m_deltaTime;

	if (m_downTimer < GetReviveTime())
	{
		return false;
	}

	// HPを満タンに戻して復活
	m_health.Init(m_health.GetMaxHP());

	return true;
}

void DummyBase::StartSpawn()
{
	m_isSpawning = true;
	m_spawnTimer = 0.0f;

	// 大きさ0から始める (描画だけ。当たり判定には影響しない)
	m_drawScaleRate = 0.0f;

	PlayWhiteSmokeEffect();
}

void DummyBase::UpdateSpawn()
{
	if (!m_isSpawning)
	{
		return;
	}

	// スローモーションやヒットストップの影響を受けないように、実時間で進める
	m_spawnTimer += TimeManager::Instance().GetUnscaleeDeltaTime();

	// 0〜1の進み具合
	const float rate = std::clamp(m_spawnTimer / kSpawnDuration, 0.0f, 1.0f);

	// 足元の位置は変わらず、足元から大きくなる
	m_drawScaleRate = rate;

	if (rate >= 1.0f)
	{
		m_isSpawning = false;
	}
}

void DummyBase::StartVanish()
{
	if (m_isVanishing)
	{
		return;
	}

	// 出てくる途中でも、そこから消える
	m_isSpawning = false;

	m_isVanishing = true;
	m_hasReachedTarget = false;

	// 攻撃の途中だった場合に備えて、攻撃関係の状態を元に戻す
	ResetAttackPulse();
	EndAttack();

	// 残っているノックバックで動かないようにする
	SetKnockBack(Math::Vector3::Zero);

	// やられ状態へ (煙とSEは、やられモーションが終わった時に、DieStateが出す)
	OnStartVanish();
}

bool DummyBase::UpdateAwayTimer()
{
	// 飛ばされている最中(空中)や、元の位置の近くにいる間は、数えない
	if (!IsGrounded() || GetDistanceFromHome() <= GetReturnStartDistance())
	{
		m_awayTimer = 0.0f;
		return false;
	}

	m_awayTimer += m_deltaTime;

	return m_awayTimer >= GetReturnWaitTime();
}

void DummyBase::StartReturn()
{
	m_returnStartPos = GetPos();
	m_returnTimer = 0.0f;
	m_awayTimer = 0.0f;

	// 残っているノックバックが、戻る動きの邪魔をしないようにする
	SetKnockBack(Math::Vector3::Zero);
}

bool DummyBase::UpdateReturn()
{
	// 0で割らないように、下限を決めておく
	const float duration = std::max(GetReturnDuration(), 0.01f);

	m_returnTimer += m_deltaTime;

	// 0〜1の進み具合
	const float rate = std::clamp(m_returnTimer / duration, 0.0f, 1.0f);

	// 戻り始めた位置から元の位置まで、lerpで補間した位置へ向かう移動量を作る
	// (Yは重力に任せるので、水平方向だけ動かす)
	const Math::Vector3 target = Math::Vector3::Lerp(m_returnStartPos, GetHomePos(), rate);

	Math::Vector3 move = target - GetPos();
	move.y = 0.0f;

	AddPendingMove(move);

	// 戻る方向を向く
	SetMoveDir(move);
	UpdateFacingDirection();

	return rate >= 1.0f;
}

void DummyBase::PlayPurpleSmokeEffect()
{
	KdEffekseerManager::Instance().
		Play("Common/Smoke/Smoke_purple.efkefc", GetPos(), m_smokeEffectScale, 0.7f, false);
}

void DummyBase::PlayWhiteSmokeEffect()
{
	KdEffekseerManager::Instance().
		Play("Common/Smoke/Smoke_white.efkefc", GetPos(), m_smokeEffectScale, 0.7f, false);
}

void DummyBase::UpdateAutoHeal()
{
	const Health& health = GetHealth();

	// HPが満タンの時と、0の時(復活は Down の処理が行う)は数えない
	if (health.IsDead() || health.GetCurrentHP() >= health.GetMaxHP())
	{
		m_healTimer = 0.0f;
		return;
	}

	m_healTimer += m_deltaTime;

	if (m_healTimer >= GetHealWaitTime())
	{
		m_health.Init(health.GetMaxHP());
		m_healTimer = 0.0f;
	}
}
