#include "SlimeWaitingState.h"

#include"../../Slime.h"

#include"SlimeNormalState.h"
#include"SlimeLaunchState.h"

void SlimeWaitingState::OnStart(Slime* slime)
{
	slime->PlayAnimation(SlimeAnimationType::Idle);
}

void SlimeWaitingState::OnUpdate(Slime* slime)
{
	if (slime->IsLaunch())
	{
		m_pMachine->ChangeState<SlimeLaunchState>();
		return;
	}

	// 戦闘状態になったら次のステートに変える
	if (slime->IsRoomCombat())
	{
		m_pMachine->ChangeState<SlimeNormalState>();
		return;
	}

	// 一定の範囲をランダムに歩く
	if (slime->UpdateRandomWalk())
	{
		slime->PlayAnimation(SlimeAnimationType::Walk);
	}
	else
	{
		slime->PlayAnimation(SlimeAnimationType::Idle);
	}

	slime->UpdateFacingDirection();
}

void SlimeWaitingState::OnExit(Slime* slime)
{

}
