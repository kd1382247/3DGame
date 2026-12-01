#include "MushroomWaitingState.h"

#include"../../Mushroom.h"

#include"MushroomNormalState.h"
#include"MushroomLaunchState.h"

void MushroomWaitingState::OnStart(Mushroom* mushroom)
{
	mushroom->PlayAnimation(MushroomAnimationType::Idle);
}

void MushroomWaitingState::OnUpdate(Mushroom* mushroom)
{
	if (mushroom->IsLaunch())
	{
		m_pMachine->ChangeState<MushroomLaunchState>();
		return;
	}

	// 戦闘状態になったら次のステートに変える
	if (mushroom->IsRoomCombat())
	{
		m_pMachine->ChangeState<MushroomNormalState>();
		return;
	}

	// 一定の範囲をランダムに歩く
	if (mushroom->UpdateRandomWalk())
	{
		mushroom->PlayAnimation(MushroomAnimationType::Walk);
	}
	else
	{
		mushroom->PlayAnimation(MushroomAnimationType::Idle);
	}

	mushroom->UpdateFacingDirection();
}

void MushroomWaitingState::OnExit(Mushroom* mushroom)
{

}
