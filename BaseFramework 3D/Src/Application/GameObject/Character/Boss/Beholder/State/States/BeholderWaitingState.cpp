#include "BeholderWaitingState.h"

#include"BeholderNormalState.h"

void BeholderWaitingState::OnStart(Beholder* beholder)
{
	beholder->PlayAnimation(BeholderAnimationType::Idle);
}

void BeholderWaitingState::OnUpdate(Beholder * beholder)
{
	// 戦闘状態になったら
	if (beholder->IsRoomCombat())
	{
		m_pMachine->ChangeState<BeholderNormalState>();
	}

}

void BeholderWaitingState::OnExit(Beholder * beholder)
{
	beholder->RequestSummon();
}
