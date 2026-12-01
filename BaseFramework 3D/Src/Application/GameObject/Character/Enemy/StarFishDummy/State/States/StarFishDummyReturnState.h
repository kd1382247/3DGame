#pragma once

class StarFishDummy;

#include"../../../../StateMachine/StateBase.h"

// ノックバックで離れた元の位置へ、lerpで戻る状態
class StarFishDummyReturnState :public StateBase<StarFishDummy>
{
public:

	void OnStart(StarFishDummy* starFish)override;
	void OnUpdate(StarFishDummy* starFish)override;
	void OnExit(StarFishDummy* starFish)override;

};
