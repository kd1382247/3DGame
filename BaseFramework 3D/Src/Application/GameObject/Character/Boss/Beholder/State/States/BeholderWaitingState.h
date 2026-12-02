#pragma once

#include"../../../../StateMachine/StateBase.h"

#include"../../Beholder.h"

class BeholderWaitingState :public StateBase<Beholder>
{
public:

	void OnStart(Beholder* beholder)override;
	void OnUpdate(Beholder* beholder)override;
	void OnExit(Beholder* beholder)override;

};