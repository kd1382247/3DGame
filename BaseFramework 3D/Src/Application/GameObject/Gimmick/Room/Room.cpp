#include "Room.h"

#include"../../../Editor/EditorManager.h"
#include"RoomManager.h"

#include"../../../System/GameObjectFinder/GameObjectFinder.h"
#include"../../../System/TimeManager/TimeManager.h"
#include"../../../Scene/SceneManager.h"
#include"../../../Scene/GameScene/GameScene.h"
#include"../../Gimmick/EnemySpawner/EnemySpawner.h"

#include"../../Stage/StageObject.h"

#include"../../../GameObject/Character/Player/Player.h"
#include"../../Character/Boss/BossBase.h"
#include"../../Character/Enemy/EnemyBase.h"
#include"../../Camera/CameraBase.h"
#include"../../Camera/TPSCamera/TPSCamera.h"

void Room::Init()
{
	SetObjectName("Room");

	SetObjectCategory(KdGameObject::ObjectCategory::Gimmick);

	// KdColliderには単位箱を登録する(位置と大きさはm_mWorldが掛ける)
	RegisterUnitBoxCollider("Room", KdCollider::TypeEvent, false);

	m_pDebugWire = std::make_unique<KdDebugWireFrame>();

	SetScale({ 10,6,10 });
	SetPos({ 5.0f,0.0f,0.0f });

}

void Room::Update()
{

	// クリア状態であれば処理を飛ばす
	if (m_roomState == RoomState::Cleared)
	{
		return;
	}

	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	m_bodyRadius = spPlayer->GetBumpSphereRadius();

	bool isInside = IsInside(spPlayer->GetPos());

	if (m_isPlayerInside != isInside)
	{
		if (isInside)
		{
			RoomManager::Instance().EnterRoom(
			std::dynamic_pointer_cast<Room>(shared_from_this()));
		}
		else
		{
			RoomManager::Instance().ExitRoom(
				std::dynamic_pointer_cast<Room>(shared_from_this()));
		}

		m_isPlayerInside = isInside;
	}

	bool isPlayerInCore = IsInsideCore(spPlayer->GetPos(), m_bodyRadius);

	if (m_isPlayerInCore != isPlayerInCore)
	{
		if (isPlayerInCore)
		{
			// 初めて入ったときだけ、戦闘前の演出に進む
			if (m_roomState == RoomState::Unvisited)
			{
				// 次のステージに進む部屋は、演出も戦闘もしない
				// Coreに入ったら、カメラのZ軸の追従を止めて、次に進む箱に入るのを待つ
				if (m_roomType == RoomType::NextState)
				{
					m_isNextStageEntered = true;

					SetCameraFollowLockZ(true);
				}
				// 通常部屋は、イントロをせずすぐ戦闘開始
				else if (m_roomType == RoomType::Normal)
				{
					ChangeState(RoomState::InCombat);
				}
				else if (m_roomType == RoomType::Tutorial)
				{
					ChangeState(RoomState::Tutorial);
				}
				else
				{
					ChangeState(RoomState::Intro);

					// 演出中は、プレイヤーの視点(マウスでのカメラ回転)を動かせないようにする
					SetCameraLock(true);

					m_waitBossIntro = StartBossIntro();
				}
			}
		}

		m_isPlayerInCore = isPlayerInCore;
	}

	if (m_roomType == RoomType::NextState)
	{
		UpdateNextStage();
	}

	UpdateRoomState();

}

