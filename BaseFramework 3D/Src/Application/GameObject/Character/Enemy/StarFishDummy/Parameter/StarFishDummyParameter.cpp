#include "StarFishDummyParameter.h"

#include"../../../../../Editor/EditorManager.h"
#include"../../../../../Editor/InspectorWidgets.h"
#include"../../../ParameterJson.h"

#include"json.hpp"
#include<fstream>


namespace
{
	// Parameter → json
	nlohmann::json ToJson(const StarFishDummyParameter::Parameter& param)
	{
		nlohmann::json json;

		json["MaxHP"] = param.m_maxHP;
		json["HealWaitTime"] = InspectorUI::CeilToDigits(param.m_healWaitTime, 2);
		json["ReviveTime"] = InspectorUI::CeilToDigits(param.m_reviveTime, 2);
		json["BumpSphereRadius"] = InspectorUI::CeilToDigits(param.m_bumpSphereRadius, 2);
		json["BumpSphereOffsetY"] = InspectorUI::CeilToDigits(param.m_bumpSphereOffsetY, 2);
		json["TurnSpeed"] = InspectorUI::CeilToDigits(param.m_turnSpeed, 1);
		json["ReachDistance"] = InspectorUI::CeilToDigits(param.m_reachDistance, 2);
		json["ReachDistanceMargin"] = InspectorUI::CeilToDigits(param.m_reachDistanceMargin, 2);
		json["FaceDistance"] = InspectorUI::CeilToDigits(param.m_faceDistance, 2);
		json["GravityAcceleration"] = InspectorUI::CeilToDigits(param.m_gravityAcceleration, 1);
		json["ReturnStartDistance"] = InspectorUI::CeilToDigits(param.m_returnStartDistance, 2);
		json["ReturnWaitTime"] = InspectorUI::CeilToDigits(param.m_returnWaitTime, 2);
		json["ReturnDuration"] = InspectorUI::CeilToDigits(param.m_returnDuration, 2);
		json["AttackPower"] = InspectorUI::CeilToDigits(param.m_attackPower, 1);
		json["AttackCooldown"] = InspectorUI::CeilToDigits(param.m_attackCooldown, 2);
		json["BulletFireFrame"] = InspectorUI::CeilToDigits(param.m_bulletFireFrame, 1);
		json["BulletSpeed"] = InspectorUI::CeilToDigits(param.m_bulletSpeed, 3);
		json["BulletRadius"] = InspectorUI::CeilToDigits(param.m_bulletRadius, 2);
		json["BulletKnockBack"] = InspectorUI::CeilToDigits(param.m_bulletKnockBack, 3);
		json["BulletLifeTime"] = InspectorUI::CeilToDigits(param.m_bulletLifeTime, 2);
		json["BulletSpawnHeight"] = InspectorUI::CeilToDigits(param.m_bulletSpawnHeight, 2);
		json["BulletSpawnForward"] = InspectorUI::CeilToDigits(param.m_bulletSpawnForward, 2);
		json["BulletAimHeight"] = InspectorUI::CeilToDigits(param.m_bulletAimHeight, 2);

		return json;
	}

	// json → Parameter(キーが無い項目は、デフォルト値のまま)
	void FromJson(const nlohmann::json& json, StarFishDummyParameter::Parameter& param)
	{
		ParameterJson::Read(json, "MaxHP", param.m_maxHP);
		ParameterJson::Read(json, "HealWaitTime", param.m_healWaitTime);
		ParameterJson::Read(json, "ReviveTime", param.m_reviveTime);
		ParameterJson::Read(json, "BumpSphereRadius", param.m_bumpSphereRadius);
		ParameterJson::Read(json, "BumpSphereOffsetY", param.m_bumpSphereOffsetY);
		ParameterJson::Read(json, "TurnSpeed", param.m_turnSpeed);
		ParameterJson::Read(json, "ReachDistance", param.m_reachDistance);
		ParameterJson::Read(json, "ReachDistanceMargin", param.m_reachDistanceMargin);
		ParameterJson::Read(json, "FaceDistance", param.m_faceDistance);
		ParameterJson::Read(json, "GravityAcceleration", param.m_gravityAcceleration);
		ParameterJson::Read(json, "ReturnStartDistance", param.m_returnStartDistance);
		ParameterJson::Read(json, "ReturnWaitTime", param.m_returnWaitTime);
		ParameterJson::Read(json, "ReturnDuration", param.m_returnDuration);
		ParameterJson::Read(json, "AttackPower", param.m_attackPower);
		ParameterJson::Read(json, "AttackCooldown", param.m_attackCooldown);
		ParameterJson::Read(json, "BulletFireFrame", param.m_bulletFireFrame);
		ParameterJson::Read(json, "BulletSpeed", param.m_bulletSpeed);
		ParameterJson::Read(json, "BulletRadius", param.m_bulletRadius);
		ParameterJson::Read(json, "BulletKnockBack", param.m_bulletKnockBack);
		ParameterJson::Read(json, "BulletLifeTime", param.m_bulletLifeTime);
		ParameterJson::Read(json, "BulletSpawnHeight", param.m_bulletSpawnHeight);
		ParameterJson::Read(json, "BulletSpawnForward", param.m_bulletSpawnForward);
		ParameterJson::Read(json, "BulletAimHeight", param.m_bulletAimHeight);
	}
}

