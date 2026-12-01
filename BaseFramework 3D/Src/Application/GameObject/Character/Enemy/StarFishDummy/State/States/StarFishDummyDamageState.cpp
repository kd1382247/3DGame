#include "StarFishDummyDamageState.h"

#include"../../StarFishDummy.h"

#include"StarFishDummyNormalState.h"

void StarFishDummyDamageState::OnStart(StarFishDummy* starFish)
{
	starFish->PlayAnimation(StarFishAnimationType::GetHit);
}

void StarFishDummyDamageState::OnUpdate(StarFishDummy* starFish)
{
	if (starFish->IsAnimationFinished())
	{
		m_pMachine->ChangeState<StarFishDummyNormalState>();
	}
}

void StarFishDummyDamageState::OnExit(StarFishDummy* starFish)
{
	starFish->EndAttack();
}
