/*********************************************************************/
// * \file   ModeAfScenario.cpp
// * \brief  アフターシナリオのクラス
// *
// * \author 石森虹大
/*********************************************************************/

#include "modeAffterScenario.h"
#include "modegame.h"
#include "modecredit.h"
#include "applicationglobal.h"

#ifdef _DEBUG
#include <crtdbg.h>
#define NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#else
#define NEW new
#endif

ModeAfScenario::ModeAfScenario()
{
	Initialize();

	Fade::GetInstance()->ColorMask(0, 0, 0, 0);		// カラーマスクの設定
	_state = ModeBase::State::WAIT;
	_fadeTimer = 0;
}

ModeAfScenario::~ModeAfScenario()
{
	Terminate();
}

bool ModeAfScenario::Initialize()
{
	ModeScenarioBase::Initialize();
	_soundServer = std::make_shared<soundserver::SoundServer>();

	_page =
	{
		{ LoadGraph(img::ending_completed1), mp3::UI_Henshin_pon },// 画像読み込み, 音声ファイル
		{ LoadGraph(img::ending_completed2), mp3::UI_savepoint},
		{ LoadGraph(img::ending_completed3), mp3::UI_Henshin_pon },
	};
	_pageNo = 0;

	//if(!_page.empty())
	//{
	//	_se = std::make_shared<soundserver::SoundItemSE>(_page[_pageNo].voiceFile);
	//	_soundServer->Add("se", _se);
	//	_se->Play();
	//}

	if(gGlobal._soundServer)
	{
		if(auto bgm = gGlobal._soundServer->Get("120"))
		{
			bgm->Play();
		}
	}

	_moveHandle = LoadGraph(ui::prologe_config);

	return true;
}

bool ModeAfScenario::Terminate()
{
	ModeBase::Terminate();

	if(gGlobal._soundServer)
	{
		if(auto bgm = gGlobal._soundServer->Get("120"))
		{
			bgm->Stop();
		}
	}


	if(_soundServer)
	{
		_soundServer->StopType(soundserver::SoundItemBase::TYPE::VOICE);
		_soundServer->Clear();
		_soundServer = nullptr;
	}

	for(auto& page : _page)
	{
		if(page.handle != -1)
		{
			DeleteGraph(page.handle);
			page.handle = -1;
		}
	}
	_page.clear();

	return true;
}

bool ModeAfScenario::Process()
{
	ModeServer::GetInstance()->SkipProcessUnderLayer();
	ModeServer::GetInstance()->SkipRenderUnderLayer();

	// サウンド更新
	_soundServer->Update();

	int trg = ApplicationBase::GetInstance()->GetTrg();

	switch(_state)
	{
		case ModeGame::State::WAIT:
		{
			// 次のページへ
			if (trg & PAD_INPUT_1)
			{
				if(!_page[_pageNo].voiceFile.empty())
				{
					if(_soundServer)
					{
						_soundServer->StopType(soundserver::SoundItemBase::TYPE::SE);
						_se = std::make_shared<soundserver::SoundItemSE>(_page[_pageNo].voiceFile);
						_soundServer->Add("se", _se);
						_se->Play();
					}
				}

				// 最終ページならフェードアウト
				if (_pageNo >= StCas<int>(_page.size()) - 1)
				{
					_state = ModeGame::State::FADE_OUT;
					Fade::GetInstance()->FadeOut(0, 0, 0, FADE_FRAME);	// フェードアウト開始
				}
				else
				{
					ChangePage(1);
				}
			}

			//// 前のページに行く
			//if (trg & PAD_INPUT_2)
			//{
			//	ChangePage(-1);
			//}
			break;
		}
		case ModeBase::State::FADE_OUT:
		{
			Fade::GetInstance()->Process();

			if(Fade::GetInstance()->IsFade() == false)
			{
				_state = ModeBase::State::DONE;
			}
			break;
		}
		case ModeBase::State::DONE:
		{
			// 次のモードへ移行
			ModeServer::GetInstance()->Add(NEW ModeCredit(), 2, "credit");
			ModeServer::GetInstance()->Del(this);
			break;
		}
	}
	return true;
}

bool ModeAfScenario::Render()
{
	ModeBase::Render();

	if (!_page.empty() && _page[_pageNo].handle != -1)
	{
		DrawGraph(0, 0, _page[_pageNo].handle, TRUE);
	}

	DrawGraph(ui::MOVE_X, ui::MOVE_Y, _moveHandle, TRUE);

	Fade::GetInstance()->Render();
	return true;
}
