/*********************************************************************/
// * \file   applicationbase.cpp
// * \brief  アプリケーションベースクラス
// *
// * \author 授業、鈴木裕稀
/*********************************************************************/

#include "ApplicationBase.h"
#include "../ResourceServer.h"

#ifdef _DEBUG
#include <crtdbg.h>
#define NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#else
#define NEW new
#endif

ApplicationBase	*ApplicationBase::_lp_instance = nullptr;
Fade* ApplicationBase::_fade = nullptr;


ApplicationBase::ApplicationBase()
{
	_lp_instance = this;
	_fade = Fade::GetInstance();
	_gKey = 0;
	_gTrg = 0;
	_serverMode = nullptr;
	_frameRateController = std::make_unique<FrameRateController>(60.0);  
	_requestExit = false;
}

ApplicationBase::~ApplicationBase()
{
	
}

bool ApplicationBase::Initialize(HINSTANCE hInstance)
{
	// DXライブラリの初期化
	if(AppWindowed())
	{
		ChangeWindowMode(true);							// ウィンドウモードに指定する
	}
	SetGraphMode(DispSizeW(), DispSizeH(), 32);

	// DirectX11を使用するようにする(DirectX9も可、一部機能不可)
	// Effekseerを使用するには必ず設定する。
	SetUseDirect3DVersion(DX_DIRECT3D_11);

	SetZBufferBitDepth(32);// Zバッファのビット深度を32ビットに設定

	// アプリ側でDXLib_Init()前にやりたい処理を呼ぶ
	if(!BeforeDXLib_Init())
	{
		return false;
	}

	if (DxLib_Init() == -1)
	{	// エラーが起きたら直ちに終了
		return false;
	}
	SetDrawScreen(DX_SCREEN_BACK);		// 描画先画面を裏画面にセット

	// Effekseerを初期化する。
	// 引数には画面に表示する最大パーティクル数を設定する。
	if(Effekseer_Init(8000) == -1)
	{
		DxLib_End();
		return false;
	}

	// フルスクリーンウインドウの切り替えでリソースが消えるのを防ぐ。
	// Effekseerを使用する場合は必ず設定する。
	SetChangeScreenModeGraphicsSystemResetFlag(FALSE);

	// DXライブラリのデバイスロストした時のコールバックを設定する。
	// ウインドウとフルスクリーンの切り替えが発生する場合は必ず実行する。
	// ただし、DirectX11を使用する場合は実行する必要はない。
	Effekseer_SetGraphicsDeviceLostCallbackFunctions();

	// 乱数初期化
	srand((unsigned int)time(NULL));

	// モードサーバの初期化
	_serverMode = NEW ModeServer();

	_frameRateController->Initialize();
	return true;
}

bool ApplicationBase::Terminate()
{
	// モードサーバの終了
	
	delete _serverMode;

	ResourceServer::Release();
	
	// Effekseerを終了する。
	Effkseer_End();
	// DXライブラリ開放
	DxLib_End();

	return true;
}


bool ApplicationBase::Input()
{
	// キーの入力、トリガ入力を得る
	int keyold = _gKey;
	_gKey = GetJoypadInputState(DX_INPUT_KEY_PAD1);
	_gTrg = (_gKey ^ keyold) & _gKey;	// キーのトリガ情報生成（押した瞬間しか反応しないキー情報）
	_gRel = (_gKey ^ keyold) & ~_gKey;	// キーのリリース情報生成（離した瞬間しか反応しないキー情報）

	return true;
}

void ApplicationBase::RequestExit()
{
	_requestExit = true;
}

bool ApplicationBase::IsExitRequested() const
{
	return _requestExit;
}

bool ApplicationBase::Process()
{
	_fade->Process();

	_serverMode->ProcessInit();
	_serverMode->Process();
	_serverMode->ProcessFinish();
	return true;
}

bool ApplicationBase::Render()
{
	_fade->Render();
	_serverMode->RenderInit();
	_serverMode->Render();
	_serverMode->RenderFinish();
	return true;
}
