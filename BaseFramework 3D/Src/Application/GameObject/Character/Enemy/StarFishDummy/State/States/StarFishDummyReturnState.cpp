#include "StarFishDummyReturnState.h"

#include"../../StarFishDummy.h"

#include"StarFishDummyNormalState.h"

void StarFishDummyReturnState::OnStart(StarFishDummy* starFish)
{
	starFish->StartReturn();
	starFish->PlayAnimation(StarFishAnimationType::Walk);
}

void StarFishDummyReturnState::OnUpdate(StarFishDummy* starFish)
{
	// 元の位置へ戻り終わったら、通常状態へ戻る
	if (starFish->UpdateReturn())
	{
		m_pMachine->ChangeState<StarFishDummyNormalState>();
	}
}

void StarFishDummyReturnState::OnExit(StarFishDummy* starFish)
{

}
