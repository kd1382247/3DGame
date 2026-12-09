#include "TutorialManager.h"

#include"../../../../Framework/GameObject/KdGameObjectFactory.h"

#include"../../../Editor/EditorManager.h"
#include"../../../Scene/SceneManager.h"
#include"../../../System/GameObjectFinder/GameObjectFinder.h"

#include"TutorialUI.h"

#include"../Room/Room.h"
#include"../../Character/Player/Player.h"
#include"../../Character/Enemy/Dummy/DummyBase.h"

namespace
{
	// 三段攻撃・回転切りで出すダミーと、パリィで出すダミーのクラス名 (KdGameObjectFactoryに登録している名前)
	const std::string kAttackDummyName = "CactasDummy";
	const std::string kParryDummyName  = "StarFishDummy";

	// 回転切りで並べるダミーの数
	constexpr int kSpinDummyCount = 3;

	void SaveVector3(nlohmann::json& json, const char* key, const Math::Vector3& v)
	{
		json[key] =
		{
			{"x",v.x},
			{"y",v.y},
			{"z",v.z}
		};
	}

	void LoadVector3(const nlohmann::json& json, const char* key, Math::Vector3& v)
	{
		if (!json.contains(key))
		{
			return;
		}

		v.x = json[key].value("x", v.x);
		v.y = json[key].value("y", v.y);
		v.z = json[key].value("z", v.z);
	}
}

void TutorialManager::Init()
{
	SetObjectName("TutorialManager");

	SetObjectCategory(KdGameObject::ObjectCategory::Gimmick);

	m_pDebugWire = std::make_unique<KdDebugWireFrame>();
}

void TutorialManager::SetUpReference()
{
	m_wpPlayer = GameObjectFinder::Instance().FindObject<Player>();

	// 表示用のUIを作る (進行はこのクラス、表示はTutorialUI。UIは、このクラスの状態を読むだけ)
	// すでに作ってあれば、作らない
	if (m_wpUI.lock())
	{
		return;
	}

	auto spUI = std::make_shared<TutorialUI>();

	spUI->Init();
	spUI->SetManager(std::static_pointer_cast<TutorialManager>(shared_from_this()));

	SceneManager::Instance().AddObject(spUI);

	m_wpUI = spUI;
}

void TutorialManager::Update()
{
	// 終わった後は、何もしない (最後のダミーが消えるのを待っている間は続ける)
	if (m_step == Step::Finished && !m_isWaitingVanish)
	{
		return;
	}

	// 部屋を選んでいない時は、ログを1回だけ出す
	if (!m_roomLink.HasLink())
	{
		if (!m_warnedNoLink)
		{
			KdDebugGUI::Instance().AddErrorLog("TutorialManager : no room linked (select LinkedRoom)\n");

			m_warnedNoLink = true;
		}

		return;
	}

	// プレイヤーを見失っていたら探し直す
	if (!m_wpPlayer.lock())
	{
		m_wpPlayer = GameObjectFinder::Instance().FindObject<Player>();
	}

	auto spRoom   = m_roomLink.GetRoom();
	auto spPlayer = m_wpPlayer.lock();

	if (!spRoom || !spPlayer)
	{
		return;
	}

	// 倒れている間は、進めない
	if (spPlayer->GetHealth().IsDead())
	{
		return;
	}

	// 前の課題のダミーが消えるのを待っている間は、数えない
	if (m_isWaitingVanish)
	{
		UpdateVanishWait(spRoom, spPlayer);

		return;
	}

	// 今の課題をクリアしたか
	bool isCleared = false;

	switch (m_step)
	{
	case Step::Waiting: UpdateWaiting(spRoom, spPlayer);   break;
	case Step::Combo:   isCleared = UpdateCombo();         break;
	case Step::Spin:    isCleared = UpdateSpin();          break;
	case Step::Parry:   isCleared = UpdateParry(spPlayer); break;
	default: break;
	}

	// クリアしたら、次の段階へ
	if (isCleared)
	{
		AdvanceStep(spRoom, spPlayer);
	}
}

