#pragma once

class StarFish;

#include"../../../../StateMachine/StateBase.h"

// 戦闘が始まる前の待機状態(一定の範囲をランダムに歩く)
class StarFishWaitingState :public StateBase<StarFish>
{
public:

	void OnStart(StarFish* starFish)override;
	void OnUpdate(StarFish* starFish)override;
	void OnExit(StarFish* starFish)override;

};
