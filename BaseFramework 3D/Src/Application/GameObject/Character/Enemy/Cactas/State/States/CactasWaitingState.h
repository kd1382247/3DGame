#pragma once

#include"../../../../StateMachine/StateBase.h"

#include"../../Cactas.h"

class CactasWaitingState :public StateBase<Cactas>
{
public:

	void OnStart(Cactas* cactas)override;
	void OnUpdate(Cactas* cactas)override;
	void OnExit(Cactas* cactas)override;

	
};