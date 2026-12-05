/*********************************************************************/
// * \file   ModeGameClearLoad.cpp
// * \brief  クリア時のロードクラス
// *
// * \author 鈴木裕稀
/*********************************************************************/

#include "ModeGameClearLoad.h"
#include "ModeAffterScenario.h"

ModeGameClearLoad::ModeGameClearLoad(ModeBase* owneeGame, const std::string& stageId)
{
	_owner = owneeGame;
	_stageId = stageId.empty() ? "Stage1" : stageId; // デフォルトのステージID
	_handle = -1;
	_frameShow = 0;
	_requestedReset = false;
	_spawnedGame = false;

	_stageManager = std::make_unique<StageManager>();
	_stageManager->SetStages(gGlobal.GetStageList());
}

ModeGameClearLoad::~ModeGameClearLoad()
{

}

bool ModeGameClearLoad::Initialize()
{
	base::Initialize();
	_handle = LoadGraph(img::Loading_1start);
	return true;
}

bool ModeGameClearLoad::Terminate()
{
	base::Terminate();
	if(_handle != -1)
	{
		DeleteGraph(_handle);
		_handle = -1;
	}
	return true;
}

bool ModeGameClearLoad::Process()
{
	base::Process();

	// 先に次のステージIDを決定する
	std::string nextStageId;
	if(_stageManager)
	{
		nextStageId = _stageManager->GetNextStageId(_stageId);
	}

	// 次のステージがない場合は既存の ModeGame を削除してシナリオモードへ
	if(nextStageId.empty())
	{
		gGlobal.UnloadMapData(_stageId);
		gGlobal.UnloadStageData(_stageId);

		// もし既に game モードが存在していたら削除予約する（表示されないようにする）
		ModeBase* existingGame = ModeServer::GetInstance()->Get("game");
		if(existingGame)
		{
			ModeServer::GetInstance()->Del(existingGame);
		}

		ModeServer::GetInstance()->Add(new ModeAfScenario(), 0, "ModeAffterScenario");
		ModeServer::GetInstance()->ProcessInit();
		ModeServer::GetInstance()->Del(this);
		return true;
	}

	// ModeGameが存在するかを確認
	ModeBase* gameBase = ModeServer::GetInstance()->Get("game");
	if(gameBase == nullptr)
	{
		// gameがないなら待機してから新しく追加してロード追加
		if(!_spawnedGame)
		{
			// 画像が読み込まれるまで待つ
			if(_handle == -1)
			{
				return true;
			}

			// 次のステージが既に確定しているので、ここで ModeGame を起動
			auto* newGame = new ModeGame();
			newGame->SetInitialStageId(nextStageId);

			ModeServer::GetInstance()->Add(newGame, 0, "game");
			// ProcessInit() をここでは呼ばない - 次のフレームで初期化させる
			_spawnedGame = true;
		}
		return true;
	}

	// gameが存在する場合、ModeGameにキャストしてロード完了を確認
	auto* game = dynamic_cast<ModeGame*>(gameBase);
	if(game == nullptr) return false;

	// 新しく追加された ModeGame のロードが完了したらオーバーレイを削除する
	if(game->IsLoadComplete())
	{
		ModeServer::GetInstance()->Del(this);
	}
	return true;
}

bool ModeGameClearLoad::Render()
{
	base::Render();

	ModeBase* gameClear = ModeServer::GetInstance()->Get("ModeGameClear");
	bool shouldRender = (gameClear == nullptr);

	if(shouldRender)
	{
		_frameShow++;

		// デバッグ: Render 呼び出し確認表示（画面左上）
		DrawFormatString(10, 10, GetColor(0, 255, 255), "ModeGameClearLoad Render frame=%d handle=%d", _frameShow, _handle);

		if(_handle != -1)
		{
			// 画像を画面中央に描画
			int screenW, screenH;
			GetScreenState(&screenW, &screenH, nullptr);

			int imgW, imgH;
			GetGraphSize(_handle, &imgW, &imgH);

			int x = (screenW - imgW) / 2;
			int y = (screenH - imgH) / 2;

			DrawGraph(x, y, _handle, TRUE);
		}
		else
		{
			// フォールバック表示（デバッグ用）
			DrawString(10, 50, "GameClear Loading...", GetColor(0, 255, 255));
		}
	}
	return true;
}