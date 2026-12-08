#pragma once
// 親クラス
#include "../CharacterBase.h"
// プレイヤー情報
#include"Animation/PlayerAnimationType.h"
#include"Animation/PlayerAnimation.h"
#include"Parameter/PlayerParameter.h"

#include"../StateMachine/StateMachine.h"

#include"PlayerInput.h"
#include"PlayerActionTiming.h"
#include"Attack/PlayerAttack.h"
#include"Attack/PlayerHitChecker.h"
#include"Guard/PlayerGuard.h"
#include"Parry/PlayerParry.h"
#include"SpinAttack/PlayerSpinAttack.h"
#include"SwordTrail/PlayerSwordTrail.h"


class CameraBase;
class EnemyBase;

// Playerの役割
//   ・各部品(入力・攻撃・ガード・必殺技・アニメーション・パラメータ)の持ち主
//   ・部品を更新する順番を決める(Update)
//   ・体そのものの操作(カメラ基準の移動・ジャンプ・重力・攻撃判定の実行・被弾)
//
// 部品の状態を知りたい時は、Playerを経由せず GetInput() / GetAttack() / GetGuard() で部品に直接聞く。
// 部品はPlayerのことを知らない(依存は Player → 部品 の一方向)
class Player : public CharacterBase
{
public:

	Player() {}
	~Player()				override {}

	void Init()				override;
	void Update()			override;
	void PostUpdate()		override;
	void SetUpReference()	override;

	void DrawEffect()       override;
	void DrawBright()       override;

	void DrawDebug()		override;

	void DrawInspector()	override;

	void OnHit(const AttackInfo attackInfo) override;

	// Playerはコピーできない
	bool IsCopyable()const override { return false; }

	//================================
	// CharacterBaseが要求するパラメータ
	//================================

	float GetTurnSpeed() const override { return m_parameter.GetBody().m_turnSpeed; }
	float GetMoveSpeed() const override { return m_parameter.GetMove().m_moveSpeed; }

	//================================
	// 部品へのアクセス(ステートが状態を直接聞くために使う)
	//================================

	const PlayerInput& GetInput()  const { return m_input; }
	PlayerAttack&      GetAttack()       { return m_playerAttack; }
	PlayerGuard&       GetGuard()        { return m_playerGuard; }
	PlayerParry&       GetParry()        { return m_playerParry; }

	// 押しているマウスのボタンを離すまで、攻撃・ガード・パリィの入力を受け付けない
	// (設定画面を閉じるクリックなどが、そのままプレイヤーの攻撃にならないようにする)
	void BlockMouseInput() { m_input.BlockMouseUntilRelease(); }

	//================================
	// アクション(体の操作)
	//================================

	// 通常移動(カメラ基準で移動して、進む向きへ向く)
	void UpdateMove();

	// 攻撃中・ガード中の移動(カメラ基準で移動して、カメラの向きへ向く)
	void UpdateAttackMove();

	// プレイヤーの足音再生
	void UpdateWalkSE(const float footstepInterval);

	// 鳴っている足音を止める
	void StopWalkSE();

	// 通常攻撃の開始 / 終了
	void StartCurrentAttack();
	void EndAttack();

	// アニメーションの経過フレームを進める(攻撃判定・トレイルの区間指定に使う)
	void UpdateAttackFrame();

	enum class AttackType
	{
		None,
		NormalAttack,
		SpinAttack
	};

	// 攻撃判定を実行する(攻撃判定のフレーム区間の中だけ有効)
	void UpdateAttackCollision(const AttackType type);

	// 今している攻撃の種類 (攻撃のステートの間だけ None 以外。ダミーが「何で当てられたか」を調べるために使う)
	AttackType GetCurrentAttackType()const { return m_currentAttackType; }

	// 回転切りを使うたびに増える番号 (1回の回転切りで複数の相手に当たっても、同じ番号になる)
	int GetSpinAttackId()const { return m_spinAttackId; }

	// ジャンプの開始
	void StartJump();

	// 必殺技の開始 / 更新 / 終了
	void StartSpinAttack();
	void UpdateSpinAttack();
	void EndSpinAttack();

	// パリィ成功時
	void OnParrySuccess();

	//================================
	// アニメーション
	//================================
	void PlayAnimation(PlayerAnimationType type);

	// アニメーションが終わったかどうかを返す
	bool IsAnimationFinished()const { return m_animation.IsFinished(); }

	// アニメーションがループかどうか
	bool IsAnimationLoop()const { return m_animation.IsLoop(); }

	//================================
	// その他
	//================================

	void SetGroundYPos(const float pos) { m_groundYPos = pos; }
	float GetGroundYPos() const { return m_groundYPos; }

	//std::weak_ptr<CameraBase>GetCamera()const { return m_wpCamera; }

private:

	// パラメータを適用
	void ApplyParameter();

	// デバッグ用のコマンド(Tキーで回復)
	void UpdateDebugCommand();

	// 入力を受け付ける
	void UpdateInput();

	// ボスの登場演出中は、操作を受け付けない待機ステートにする
	void UpdateIntroLock();

	void UpdateAnimation();

	// 地面に着いているか
	void UpdateIsGrounded();

	// 視野角を広げるかどうか
	void UpdateIsFovWide();

	// 攻撃判定・トレイルのフレーム区間をセットする
	void ApplyActionTiming(const PlayerActionTiming& timing);

	//================================
	// カメラ基準の移動・向き
	//================================

	// カメラの前方向(水平)を取得する。カメラが無い場合はfalseを返す
	bool GetCameraForward(Math::Vector3& outDir) const;

	// 攻撃時のキャラの向き(カメラの前方向へ向ける)
	void FacingDirectionToCamera();

	// カメラ基準の方向へ、指定した速度で水平移動を加える
	// (通常移動・攻撃中の移動で共通して使う)
	void ApplyCameraRelativeMove(const float speed);

	//================================
	// 当たり判定
	//================================

	// 攻撃判定のスフィアを作る
	DirectX::BoundingSphere CreateAttackSphere()             const;

	// 必殺技判定のスフィアを作る
	DirectX::BoundingSphere CreateSpinAttackSphere()        const;

	// パリィ成功時の吹き飛ばし範囲のスフィアを作る
	DirectX::BoundingSphere CreateParrySphere()        const;

private:

	// 入力
	PlayerInput       m_input;

	// 各アクションクラス
	PlayerAttack      m_playerAttack;
	PlayerSpinAttack  m_playerSpinAttack;
	PlayerGuard       m_playerGuard;
	PlayerParry       m_playerParry;

	// 攻撃判定(当たった相手の記録もここで持つ)
	PlayerHitChecker  m_hitChecker;

	// 今している攻撃の種類
	AttackType        m_currentAttackType = AttackType::None;

	// 回転切りの番号 (回転切りを始めるたびに+1。0は、まだ使っていない)
	int               m_spinAttackId = 0;

	// 剣の軌跡
	PlayerSwordTrail  m_playerSwordTrail;

	// プレイヤーがいる地面の高さ
	float           m_groundYPos = 0.0f;

	// アニメーションクラス
	PlayerAnimation           m_animation;

	// パラメータークラス
	PlayerParameter           m_parameter;

	// ステートマシン
	StateMachine<Player>      m_stateMachine;

	const std::string                    m_flyTextPath = "DamageNumber_Red.png";
	
	// 足音を鳴らすまでの経過時間
	float m_footStepTimer = 0.0f;

	std::weak_ptr<KdSoundInstance>m_wpSoundInst;
};
