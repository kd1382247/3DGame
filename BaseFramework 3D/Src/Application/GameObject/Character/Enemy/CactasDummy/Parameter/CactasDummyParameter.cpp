#include "CactasDummyParameter.h"

#include"../../../../../Editor/EditorManager.h"
#include"../../../../../Editor/InspectorWidgets.h"
#include"../../../ParameterJson.h"

#include"json.hpp"
#include<fstream>


namespace
{
	// Parameter → json
	nlohmann::json ToJson(const CactasDummyParameter::Parameter& param)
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
		json["KnockBackPower"] = InspectorUI::CeilToDigits(param.m_knockBackPower, 3);
		json["HitStartFrame"] = InspectorUI::CeilToDigits(param.m_hitStartFrame, 1);
		json["HitEndFrame"] = InspectorUI::CeilToDigits(param.m_hitEndFrame, 1);
		json["HitRadius"] = InspectorUI::CeilToDigits(param.m_hitRadius, 2);
		json["HitForwardOffset"] = InspectorUI::CeilToDigits(param.m_hitForwardOffset, 2);

		return json;
	}

	// json → Parameter(キーが無い項目は、デフォルト値のまま)
	void FromJson(const nlohmann::json& json, CactasDummyParameter::Parameter& param)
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
		ParameterJson::Read(json, "KnockBackPower", param.m_knockBackPower);
		ParameterJson::Read(json, "HitStartFrame", param.m_hitStartFrame);
		ParameterJson::Read(json, "HitEndFrame", param.m_hitEndFrame);
		ParameterJson::Read(json, "HitRadius", param.m_hitRadius);
		ParameterJson::Read(json, "HitForwardOffset", param.m_hitForwardOffset);
	}
}

void CactasDummyParameter::Init()
{
	LoadFromJson();
}

namespace
{
	// 1つ分のパラメータをグループごとに描画する
	void DrawParameter_(CactasDummyParameter::Parameter& param)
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
			InspectorUI::Power("KnockBackPower", param.m_knockBackPower);

			InspectorUI::EndGroup();
		}

		if (InspectorUI::BeginGroup("Attack Hit"))
		{
			InspectorUI::Frame("HitStartFrame", param.m_hitStartFrame);
			InspectorUI::Frame("HitEndFrame", param.m_hitEndFrame);
			InspectorUI::Meter("HitRadius", param.m_hitRadius);
			InspectorUI::Meter("HitForwardOffset", param.m_hitForwardOffset);

			InspectorUI::EndGroup();
		}
	}
}

void CactasDummyParameter::DrawInspecter()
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

void CactasDummyParameter::SaveToJson()
{
	nlohmann::json paramJson = ToJson(m_param);

	std::ofstream file("Asset/Data/Enemy/CactasDummy/Parameter/CactasDummyParameter.json");

	if (file.is_open())
	{
		file << paramJson.dump(4);
	}
	else
	{
		OutputDebugStringA("CactasDummy parameter save filed\n");
		KdDebugGUI::Instance().AddErrorLog("CactasDummy parameter save filed\n");

		return;
	}
}

void CactasDummyParameter::LoadFromJson()
{

	std::fstream file("Asset/Data/Enemy/CactasDummy/Parameter/CactasDummyParameter.json");

	// もしファイルを開けないとき(デフォルト値のまま動く)
	if (!file.is_open())
	{
		OutputDebugStringA("CactasDummyのParameter.jsonを開けませんでした\n");
		KdDebugGUI::Instance().AddErrorLog("CactasDummyのParameter.jsonを開けませんでした\n");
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
