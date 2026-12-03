#pragma once

class Beholder;

#include"../../../../StateMachine/StateBase.h"

// 登場演出の状態(カメラが寄る → 咆哮 → 演出が終わったら通常状態へ)
class BeholderIntroState :public StateBase<Beholder>
{
public:

	void OnStart(Beholder* beholder)override;
	void OnUpdate(Beholder* beholder)override;
	void OnExit(Beholder* beholder)override;

private:

	enum class Phase
	{
		WaitStart,
		WaitCamera,
		Roar,
		WaitEnd
	};

	Phase m_introPhase = Phase::WaitStart;

	bool m_isRoar = false;
};
