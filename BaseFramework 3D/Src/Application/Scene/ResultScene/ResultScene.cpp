#include "ResultScene.h"

#include"../SceneManager.h"
#include"../../BGMManager/BGMManager.h"
#include"../../GameObject/GameResultUI/ResultUI.h"
#include"../../GameObject/Gimmick/Checkpoint/CheckPointManager.h"
#include"../../System/StageDataManager/StageProgress.h"
#include"../../System/Mouse/CursorVisibility.h"

void ResultScene::Event()
{
	if (!m_spResultUI || m_isNextSceneRequested)
	{
		return;
	}

	// 選ばれるまで待つ
	const ResultUI::Choice choice = m_spResultUI->GetChoice();

	if (choice == ResultUI::Choice::None)
	{
		return;
	}

	m_isNextSceneRequested = true;

	if (choice == ResultUI::Choice::Retry)
	{
		// リトライでゲームに戻るので、カーソルを消す
		SetCursorVisible(false);

		// 同じシーンでも、新しく作り直される (前の状態は ResetSystems() で消える)
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Game);
	}
	else
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Title);
	}
}

void ResultScene::Init()
{
	// リザルトではマウスカーソルを表示する
	// (ゲーム中は消えているので、ここで必ず見える状態にする)
	SetCursorVisible(true);

	// クリアしたので、チェックポイントの記録を消す (リザルトのリトライは、最初から始める)
	CheckPointManager::Instance().Reset();

	// 次に始めるゲームは、最初のステージから
	StageProgress::Instance().Reset();

	// リザルトのBGMを流す(シーンが切り替わるときにBGMManager::Reset()で解除される)
	BGMManager::Instance().SetOverride(BGMManager::BGMType::Result);

	// リザルトの画面 (クリアタイムは、ゲームシーンが GameResult に記録したものを読む)
	m_spResultUI = std::make_shared<ResultUI>();
	m_spResultUI->Init();

	AddObject(m_spResultUI);
}