void Room::DrawDebug()
{
	// Active Stageのギミックだけ、デバッグ表示がONのとき(または選択中)に箱を出す
	if (!ShouldDrawDebug())
	{
		KdGameObject::DrawDebug();
		return;
	}

	// 外の箱の色は、部屋の状態で変える
	Math::Color color;

	switch (m_roomState)
	{
	case RoomState::Unvisited: color = kBlueColor;             break;	// 青:未訪問
	case RoomState::Intro:     color = kRedColor + kBlueColor; break;	// 紫:戦闘前の演出中
	case RoomState::InCombat:  color = kRedColor;              break;	// 赤:戦闘中
	case RoomState::BossDefeat:color = Math::Color(1.0f, 1.0f, 1.0f, 1.0f); break;	// 白:ボス撃破の演出中
	case RoomState::Outro:     color = Math::Color(0.5f, 1.0f, 0.5f, 1.0f); break;	// 薄緑:扉が開く演出中
	case RoomState::Cleared:   color = kGreenColor;            break;	// 緑:クリア済み
	}

	// 選択中は黄色
	if (IsSelected())
	{
		color = kRedColor + kGreenColor;
	}

	DirectX::BoundingBox core = GetCoreBox(m_bodyRadius);

	m_pDebugWire->AddDebugBox(m_mWorld, { 0.5f,0.5f,0.5f }, Math::Vector3::Zero, true, color);

	// 内側の箱(入室完了の判定範囲)を水色で表示する
	// 外の箱と大きさが違うので、m_mWorld(Scale入り)は使わず、
	// 「位置だけの行列」と「半分の大きさ(Extents)」をそのまま渡す
	m_pDebugWire->AddDebugBox(
		Math::Matrix::CreateTranslation(core.Center),
		core.Extents,
		Math::Vector3::Zero,
		true,
		kGreenColor + kBlueColor);

	// 次に進む箱を、オレンジで表示する
	if (m_roomType == RoomType::NextState)
	{
		const DirectX::BoundingBox nextBox = GetNextStageBox();

		m_pDebugWire->AddDebugBox(
			Math::Matrix::CreateTranslation(nextBox.Center),
			nextBox.Extents,
			Math::Vector3::Zero,
			true,
			Math::Color(1.0f, 0.5f, 0.0f, 1.0f));
	}

	KdGameObject::DrawDebug();
}

void Room::DrawInspectorHeader()
{
	DrawNameInspector();

	ImGui::Separator();
}

void Room::DrawInspector()
{

	// 内側の箱(バトル開始の判定範囲)の位置と大きさ
	if (ImGui::DragFloat3("CoreOffset", &m_coreOffset.x, 0.05f))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragFloat3("CoreSize", &m_coreSize.x, 0.05f, 0.1f, 1000.0f))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragFloat("IntroDuration", &m_introDuration, 0.05f, 0.0f, 30.0f))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragFloat("OutroDuration", &m_outroDuration, 0.05f, 0.0f, 30.0f))
	{
		EditorManager::Instance().MarkDirty();
	}

	// ボスを倒した演出は、ボス部屋だけで使う
	if (m_roomType == RoomType::Boss)
	{
		if (ImGui::Checkbox("PlayBossDefeatDirection", &m_playBossDefeatDirection))
		{
			EditorManager::Instance().MarkDirty();
		}

		if (ImGui::DragFloat("BossDefeatDuration", &m_bossDefeatDuration, 0.05f, 0.0f, 30.0f))
		{
			EditorManager::Instance().MarkDirty();
		}
	}

	std::string roomTypeName = m_roomTypeName[static_cast<int>(m_roomType)];

	if (ImGui::BeginCombo("RoomType", roomTypeName.c_str()))
	{
		for (int i = 0; i < std::size(m_roomTypeName); i++)
		{

			if (ImGui::Selectable(m_roomTypeName[i].c_str(),
				i == static_cast<int>(m_roomType)))
			{

				if (i != static_cast<int>(m_roomType))
				{
					SetRoomType(static_cast<RoomType>(i));

					EditorManager::Instance().MarkDirty();
						
				}
			}
		}
		ImGui::EndCombo();
	}

	// 次に進むステージ名を入れる
	if (m_roomType == RoomType::NextState)
	{
		// 入力欄には、毎フレーム今の名前を入れる (読み込んだ名前が表示される)
		char inputName[128] = {};
		strncpy_s(inputName, m_nextStageName.c_str(), _TRUNCATE);

		// 書き換えた時だけ反映する
		if (ImGui::InputText("NextStageName", inputName, sizeof(inputName)))
		{
			m_nextStageName = inputName;

			EditorManager::Instance().MarkDirty();
		}

		// 次に進む箱の位置と大きさ
		if (ImGui::DragFloat3("NextStageBoxOffset", &m_nextStageBoxOffset.x, 0.05f))
		{
			EditorManager::Instance().MarkDirty();
		}

		if (ImGui::DragFloat3("NextStageBoxSize", &m_nextStageBoxSize.x, 0.05f, 0.1f, 1000.0f))
		{
			EditorManager::Instance().MarkDirty();
		}
	}
}

void Room::SetUpReference()
{
	m_wpPlayer = GameObjectFinder::Instance().FindObject<Player>();
	m_wpCamera = GameObjectFinder::Instance().FindObject<CameraBase>();
}

