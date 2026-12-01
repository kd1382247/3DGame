#include "TurtleShellWaitingState.h"

#include"../../TurtleShell.h"

#include"TurtleShellNormalState.h"
#include"TurtleShellLaunchState.h"

void TurtleShellWaitingState::OnStart(TurtleShell* turtleShell)
{
	// どの部屋ともつながっていなければ
	if (!turtleShell->IsRoomHasLink())
	{
		m_pMachine->ChangeState<TurtleShellNormalState>();
	}

	turtleShell->PlayAnimation(TurtleShellAnimationType::Idle);
}

void TurtleShellWaitingState::OnUpdate(TurtleShell* turtleShell)
{

	if (turtleShell->IsLaunch())
	{
		m_pMachine->ChangeState<TurtleShellLaunchState>();
		return;
	}

	// 戦闘状態になったら次のステートに変える
	if (turtleShell->IsRoomCombat())
	{
		m_pMachine->ChangeState<TurtleShellNormalState>();
		return;
	}

	// 一定の範囲をランダムに歩く
	if (turtleShell->UpdateRandomWalk())
	{
		turtleShell->PlayAnimation(TurtleShellAnimationType::Walk);
	}
	else
	{
		turtleShell->PlayAnimation(TurtleShellAnimationType::Idle);
	}

	turtleShell->UpdateFacingDirection();
}

void TurtleShellWaitingState::OnExit(TurtleShell* turtleShell)
{

}
