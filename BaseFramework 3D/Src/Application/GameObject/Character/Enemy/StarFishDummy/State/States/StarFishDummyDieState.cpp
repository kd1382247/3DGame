#include "StarFishDummyDieState.h"

#include"../../StarFishDummy.h"

void StarFishDummyDieState::OnStart(StarFishDummy* dummy)
{
	dummy->PlayAnimation(StarFishAnimationType::Die);
}

void StarFishDummyDieState::OnUpdate(StarFishDummy* dummy)
{
	// アニメーションが終わったかつ地面に着いていたら、煙を出して消える
	if (dummy->IsAnimationFinished() && dummy->IsGrounded())
	{
		dummy->CreateDeathSmoke();
		dummy->Destroy();
	}
}

void StarFishDummyDieState::OnExit(StarFishDummy* dummy)
{

}
