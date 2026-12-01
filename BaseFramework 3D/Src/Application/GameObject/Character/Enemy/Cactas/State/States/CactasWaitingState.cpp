#include "CactasWaitingState.h"

#include"CactasNormalState.h"

#include"CactasLaunchState.h"

void CactasWaitingState::OnStart(Cactas* cactas)
{
	cactas->PlayAnimation(CactasAnimationType::Idle);
}

void CactasWaitingState::OnUpdate(Cactas* cactas)
{

	if (cactas->IsLaunch())
	{
		m_pMachine->ChangeState<CactasLaunchState>();
		return;
	}

	// 戦闘状態になったら次のステートに変える
	if (cactas->IsRoomCombat())
	{
		m_pMachine->ChangeState<CactasNormalState>();
		return;
	}

	// 一定の範囲をランダムに歩く
	if (cactas->UpdateRandomWalk())
	{
		cactas->PlayAnimation(CactasAnimationType::Walk);
	}
	else
	{
		cactas->PlayAnimation(CactasAnimationType::Idle);
	}
	cactas->UpdateFacingDirection();
}

void CactasWaitingState::OnExit(Cactas * cactas)
{

}
