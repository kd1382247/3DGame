#include "StarFishDummyDownState.h"

#include"../../StarFishDummy.h"

#include"StarFishDummyReturnState.h"

void StarFishDummyDownState::OnStart(StarFishDummy* starFish)
{
	starFish->StartDown();
	starFish->PlayAnimation(StarFishAnimationType::Idle);
}

void StarFishDummyDownState::OnUpdate(StarFishDummy* starFish)
{
	// 復活する時間になったら、通常状態へ戻る
	if (starFish->UpdateDown())
	{
		m_pMachine->ChangeState<StarFishDummyReturnState>();
	}
}

void StarFishDummyDownState::OnExit(StarFishDummy* starFish)
{

}
