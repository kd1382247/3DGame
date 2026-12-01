#pragma once

class StarFishDummy;

#include"../../../../StateMachine/StateBase.h"

class StarFishDummyDamageState :public StateBase<StarFishDummy>
{
public:

	void OnStart(StarFishDummy* starFish)override;
	void OnUpdate(StarFishDummy* starFish)override;
	void OnExit(StarFishDummy* starFish)override;

};
