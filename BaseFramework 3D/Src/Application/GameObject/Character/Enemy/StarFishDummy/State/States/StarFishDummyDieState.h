#pragma once

class StarFishDummy;

#include"../../../../StateMachine/StateBase.h"

// 課題をクリアして消える時の状態 (やられモーションが終わったら、煙を出してDestroyする)
class StarFishDummyDieState :public StateBase<StarFishDummy>
{
public:

	void OnStart(StarFishDummy* dummy)override;
	void OnUpdate(StarFishDummy* dummy)override;
	void OnExit(StarFishDummy* dummy)override;

};
