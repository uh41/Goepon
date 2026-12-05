/*********************************************************************/
// * \file   enemybase.h
// * \brief  エネミーベースクラス
// *
// * \author 市村義春、鈴木裕稀
/*********************************************************************/

#pragma once
#include "charabase.h"
#include "appframe.h"
#include "movepointcontroll.h"
#include "effectbase.h"

// 前方宣言
class EnemySensor;
class PlayerBase;
class EnemySoundManager;

class EnemyBase : public CharaBase
{
	typedef CharaBase base;

public:

	virtual bool Initialize();
	virtual bool Terminate();
	virtual bool Process();
	virtual bool Render();

	void SetEnemySensor(std::shared_ptr<EnemySensor> sensor);	// EnemySensorを設定
	void OnPlayerDetected(const vec::Vec3& playerPos);			// プレイヤー検出時の処理
	void OnPlayerLost();										// プレイヤー見失い時の処理

	// 敵が初期位置に戻り中かどうかの判定（検知停止用）
	bool IsReturning() const { return _isReturning; }

	// 初期位置に戻る処理
	void UpdateReturnInitialPos();	// 初期位置に戻る更新処理
	void ReturnInitialPos();		// 初期位置に戻る処理を開始
	bool IsAtInitialPos() const;	// 初期位置にいるかどうかをチェック

	// プレイヤーの方向を向く処理
	void LookAtPlayer();			// 即座にプレイヤーの方向を向く
	void UpdateRotationToPlayer();	// 徐々にプレイヤーの方向を向く

	// 移動処理
	void MoveToTarget(const vec::Vec3& target);	// 目標位置に向かって移動
	void UpdateChasing();						// 追跡処理

	// 床の存在を確認する関数
	bool CheckFloorExistence(const vec::Vec3& position);

	// テレポート状態のリセット
	void ResetTeleport();

	// ダメージ受けたときの処理
	void StartDamage();

	// 無敵中かどうか
	bool GetIsInvincible() const { return _isInvincible; }

	// ダメージアニメーションの描画
	void RenderDamageTime();

	// プレイヤーを検出しているかどうかのゲッター
	bool IsDetectPlayer() const { return _detectedPlayer; }

	vec::Vec3 GetInitialPos() const { return _initialPos; }	// 初期位置のゲッター
	vec::Vec3 GetInitialDir() const { return _initialDir; }	// 初期向きのゲッター

	// 初期位置と向きをキャプチャする関数（EnemyMoveでオーバーライドして巡回ポイントもキャプチャする）
	virtual	void CaptureInitialTransform();

	std::shared_ptr<EnemySensor> GetEnemySensor() const { return _enemySensor; }

	void SetEffect(EffectBase* effect) { _effect = effect; }
	void SetStunEffect(EffectBase* effect) {_stunEffect = effect;}

	void ResetStunEffect(); // スタンエフェクトのリセット

	// センサーが追跡中かどうか
	bool IsPlayerChasing() const; 

	void UpdateDamageAnimation();	// ダメージアニメーションの更新
	virtual void OnDamageStart() {} // ダメージアニメーション開始時の処理
	virtual void OnDamageEnd() {}   // ダメージアニメーション終了時の処理

	bool IsStun() const { return _isInvincible && _attachStage == 2; } // スタン状態の判定

	void SetEnemyId(uint32_t id) { _enemyId = id; }
	uint32_t GetEnemyId() const { return _enemyId; }

	virtual float GetHearingRadius() const { return 0.0f; }		// 音検知の半径
	bool IsMovingToSound() const { return _isMovingToSound; }	// 音源に向かって移動中かどうか
	bool IsWaitingAtSound() const { return _waitingAtSound; }	// 音源到達後の待機中かどうか

	void SetDirSequence(const at::vet<int>& sequence, float waitTime = 2.0f);	// 向き変更のシーケンスを設定
	void SetDirSequenceFromJson(const nlohmann::json& j);						// JSONから向き変更のシーケンスを設定
	void UpdateDirectionSequence();												// 向き変更のシーケンスの更新
	void StartMoveToSoundFromManager(const vec::Vec3& soundPos, int soundLevel);// 敵サウンドマネージャーから音源に向かって移動する処理を開始

