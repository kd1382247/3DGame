#pragma once

class Mushroom;

#include"../../../../StateMachine/StateBase.h"

// 戦闘が始まる前の待機状態(一定の範囲をランダムに歩く)
class MushroomWaitingState :public StateBase<Mushroom>
{
public:

	void OnStart(Mushroom* mushroom)override;
	void OnUpdate(Mushroom* mushroom)override;
	void OnExit(Mushroom* mushroom)override;

};