nlohmann::json Room::SaveData() const
{
	nlohmann::json roomJson = StageGimmick::SaveData();
	
	roomJson["CoreOffset"] =
	{
		{"x",m_coreOffset.x},
		{"y",m_coreOffset.y},
		{"z",m_coreOffset.z}
	};

	roomJson["CoreSize"] =
	{
		{"x",m_coreSize.x},
		{"y",m_coreSize.y},
		{"z",m_coreSize.z}
	};

	roomJson["IntroDuration"] = m_introDuration;
	roomJson["BossDefeatDuration"] = m_bossDefeatDuration;
	roomJson["OutroDuration"] = m_outroDuration;
	roomJson["RoomType"] = GetRoomTypeName();

	// ボスの撃破演出をするかは、ボス部屋だけ保存する
	if (m_roomType == RoomType::Boss)
	{
		roomJson["PlayBossDefeatDirection"] = m_playBossDefeatDirection;
	}

	// 次に進むステージ名を保存
	if (m_roomType == RoomType::NextState)
	{
		roomJson["NextStageName"] = m_nextStageName;

		roomJson["NextStageBoxOffset"] =
		{
			{"x",m_nextStageBoxOffset.x},
			{"y",m_nextStageBoxOffset.y},
			{"z",m_nextStageBoxOffset.z}
		};

		roomJson["NextStageBoxSize"] =
		{
			{"x",m_nextStageBoxSize.x},
			{"y",m_nextStageBoxSize.y},
			{"z",m_nextStageBoxSize.z}
		};
	}

	return roomJson;

}

void Room::LoadData(const nlohmann::json& json)
{
	StageGimmick::LoadData(json);

	if (json.contains("CoreOffset"))
	{
		m_coreOffset.x = json["CoreOffset"]["x"].get<float>();
		m_coreOffset.y = json["CoreOffset"]["y"].get<float>();
		m_coreOffset.z = json["CoreOffset"]["z"].get<float>();
	}

	if (json.contains("CoreSize"))
	{
		m_coreSize.x = json["CoreSize"]["x"].get<float>();
		m_coreSize.y = json["CoreSize"]["y"].get<float>();
		m_coreSize.z = json["CoreSize"]["z"].get<float>();
	}
	else if (json.contains("EnterDistance"))
	{
		// 古い保存データ:以前と同じ大きさになるように、外側の箱をEnterDistanceだけ縮めた大きさにする
		// (このときScaleは、LoadDataの前に読み込み済み)
		const float enterDistance = json["EnterDistance"].get<float>();

		m_coreSize.x = std::max(0.1f, GetScale().x - enterDistance * 2.0f);
		m_coreSize.y = GetScale().y;
		m_coreSize.z = std::max(0.1f, GetScale().z - enterDistance * 2.0f);
	}

	if (json.contains("IntroDuration"))
	{
		m_introDuration = json["IntroDuration"].get<float>();
	}

	if (json.contains("BossDefeatDuration"))
	{
		m_bossDefeatDuration = json["BossDefeatDuration"].get<float>();
	}

	if (json.contains("OutroDuration"))
	{
		m_outroDuration = json["OutroDuration"].get<float>();
	}

	if (json.contains("RoomType"))
	{
		SetRoomType(json["RoomType"].get<std::string>());
	}

	// キーが無い(古いデータ・ボス部屋以外)ときは、初期値(撃破演出をする)のまま
	if (json.contains("PlayBossDefeatDirection"))
	{
		m_playBossDefeatDirection = json["PlayBossDefeatDirection"].get<bool>();
	}

	if (json.contains("NextStageName"))
	{
		m_nextStageName = json["NextStageName"].get<std::string>();
	}

	// キーが無い(古いデータ)ときは、初期値のまま
	if (json.contains("NextStageBoxOffset"))
	{
		m_nextStageBoxOffset.x = json["NextStageBoxOffset"]["x"].get<float>();
		m_nextStageBoxOffset.y = json["NextStageBoxOffset"]["y"].get<float>();
		m_nextStageBoxOffset.z = json["NextStageBoxOffset"]["z"].get<float>();
	}

	if (json.contains("NextStageBoxSize"))
	{
		m_nextStageBoxSize.x = json["NextStageBoxSize"]["x"].get<float>();
		m_nextStageBoxSize.y = json["NextStageBoxSize"]["y"].get<float>();
		m_nextStageBoxSize.z = json["NextStageBoxSize"]["z"].get<float>();
	}
}