void TutorialManager::UpdateWaiting(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer)
{
	// Tutorialタイプの部屋にだけ紐づけられる
	if (spRoom->GetRoomType() != Room::RoomType::Tutorial)
	{
		if (!m_warnedWrongRoomType)
		{
			KdDebugGUI::Instance().AddErrorLog("TutorialManager : linked room is not Tutorial type : %s\n",
				spRoom->GetObjectName().c_str());

			m_warnedWrongRoomType = true;
		}

		return;
	}

	// クリア済みの部屋(チェックポイントから再開した時など)では、始めない
	if (spRoom->IsCleared())
	{
		m_step = Step::Finished;

		return;
	}

	// 戦闘が始まったら、最初の課題へ
	if (spRoom->IsTutorial())
	{
		StartStep(Step::Combo, spRoom, spPlayer);
	}
}

bool TutorialManager::UpdateCombo()
{
	// 三段目の攻撃が当たった回数 (ダミーは、この課題の最初に出したものだけ)
	int count = 0;

	for (const auto& wpDummy : m_wpDummies)
	{
		if (auto spDummy = wpDummy.lock())
		{
			count += spDummy->GetFinisherHitCount();
		}
	}

	if (count != m_stepCount)
	{
		m_stepCount = count;

		KdDebugGUI::Instance().AddLog("Tutorial : combo %d / %d\n", count, m_requiredCombo);
	}

	return count >= m_requiredCombo;
}

bool TutorialManager::UpdateSpin()
{
	// 当たった回転切りの番号のうち、一番大きいもの
	// (1回の回転切りは、何体に当たっても同じ番号。使うたびに大きくなる)
	int maxId = m_countedSpinId;

	for (const auto& wpDummy : m_wpDummies)
	{
		if (auto spDummy = wpDummy.lock())
		{
			maxId = std::max(maxId, spDummy->GetLastSpinHitId());
		}
	}

	// 新しい回転切りが当たった
	if (maxId > m_countedSpinId)
	{
		m_countedSpinId = maxId;

		++m_stepCount;

		KdDebugGUI::Instance().AddLog("Tutorial : spin %d / %d\n", m_stepCount, m_requiredSpin);
	}

	return m_stepCount >= m_requiredSpin;
}

bool TutorialManager::UpdateParry(const std::shared_ptr<Player>& spPlayer)
{
	// この課題を始めてからの、パリィ成功数
	const int count = spPlayer->GetParry().GetSuccessCount() - m_parryBaseCount;

	if (count != m_stepCount)
	{
		m_stepCount = count;

		KdDebugGUI::Instance().AddLog("Tutorial : parry %d / %d\n", count, m_requiredParry);
	}

	return count >= m_requiredParry;
}

void TutorialManager::StartStep(const Step step, const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer)
{
	m_step = step;
	m_stepCount = 0;

	SpawnStepDummies(step, spRoom, spPlayer);

	KdDebugGUI::Instance().AddLog("Tutorial : start step %d\n", static_cast<int>(step));
}

void TutorialManager::SpawnStepDummies(const Step step, const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer)
{
	switch (step)
	{
	case Step::Combo:

		SpawnDummy(kAttackDummyName, CalcSpawnPos(spRoom, spPlayer, m_comboDummyOffset));

		break;

	case Step::Spin:
	{
		// 3体を、真ん中を中心に、部屋の左右(X方向)へ並べる
		m_countedSpinId = 0;

		for (int i = 0; i < kSpinDummyCount; i++)
		{
			const float x = (i - (kSpinDummyCount - 1) * 0.5f) * m_spinDummySpacing;

			SpawnDummy(kAttackDummyName,
				CalcSpawnPos(spRoom, spPlayer, m_spinDummyOffset + Math::Vector3(x, 0.0f, 0.0f)));
		}

		break;
	}

	case Step::Parry:

		// 今までの成功数は数えない
		m_parryBaseCount = spPlayer->GetParry().GetSuccessCount();

		SpawnDummy(kParryDummyName, CalcSpawnPos(spRoom, spPlayer, m_parryDummyOffset));

		break;

	default:
		break;
	}
}

