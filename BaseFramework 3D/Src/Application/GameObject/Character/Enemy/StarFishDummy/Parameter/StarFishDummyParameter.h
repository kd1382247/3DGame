#pragma once


class StarFishDummyParameter
{
public:

	// 値の単位は Inspector に表示される。m=メートル s=秒 F=フレーム(60F=1秒) °=度 m/F=1フレームの移動量
	struct Parameter
	{
		//---- Status ----
		int   m_maxHP = 100;   // [HP] 最大HP
		float m_healWaitTime = 3.0f;   // [秒] 最後に攻撃を受けてから、HPが全回復するまでの時間(HPが減っている間だけ。被弾するとやり直し)
		float m_reviveTime = 3.0f;   // [秒] HPが0になってから、HPが全回復して復活するまでの時間

		//---- Reach ----
		float m_turnSpeed = 12.0f;   // [°/F] 回転速度(プレイヤーの方を向く速さ)
		float m_reachDistance = 5.0f;   // [m] 到達判定の距離(この距離まで近づいたら攻撃を開始する)
		float m_reachDistanceMargin = 0.5f;   // [m] 到達後に「離れた」とみなす余白(到達判定の距離にこの分を足した距離より離れたら、到達を解除する)
		float m_faceDistance = 8.0f;   // [m] プレイヤーがこの距離より近づいたら、その方を向く(離れたら元の向きに戻る)

		float m_gravityAcceleration = 55.0f;   // [m/s^2] 重力加速度

		//---- Damage ----
		float m_returnStartDistance = 1.0f;   // [m] 元の位置からこの距離より離れたら、戻るまでの時間を数え始める
		float m_returnWaitTime = 2.0f;   // [秒] 離れてから、元の位置へ戻り始めるまでの待ち時間(被弾するとやり直し)
		float m_returnDuration = 1.0f;   // [秒] 元の位置へlerpで戻るのにかける時間


		//---- Attack ----
		float m_attackPower = 10.0f;   // Energy弾のダメージ
		float m_attackCooldown = 1.0f;   // [秒] 攻撃後、次の攻撃までの待ち時間

		//---- Bullet ----
		float m_bulletFireFrame = 16.0f;   // [F] Energy弾を発射するフレーム(攻撃アニメーション開始から)
		float m_bulletSpeed = 0.08f;   // [m/F] Energy弾の速さ
		float m_bulletRadius = 0.05f;   // [m] Energy弾の半径
		float m_bulletKnockBack = 0.08f;   // Energy弾が当たった時のノックバックの強さ
		float m_bulletLifeTime = 4.0f;   // [秒] Energy弾が消えるまでの時間
		float m_bulletSpawnHeight = 0.8f;   // [m] 発射位置の高さ(口元)
		float m_bulletSpawnForward = 0.3f;   // [m] 発射位置を、正面へどれだけ前に出すか
		float m_bulletAimHeight = 0.8f;   // [m] 狙う位置の高さ(プレイヤーの足元からの高さ)

		//---- Collision ----
		float m_bumpSphereRadius = 0.5f;   // [m] 押し戻し判定の球の半径
		float m_bumpSphereOffsetY = 0.5f;   // [m] 足元から、押し戻し判定の球の中心までの高さ(地面に立たせるなら半径と同じ値)
	};

	const Parameter& GetParam()const { return m_param; }

	void Init();

	void DrawInspecter();


private:

	void SaveToJson();
	void LoadFromJson();

	Parameter m_param = {};
};
