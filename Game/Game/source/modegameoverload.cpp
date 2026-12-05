/*********************************************************************/
// * \file   modegameoverload.cpp
// * \brief  ゲームオーバー時の読み込みクラス
// *
// * \author 鈴木裕稀
/*********************************************************************/

#include "modegameoverload.h"
#include "ModeGame.h"
#include "applicationglobal.h"

ModeGameOverLoad::ModeGameOverLoad(ModeBase* ownerGame, const std::string& stageId)
{
	_owner = ownerGame;
	_stageId = stageId.empty() ? "Stage1" : stageId;
	_handle = -1;
	_frameShow = 0;
	_requestedReset = false;
	_spawnedGame = false;
}


ModeGameOverLoad::~ModeGameOverLoad()
{

}

bool ModeGameOverLoad::Initialize()
{
	if(!base::Initialize()) return false;
	_handle = LoadGraph(img::gameoverload);

	return true;
}

bool ModeGameOverLoad::Terminate()
{
	base::Terminate();
	if(_handle != -1)
	{
		DeleteGraph(_handle);
		_handle = -1;
	}
	return true;
}

bool ModeGameOverLoad::Process()
{
	base::Process();

	ModeBase* gameBase = ModeServer::GetInstance()->Get("game");
	if(gameBase == nullptr)
	{
		// gameモードが存在しない場合、新しいgameモードを作成
		if(!_spawnedGame)
		{
			// 新しいゲームモードを作成して初期化
			auto* newGame = new ModeGame();
			newGame->SetInitialStageId(_stageId);

			ModeServer::GetInstance()->Add(newGame, 0, "game");
			ModeServer::GetInstance()->ProcessInit();
			_spawnedGame = true;
		}
		
		return true;
	}
	auto* game = dynamic_cast<ModeGame*>(gameBase);
	if(game == nullptr) return false;

	// ゲームモードが存在する場合、ロード完了を待つ
	if(game->IsLoadComplete())
	{
		game->StartSpotLightFadeIn();
		ModeServer::GetInstance()->Del(this);
	}
	return true;
}

bool ModeGameOverLoad::Render()
{
	base::Render();

	_frameShow++;

	DrawFormatString(10, 10, GetColor(255, 255, 0), "ModeGameOverLoad Render frame=%d handle=%d", _frameShow, _handle);

	if(_handle != -1)
	{
		int screenW, screenH;
		GetScreenState(&screenW, &screenH, nullptr);

		int imgW, imgH;
		GetGraphSize(_handle, &imgW, &imgH);
		DrawFormatString(10, 30, GetColor(255, 255, 0), "imgW=%d imgH=%d", imgW, imgH);

		int x = (screenW - imgW) / 2;
		int y = (screenH - imgH) / 2;

		DrawGraph(x, y, _handle, TRUE);
	}
	else
	{
		DrawString(10, 10, "GameOver overlay missing", GetColor(255, 0, 0));
	}
	return true;
}