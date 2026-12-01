#include "StarFishWaitingState.h"

#include"../../StarFish.h"

#include"StarFishNormalState.h"
#include"StarFishLaunchState.h"

void StarFishWaitingState::OnStart(StarFish* starFish)
{
	starFish->PlayAnimation(StarFishAnimationType::Idle);
}

void StarFishWaitingState::OnUpdate(StarFish* starFish)
{
	if (starFish->IsLaunch())
	{
		m_pMachine->ChangeState<StarFishLaunchState>();
		return;
	}

	// 戦闘状態になったら次のステートに変える
	if (starFish->IsRoomCombat())
	{
		m_pMachine->ChangeState<StarFishNormalState>();
		return;
	}

	// 一定の範囲をランダムに歩く
	if (starFish->UpdateRandomWalk())
	{
		starFish->PlayAnimation(StarFishAnimationType::Walk);
	}
	else
	{
		starFish->PlayAnimation(StarFishAnimationType::Idle);
	}

	starFish->UpdateFacingDirection();
}

void StarFishWaitingState::OnExit(StarFish* starFish)
{

}