DirectX::BoundingBox Room::GetBox()const
{
	return GetWorldAABB();
}

bool Room::IsInside(const Math::Vector3& pos) const
{
	// Boxの中にいたらtrue
	return GetBox().Contains(DirectX::XMLoadFloat3(&pos)) == DirectX::CONTAINS;
}

bool Room::IsInsideCore(const Math::Vector3& pos, float bodyRadius) const
{
	// 体の半径の分だけ縮めて、体が全部入ってから「入った」とする
	return GetCoreBox(bodyRadius).Contains(DirectX::XMLoadFloat3(&pos)) == DirectX::CONTAINS;
}

DirectX::BoundingBox Room::GetCoreBox(float margin) const
{
	// 親のステージを受け取る
	auto spParent = GetParent();

	// 親ステージの回転数
	int quarterCount = 0;

	if (spParent)
	{
		quarterCount = spParent->GetYawQuarterCount();
	}

	DirectX::BoundingBox box;


	// 回転行列を作る
	Math::Matrix rotMat =
		Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(quarterCount * 90.0f));

	// 親の回転行列に合わせて、ずれを回す
	Math::Vector3 rotateOffset = Math::Vector3::Transform(m_coreOffset, rotMat);

	// 内側の箱は、部屋の中心からのずれと、決めた大きさで作る
	box.Center = GetPos() + rotateOffset;

	Math::Vector3 coreSize = m_coreSize;

	// 奇数だったら大きさを入れ替える
	if (quarterCount % 2 != 0)
	{
		std::swap(coreSize.x, coreSize.z);
	}

	box.Extents =
	{
		std::max(0.0f, coreSize.x * 0.5f - margin),
		coreSize.y * 0.5f,
		std::max(0.0f, coreSize.z * 0.5f - margin)
	};

	return box;
}

Math::Vector3 Room::GetPosFromRoomOffset(const Math::Vector3& localOffset) const
{
	// 親のステージの回転数 (GetCoreBox と同じ考え方)
	int quarterCount = 0;

	if (auto spParent = GetParent())
	{
		quarterCount = spParent->GetYawQuarterCount();
	}

	const Math::Matrix rotMat =
		Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(quarterCount * 90.0f));

	return GetPos() + Math::Vector3::Transform(localOffset, rotMat);
}

DirectX::BoundingBox Room::GetNextStageBox() const
{
	// 親のステージの回転数 (GetCoreBox と同じ考え方)
	int quarterCount = 0;

	if (auto spParent = GetParent())
	{
		quarterCount = spParent->GetYawQuarterCount();
	}

	const Math::Matrix rotMat =
		Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(quarterCount * 90.0f));

	DirectX::BoundingBox box;

	box.Center = GetPos() + Math::Vector3::Transform(m_nextStageBoxOffset, rotMat);

	Math::Vector3 size = m_nextStageBoxSize;

	// 奇数回転なら、幅と奥行きを入れ替える
	if (quarterCount % 2 != 0)
	{
		std::swap(size.x, size.z);
	}

	box.Extents = { size.x * 0.5f,size.y * 0.5f,size.z * 0.5f };

	return box;
}

void Room::SetRoomType(const std::string& typeName)
{
	// 古い保存データ:Normalは無くなったので、Waveとして読む
	if (typeName == "Normal")
	{
		SetRoomType(RoomType::Normal);

		return;
	}

	for (int i = 0; i < std::size(m_roomTypeName); i++)
	{
		if (typeName == m_roomTypeName[i])
		{
			SetRoomType(static_cast<RoomType>(i));
		}
	}
}

// ログに出す状態名
static const char* GetRoomStateName(const Room::RoomState state)
{
	switch (state)
	{
	case Room::RoomState::Unvisited: return "Unvisited";
	case Room::RoomState::Intro:     return "Intro";
	case Room::RoomState::InCombat:  return "InCombat";
	case Room::RoomState::BossDefeat:return "BossDefeat";
	case Room::RoomState::Outro:     return "Outro";
	case Room::RoomState::Cleared:   return "Cleared";
	}

	return "";
}

