#include "BeholderNormalState.h"

#include"../../Beholder.h"

#include"BeholderSparkAttackState.h"
#include"BeholderChargeShotState.h"

void BeholderNormalState::OnStart(Beholder* beholder)
{
	beholder->PlayAnimation(BeholderAnimationType::Idle);
}

void BeholderNormalState::OnUpdate(Beholder* beholder)
{
	beholder->UpdateFacingDirection();
	beholder->UpdateMove();

	beholder->UpdateAttack();

	if (!beholder->IsAttack())
	{
		return;
	}

	switch (beholder->SelectAttackPattern())
	{
	case Beholder::BeholderAttackPattern::SparkAttack:
		m_pMachine->ChangeState<BeholderSparkAttackState>();
		break;
	case Beholder::BeholderAttackPattern::ChargeShot:
		m_pMachine->ChangeState<BeholderChargeShotState>();
		break;
	}

}

void BeholderNormalState::OnExit(Beholder* beholder)
{

}
