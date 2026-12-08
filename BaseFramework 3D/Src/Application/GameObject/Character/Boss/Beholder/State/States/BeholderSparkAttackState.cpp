#include "BeholderSparkAttackState.h"

#include"BeholderNormalState.h"

void BeholderSparkAttackState::OnStart(Beholder* owner)
{
	// 弾を作る
	owner->CreateSparkBullet();

	m_isStanby = false;
	m_isFire   = false;
}

void BeholderSparkAttackState::OnUpdate(Beholder * owner)
{
	owner->SetTargetDir();
	owner->UpdateFacingDirection();
	

	if (!m_isStanby)
	{
		// 弾が待機状態になったら
		if (owner->IsStandbySparkBullet())
		{
			owner->PlayAnimation(BeholderAnimationType::EnergyAttack);

			m_isStanby = true;
		}
	}
	else
	{
		if (!m_isFire)
		{
			if (owner->AnimProgress() >= 0.7f)
			{
				owner->FireSparkBullet();

				m_isFire = true;
			}
		}

		// 発射アニメーションが終わったら飛ばす
		if (owner->IsAnimationFinished())
		{
			m_pMachine->ChangeState<BeholderNormalState>();
		}
	}
}

void BeholderSparkAttackState::OnExit(Beholder * owner)
{
	owner->EndAttack();
}