void Room::UpdateNextStage()
{
	// Coreに入っていなければ、次に進む箱に入っても進まない
	if (!m_isNextStageEntered)
	{
		return;
	}

	auto spPlayer = m_wpPlayer.lock();

	if (!spPlayer)
	{
		return;
	}

	const Math::Vector3 pos = spPlayer->GetPos();

	// 次に進む箱に入ったら、ステージの切り替えを頼む
	if (GetNextStageBox().Contains(DirectX::XMLoadFloat3(&pos)) == DirectX::CONTAINS)
	{
		RequestNextStage();

		return;
	}

	// 入ってきた方へ戻って、部屋から出たら、元に戻す
	if (!m_isPlayerInside)
	{
		m_isNextStageEntered = false;

		SetCameraFollowLockZ(false);
	}
}

void Room::SetCameraFollowLockZ(bool isLock)
{
	auto spCamera = std::dynamic_pointer_cast<TPSCamera>(m_wpCamera.lock());

	if (!spCamera)
	{
		return;
	}

	spCamera->SetFollowLockZ(isLock);
}

void Room::RequestNextStage()
{
	if (m_nextStageName.empty())
	{
		KdDebugGUI::Instance().AddErrorLog("Room : NextStageName is empty : %s\n", GetObjectName().c_str());

		return;
	}

	const auto gameScene = SceneManager::Instance().GetCurrentScene<GameScene>();

	// エディタのPlayではGameSceneがないので、ログだけ出す
	if (!gameScene)
	{
		KdDebugGUI::Instance().AddLog("Room : next stage : %s\n", m_nextStageName.c_str());

		return;
	}

	gameScene->RequestNextStage(m_nextStageName);
}

bool Room::StartBossIntro()
{

	if (m_roomType != RoomType::Boss)
	{
		return false;
	}

	for (const auto& obj : SceneManager::Instance().GetObjList())
	{
		auto boss = std::dynamic_pointer_cast<BossBase>(obj);
		
		if (!boss)
		{
			continue;
		}

		if (IsInside(boss->GetPos()))
		{
			boss->StartIntro();
			return true;
		}
	}

	return false;
}

void Room::ChangeState(RoomState next)
{
	m_roomState = next;

	// 状態が変わるたびに、経過時間を数え直す
	m_stateTimer = 0.0f;
}

void Room::SetCameraLock(bool isLock)
{
	auto spCamera = m_wpCamera.lock();

	if (!spCamera)
	{
		return;
	}

	spCamera->SetMouseRotateLock(isLock);
}

void Room::FinishIntro()
{
	// 演出中でなければ何もしない
	if (m_roomState != RoomState::Intro)
	{
		return;
	}

	m_waitBossIntro = false;

	// プレイヤーの視点を動かせるように戻す
	SetCameraLock(false);

	ChangeState(RoomState::InCombat);
}

void Room::UpdateIntro()
{
	if (m_waitBossIntro)
	{
		return;
	}

	// 出す文字がない部屋は、決めた時間が経ったら演出が終わったことにする
	m_stateTimer += TimeManager::Instance().GetDeltaTime();

	if (m_stateTimer >= m_introDuration)
	{
		FinishIntro();
	}
}

void Room::UpdateCombat()
{

	if(m_roomType==RoomType::Normal)
	{
		if (!SpawnerFinished())
		{
			return;
		}

		// 部屋の中の生きている敵が0体になったら、クリア後の演出に進む
		if (CountAliveEnemies() == 0)
		{
			ChangeState(RoomState::Outro);
		}
	}
}

void Room::StartBossDefeat()
{
	// 戦闘中のボス部屋だけ受け付ける
	if (m_roomState != RoomState::InCombat || m_roomType != RoomType::Boss)
	{
		return;
	}

	// 残っている敵を倒す
	InRoomEnemyDestroy();

	// 撃破演出をしない設定なら、何もしない(ボスがいなくなると、UpdateCombatがすぐ扉の演出へ進める)
	if (!m_playBossDefeatDirection)
	{
		ChangeState(RoomState::Outro);
		return;
	}

	ChangeState(RoomState::BossDefeat);

	// ボスが演出を終えて FinishBossDefeat() を呼ぶまで、時間では終わらせない
	m_waitBossDefeat = true;
}

void Room::FinishBossDefeat()
{
	// ボスを倒した演出中でなければ何もしない
	if (m_roomState != RoomState::BossDefeat)
	{
		return;
	}

	m_waitBossDefeat = false;

	ChangeState(RoomState::Outro);
}