void StarFishDummyParameter::Init()
{
	LoadFromJson();
}

namespace
{
	// 1つ分のパラメータをグループごとに描画する
	void DrawParameter_(StarFishDummyParameter::Parameter& param)
	{
		if (InspectorUI::BeginGroup("Status"))
		{
			InspectorUI::HP("MaxHP", param.m_maxHP);
			InspectorUI::Seconds("HealWaitTime", param.m_healWaitTime);
			InspectorUI::Seconds("ReviveTime", param.m_reviveTime);

			InspectorUI::EndGroup();
		}

		if (InspectorUI::BeginGroup("Collision"))
		{
			InspectorUI::Meter("BumpSphereRadius", param.m_bumpSphereRadius);
			InspectorUI::Meter("BumpSphereOffsetY", param.m_bumpSphereOffsetY);

			InspectorUI::EndGroup();
		}

		if (InspectorUI::BeginGroup("Reach"))
		{
			InspectorUI::DegreePerFrame("TurnSpeed", param.m_turnSpeed);
			InspectorUI::Meter("ReachDistance", param.m_reachDistance);
			InspectorUI::Meter("ReachDistanceMargin", param.m_reachDistanceMargin);
			InspectorUI::Meter("FaceDistance", param.m_faceDistance);
			InspectorUI::Acceleration("GravityAccel", param.m_gravityAcceleration);

			InspectorUI::EndGroup();
		}

		if (InspectorUI::BeginGroup("Damage"))
		{
			InspectorUI::Meter("ReturnStartDistance", param.m_returnStartDistance);
			InspectorUI::Seconds("ReturnWaitTime", param.m_returnWaitTime);
			InspectorUI::Seconds("ReturnDuration", param.m_returnDuration);

			InspectorUI::EndGroup();
		}

		if (InspectorUI::BeginGroup("Attack"))
		{
			InspectorUI::Damage("AttackPower", param.m_attackPower);
			InspectorUI::Seconds("AttackCooldown", param.m_attackCooldown);

			InspectorUI::EndGroup();
		}

		if (InspectorUI::BeginGroup("Bullet"))
		{
			InspectorUI::Frame("FireFrame", param.m_bulletFireFrame);
			InspectorUI::MeterPerFrame("Speed", param.m_bulletSpeed);
			InspectorUI::Meter("Radius", param.m_bulletRadius);
			InspectorUI::Power("KnockBack", param.m_bulletKnockBack);
			InspectorUI::Seconds("LifeTime", param.m_bulletLifeTime);
			InspectorUI::Meter("SpawnHeight", param.m_bulletSpawnHeight);
			InspectorUI::Meter("SpawnForward", param.m_bulletSpawnForward);
			InspectorUI::Meter("AimHeight", param.m_bulletAimHeight);

			InspectorUI::EndGroup();
		}
	}
}

void StarFishDummyParameter::DrawInspecter()
{
	if (ImGui::CollapsingHeader("Parameter", ImGuiTreeNodeFlags_DefaultOpen))
	{
		// 単位の説明(m / s / F / ° など)
		InspectorUI::UnitLegend();

		// セーブ
		if (ImGui::Button("SaveParameter"))
		{
			SaveToJson();
		}

		DrawParameter_(m_param);
	}
}

void StarFishDummyParameter::SaveToJson()
{
	nlohmann::json paramJson = ToJson(m_param);

	std::ofstream file("Asset/Data/Enemy/StarFishDummy/Parameter/StarFishDummyParameter.json");

	if (file.is_open())
	{
		file << paramJson.dump(4);
	}
	else
	{
		OutputDebugStringA("StarFishDummy parameter save filed\n");
		KdDebugGUI::Instance().AddErrorLog("StarFishDummy parameter save filed\n");

		return;
	}
}

void StarFishDummyParameter::LoadFromJson()
{

	std::fstream file("Asset/Data/Enemy/StarFishDummy/Parameter/StarFishDummyParameter.json");

	// もしファイルを開けないとき(デフォルト値のまま動く)
	if (!file.is_open())
	{
		OutputDebugStringA("StarFishDummyのParameter.jsonを開けませんでした\n");
		KdDebugGUI::Instance().AddErrorLog("StarFishDummyのParameter.jsonを開けませんでした\n");
		return;
	}

	nlohmann::json paramJson;

	try
	{
		file >> paramJson;

		FromJson(paramJson, m_param);
	}
	catch (const nlohmann::json::exception& e)
	{
		OutputDebugStringA("JSONの読み込みに失敗しました\n");
		OutputDebugStringA(e.what());
		OutputDebugStringA("\n");
		KdDebugGUI::Instance().AddErrorLog("JSONの読み込みに失敗しました\n");
		KdDebugGUI::Instance().AddErrorLog("%s\n", e.what());
		return;
	}
}
