#include "BombWaitingState.h"

#include"../../Bomb.h"

#include"BombNormalState.h"
#include"BombLaunchState.h"

void BombWaitingState::OnStart(Bomb* bomb)
{
	bomb->PlayAnimation(BombAnimationType::Idle);
}

void BombWaitingState::OnUpdate(Bomb* bomb)
{
	if (bomb->IsLaunch())
	{
		m_pMachine->ChangeState<BombLaunchState>();
		return;
	}

	// 戦闘状態になったら次のステートに変える
	if (bomb->IsRoomCombat())
	{
		m_pMachine->ChangeState<BombNormalState>();
		return;
	}

	// 一定の範囲をランダムに歩く
	if (bomb->UpdateRandomWalk())
	{
		bomb->PlayAnimation(BombAnimationType::Walk);
	}
	else
	{
		bomb->PlayAnimation(BombAnimationType::Idle);
	}

	bomb->UpdateFacingDirection();
}

void BombWaitingState::OnExit(Bomb* bomb)
{

}