void Room::UpdateBossDefeat()
{
	// ボスの撃破演出が終わるのを待つ(終わらせるのは、ボス側から呼ぶFinishBossDefeat)
	if (m_waitBossDefeat)
	{
		return;
	}

	// 演出の仕組みができるまでは、決めた時間が経ったら演出が終わったことにする
	m_stateTimer += TimeManager::Instance().GetDeltaTime();

	if (m_stateTimer >= m_bossDefeatDuration)
	{
		FinishBossDefeat();
	}
}

void Room::FinishOutro()
{
	// 扉の演出中でなければ何もしない
	if (m_roomState != RoomState::Outro)
	{
		return;
	}

	ChangeState(RoomState::Cleared);
}

void Room::RestoreCleared()
{
	// 部屋の中に置いてある敵は、倒した後なので消す (ボスは、ボス部屋だけなので対象外)
	for (const auto& obj : SceneManager::Instance().GetObjList())
	{
		const auto enemy = std::dynamic_pointer_cast<EnemyBase>(obj);

		if (!enemy)
		{
			continue;
		}

		// 部屋の外にいる敵は消さない
		if (!IsInside(enemy->GetPos()))
		{
			continue;
		}

		enemy->Destroy();
	}

	// 演出は飛ばして、クリア済みにする (柵は、クリア済みなら開いた状態になる)
	ChangeState(RoomState::Cleared);
}

void Room::DebugForceClear()
{
	// ボス部屋は、クリアがゲームクリア(リザルト)になるので、対象外
	// 次のステージに進む部屋は、戦闘がないので、対象外
	if (m_roomType == RoomType::Boss || m_roomType == RoomType::NextState)
	{
		return;
	}

	// すでにクリア後の流れに入っている部屋は、何もしない
	if (m_roomState == RoomState::Outro || m_roomState == RoomState::Cleared)
	{
		return;
	}

	// 戦闘前の演出中なら、先に演出を終わらせる (ミッションの文字を消して、カメラの回転を戻す)
	if (m_roomState == RoomState::Intro)
	{
		FinishIntro();
	}

	// クリア後の流れへ進める (扉が開く演出 → クリア済み)
	// 戦闘中ではなくなるので、スポナーは次の敵を出さなくなる
	ChangeState(RoomState::Outro);

	KdDebugGUI::Instance().AddLog("Room : debug clear : %s\n", GetObjectName().c_str());
}

void Room::UpdateOutro()
{
	// 演出の仕組みができるまでは、決めた時間が経ったら演出が終わったことにする
	m_stateTimer += TimeManager::Instance().GetDeltaTime();

	if (m_stateTimer >= m_outroDuration)
	{
		FinishOutro();
	}
}

bool Room::SpawnerFinished()
{

	// スポナーが生成を終了したかどうかを調べる
	for (const auto& obj : SceneManager::Instance().GetObjList())
	{
		if (!obj) { continue; }

		auto spawner = std::dynamic_pointer_cast<EnemySpawner>(obj);

		if (!spawner) { continue; }

		if (spawner->GetLinkRoomName() != GetObjectName())
		{
			continue;
		}

		// 1つでもウェーブが終了していなかったら
		if (!spawner->IsFinished())
		{
			return false;
		}
	}

	return true;
}

void Room::UpdateRoomState()
{
	// 状態ごとの処理
	switch (m_roomState)
	{
	case RoomState::Intro:
		UpdateIntro();
		break;

	case RoomState::InCombat:
		UpdateCombat();
		break;

	case RoomState::BossDefeat:
		UpdateBossDefeat();
		break;

	case RoomState::Outro:
		UpdateOutro();
		break;
	}

}

int Room::CountAliveEnemies() const
{
	int count = 0;

	for (const auto& obj : SceneManager::Instance().GetObjList())
	{
		auto enemy = std::dynamic_pointer_cast<EnemyBase>(obj);

		if (!enemy)
		{
			continue;
		}

		// 部屋の外にいるものは数えない
		if (!IsInside(enemy->GetPos()))
		{
			continue;
		}

		++count;
	}

	return count;
}

void Room::InRoomEnemyDestroy()
{
	for (const auto& obj : SceneManager::Instance().GetObjList())
	{
		auto enemy = std::dynamic_pointer_cast<EnemyBase>(obj);

		if (!enemy)
		{
			continue;
		}

		// 部屋の外にいるものは数えない
		if (!IsInside(enemy->GetPos()))
		{
			continue;
		}

		enemy->ForceKill();
	}
}