void TutorialManager::AdvanceStep(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer)
{
	// 次の段階 (UIには、クリアしたことをすぐ伝えたいので、ここで切り替える)
	Step next = Step::Finished;

	switch (m_step)
	{
	case Step::Combo: next = Step::Spin;     break;
	case Step::Spin:  next = Step::Parry;    break;
	case Step::Parry: next = Step::Finished; break;
	default: return;
	}

	m_step = next;
	m_stepCount = 0;

	// 今のダミーを消し始める。消え終わってから、次のダミーを出す (最後なら、部屋をOutroへ進める)
	for (const auto& wpDummy : m_wpDummies)
	{
		if (auto spDummy = wpDummy.lock())
		{
			spDummy->StartVanish();
		}
	}

	m_isWaitingVanish = true;

	KdDebugGUI::Instance().AddLog("Tutorial : step cleared\n");
}

void TutorialManager::UpdateVanishWait(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer)
{
	// 1体でもやられモーションの途中なら待つ (ダミーは、モーションが終わるとDestroy()する。既にいないダミーも、消えたものとして数える)
	for (const auto& wpDummy : m_wpDummies)
	{
		auto spDummy = wpDummy.lock();

		if (spDummy && !spDummy->IsExpired())
		{
			return;
		}
	}

	ClearDummies();

	m_isWaitingVanish = false;

	if (m_step == Step::Finished)
	{
		FinishTutorial(spRoom);

		return;
	}

	// 次の課題のダミーを出す
	SpawnStepDummies(m_step, spRoom, spPlayer);

	KdDebugGUI::Instance().AddLog("Tutorial : start step %d\n", static_cast<int>(m_step));
}

void TutorialManager::FinishTutorial(const std::shared_ptr<Room>& spRoom)
{
	// 部屋をクリア後の演出へ進める (柵が開く)。戦闘中の部屋だけ受け付ける
	if (spRoom->IsTutorial())
	{
		spRoom->StartOutro();
	}

	KdDebugGUI::Instance().AddLog("Tutorial : finished\n");
}

void TutorialManager::SpawnDummy(const std::string& className, const Math::Vector3& pos)
{
	if (!KdGameObjectFactory::Instance().GetCreateFunctions().contains(className))
	{
		KdDebugGUI::Instance().AddErrorLog("TutorialManager : unknown dummy class : %s\n", className.c_str());

		return;
	}

	auto dummy = std::dynamic_pointer_cast<DummyBase>(
		KdGameObjectFactory::Instance().CreateGameObject(className));

	if (!dummy)
	{
		return;
	}

	dummy->Init();

	// 位置は、シーンに追加する前に決める (ダミーは、最初の更新で今の位置を元の位置として覚える)
	dummy->SetPos(pos);
	dummy->SetPrevPos(pos);
	dummy->SetRotation({ 0.0f,180.0f,0.0f });
	// 足元から大きくなって出てくる
	dummy->StartSpawn();

	dummy->SetUpReference();

	// 紐づく部屋を、ダミーにも引き継ぐ
	dummy->SetRoomLink(m_roomLink);

	SceneManager::Instance().AddObject(dummy);

	m_wpDummies.push_back(dummy);
}

void TutorialManager::ClearDummies()
{
	for (const auto& wpDummy : m_wpDummies)
	{
		if (auto spDummy = wpDummy.lock())
		{
			spDummy->Destroy();
		}
	}

	m_wpDummies.clear();
}

Math::Vector3 TutorialManager::CalcSpawnPos(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer,
	const Math::Vector3& offset)const
{
	// 水平方向は、部屋の中心からのずれ (ステージの回転に合わせる)
	Math::Vector3 pos = spRoom->GetPosFromRoomOffset(offset);

	// 高さは、プレイヤーがいる地面に合わせる (部屋の中心の高さではなく、床に立たせる)
	pos.y = spPlayer->GetGroundYPos() + offset.y;

	return pos;
}

