#pragma once

class CactasDummy;

#include"../../../../StateMachine/StateBase.h"

class CactasDummyAttackState :public StateBase<CactasDummy>
{
public:

	void OnStart(CactasDummy* cactas)override;
	void OnUpdate(CactasDummy* cactas)override;
	void OnExit(CactasDummy* cactas)override;

};
