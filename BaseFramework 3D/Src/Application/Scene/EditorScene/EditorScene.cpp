#include "EditorScene.h"

#include"../../Editor/EditorManager.h"
#include"../../GameObject/Camera/EditorCamera/EditorCamera.h"


#include"../SceneManager.h"

void EditorScene::PreDraw()
{

	if (GetAsyncKeyState(VK_UP) & 0x8000)
	{
		SceneManager::Instance().SetNextScene(SceneManager::SceneType::Title);
	}

	// EditModeならSceneViewへ描画
	if (EditorManager::Instance().IsEditMode())
	{
		EditorManager::Instance().BeginSceneViewRender();
	}

	BaseScene::PreDraw();

	if (EditorManager::Instance().IsEditMode() && m_spEditorCamera)
	{
		m_spEditorCamera->PreDraw();
		m_spEditorCamera->Update();
	}
}

void EditorScene::DrawDebug()
{

	BaseScene::DrawDebug();
	
	// SceneViewへの描画終了
	if (EditorManager::Instance().IsEditMode())
	{
		EditorManager::Instance().EndSceneViewRender();
	}
}

void EditorScene::Backup()
{
	m_spBackupList = std::move(m_objList);
	m_objList.clear();
}

void EditorScene::Restore()
{
	m_objList = std::move(m_spBackupList);
	m_spBackupList.clear();
}

void EditorScene::Discard()
{
	m_spBackupList.clear();
}

bool EditorScene::UsePostProcess() const
{

	return !EditorManager::Instance().IsEditMode();

}

void EditorScene::SetupObjectReferences()
{

}

void EditorScene::Event()
{

}

void EditorScene::Init()
{

	KdDirect3D::Instance().SetBackBufferColor(kBlueColor);

	m_spEditorCamera = std::make_shared<EditorCamera>();
	m_spEditorCamera->Init();

	EditorManager::Instance().SetEditorCamera(m_spEditorCamera);
}
