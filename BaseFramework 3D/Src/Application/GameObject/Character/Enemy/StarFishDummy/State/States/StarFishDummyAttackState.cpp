#include "StarFishDummyAttackState.h"

#include"StarFishDummyNormalState.h"

#include"../../StarFishDummy.h"

void StarFishDummyAttackState::OnStart(StarFishDummy* starFish)
{
	starFish->StartAttack();
	starFish->PlayAnimation(StarFishAnimationType::Attack);
}

void StarFishDummyAttackState::OnUpdate(StarFishDummy* starFish)
{
	if (!starFish->HasFiredBullet())
	{
		starFish->UpdateBulletFireTiming();
	}

	if (starFish->IsAnimationFinished())
	{
		m_pMachine->ChangeState<StarFishDummyNormalState>();
		return;
	}
}

void StarFishDummyAttackState::OnExit(StarFishDummy* starFish)
{
	starFish->EndAttack();
}