void TutorialManager::DrawDebug()
{
	if (!ShouldDrawDebug())
	{
		KdGameObject::DrawDebug();
		return;
	}

	// ダミーを出す位置を、球で表示する (Cactas : 水色 / StarFish : 薄緑)
	if (auto spRoom = m_roomLink.GetRoom())
	{
		const float radius = 0.5f;

		const Math::Color attackColor = Math::Color(0.0f, 1.0f, 1.0f, 1.0f);
		const Math::Color parryColor  = Math::Color(0.5f, 1.0f, 0.5f, 1.0f);

		m_pDebugWire->AddDebugSphere(spRoom->GetPosFromRoomOffset(m_comboDummyOffset), radius, attackColor);

		for (int i = 0; i < kSpinDummyCount; i++)
		{
			const float x = (i - (kSpinDummyCount - 1) * 0.5f) * m_spinDummySpacing;

			m_pDebugWire->AddDebugSphere(
				spRoom->GetPosFromRoomOffset(m_spinDummyOffset + Math::Vector3(x, 0.0f, 0.0f)), radius, attackColor);
		}

		m_pDebugWire->AddDebugSphere(spRoom->GetPosFromRoomOffset(m_parryDummyOffset), radius, parryColor);
	}

	KdGameObject::DrawDebug();
}

void TutorialManager::DrawInspectorHeader()
{
	StageGimmick::DrawInspectorHeader();

	ImGui::Separator();

	// 紐づける部屋 (Tutorialタイプの部屋を選ぶ)
	m_roomLink.DrawCombo();
}

void TutorialManager::DrawInspector()
{
	// 課題ごとの必要な回数
	if (ImGui::DragInt("ComboCount", &m_requiredCombo, 0.1f, 1, 99))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragInt("SpinCount", &m_requiredSpin, 0.1f, 1, 99))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragInt("ParryCount", &m_requiredParry, 0.1f, 1, 99))
	{
		EditorManager::Instance().MarkDirty();
	}

	ImGui::Separator();

	// ダミーを出す位置 (部屋の中心からのずれ)
	if (ImGui::DragFloat3("ComboDummyOffset", &m_comboDummyOffset.x, 0.05f))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragFloat3("SpinDummyOffset", &m_spinDummyOffset.x, 0.05f))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragFloat("SpinDummySpacing", &m_spinDummySpacing, 0.05f, 0.5f, 100.0f))
	{
		EditorManager::Instance().MarkDirty();
	}

	if (ImGui::DragFloat3("ParryDummyOffset", &m_parryDummyOffset.x, 0.05f))
	{
		EditorManager::Instance().MarkDirty();
	}
}

nlohmann::json TutorialManager::SaveData() const
{
	nlohmann::json json = StageGimmick::SaveData();

	m_roomLink.SaveData(json);

	json["ComboCount"] = m_requiredCombo;
	json["SpinCount"]  = m_requiredSpin;
	json["ParryCount"] = m_requiredParry;

	SaveVector3(json, "ComboDummyOffset", m_comboDummyOffset);
	SaveVector3(json, "SpinDummyOffset",  m_spinDummyOffset);
	SaveVector3(json, "ParryDummyOffset", m_parryDummyOffset);

	json["SpinDummySpacing"] = m_spinDummySpacing;

	return json;
}

void TutorialManager::LoadData(const nlohmann::json& json)
{
	StageGimmick::LoadData(json);

	m_roomLink.LoadData(json);

	// キーが無い(古いデータ)ときは、初期値のまま
	m_requiredCombo = json.value("ComboCount", m_requiredCombo);
	m_requiredSpin  = json.value("SpinCount",  m_requiredSpin);
	m_requiredParry = json.value("ParryCount", m_requiredParry);

	LoadVector3(json, "ComboDummyOffset", m_comboDummyOffset);
	LoadVector3(json, "SpinDummyOffset",  m_spinDummyOffset);
	LoadVector3(json, "ParryDummyOffset", m_parryDummyOffset);

	m_spinDummySpacing = json.value("SpinDummySpacing", m_spinDummySpacing);
}