	static vec::Vec3 DirIdToVec3(int id);	// 方向IDをベクトルに変換するヘルパー関数

	const std::string& GetCustomId() const { return _customId; }
	void SetCustomId(const std::string& id) { _customId = id; }

	bool IsSearchingAtLastPlayerPos() const { return _isSearching; }
protected:
	uint32_t _enemyId; // 敵のID

	// センサー関連
	std::shared_ptr<EnemySensor> _enemySensor;	// 敵のセンサー

	bool _detectedPlayer;	// プレイヤーを検出したか
	vec::Vec3 _playerPos;	// 検出したプレイヤーの位置
	float _rotationSpeed;	// 回転速度

	// 移動関連
	float _moveSpeed;		// 移動速度
	vec::Vec3 _targetPos;	// 目標位置（追跡時の移動先）
	bool _isMoving;			// 移動中かどうか

	// 初期位置に戻る機能
	vec::Vec3 _initialPos;		// 初期位置
	vec::Vec3 _initialDir;		// 初期向き
	bool _isReturning;			// 初期位置に戻り中かどうか
	float _returnSpeed;			// 初期位置に戻る速度

	// 検知終了後の待機処理用
	bool _waitingReturn;		// 帰還前の待機中フラグ
	float _returnWaitTimer;     // 帰還前の待機タイマー
	static constexpr float RETURN_WAIT_TIME = 3.0f; // 待機時間

	// テレポート関連
	bool _waitingTeleport;			// テレポート待機中フラグ
	float _teleportTimer;			// テレポートまでの待機時間
	static constexpr float TELEPORT_WAIT_TIME = 3.0f; // テレポートまでの待機時間

	// 音検知による移動関連
	bool _isMovingToSound;			// 音源に向かって移動中かどうか
	vec::Vec3 _soundSourcePos;		// 検知した音源の位置
	void UpdateMovingToSound();		// 音源に向かって移動する処理

	// 音源到達後の待機処理
	bool _waitingAtSound;			// 音源到達後の待機中フラグ
	float _soundWaitTimer;			// 音源到達後の待機タイマー
	static constexpr float SOUND_WAIT_TIME = 3.0f; // 音源到達後の待機時間

	// 音検知からの経過時間管理
	bool _soundDetectionActive;		// 音検知タイマーが有効かどうか
	float _soundDetectionTimer;		// 音検知からの経過時間
	static constexpr float SOUND_RETURN_TIME = 5.0f; // 音検知から初期位置に戻るまでの時間

	EffectBase* _effect;		// エフェクト
	EffectBase* _stunEffect;	// スタンエフェクト
	bool _hasFindEffect;	// 追跡時にエフェクトを再生したかどうか

	bool _isInvincible;		// 無敵状態かどうか
	float _stanTimer;		// スタン時間
	int _attachStage;		// ダメージ後のアニメーション名
	static constexpr float STAN_DURATION = 15.0f; // スタン時間

	// アニメーション名
	std::string _attachAnimDamage;	// ダメージアニメーション名
	std::string _attachAnimStan;	// スタンアニメーション名
	std::string _attachAnimGetUp;	// 起き上がりアニメーション名

	// 向き変更のシーケンス関連
	at::vet<int> _dirSequence;		// 向き変更のシーケンス
	size_t _dirSeqIndex;			// 向き変更のシーケンスの現在のインデックス
	float _dirSeqTimer;				// 向き変更のシーケンスのタイマー
	float _dirSeqWaitTime;			// 向き変更のシーケンスの待機時間
	bool _dirSeqActive;				// 向き変更のシーケンスがアクティブかどうか

	bool _playSightOffOnReturn;// 初期位置に戻るときにvoiceをオフにするかどうか

	std::string _customId;

	// 最終目撃地点での見渡し処理
	void ResetChasedSearch();
	void ChasedSearch();
	bool _isSearching;			// 見渡し中か
	vec::Vec3 _searchBaseDir;	// 見渡しの基準向き
	float _searchTimer;			// 見渡し時間
	float _searchSweepSpeed;	// 見渡し速度
	float _searchSweepAngleDeg;	// 見渡し角度（片側）
};