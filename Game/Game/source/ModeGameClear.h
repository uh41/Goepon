/*********************************************************************/
// * \file   ModeGameClear.h
// * \brief  ゲームクリアモードクラス
// *
// * \author 石森虹大
/*********************************************************************/

#pragma once
#include "modegame.h"
#include "appframe.h"

class ModeGameClear :public ModeBase
{
	typedef ModeBase base;
public:
	explicit ModeGameClear(ModeBase* ownerGame = nullptr) : _ownerGame(ownerGame) {} // コンストラクタ

	virtual bool Initialize() override;
	virtual bool Terminate() override;
	virtual bool Process() override;
	virtual bool Render() override;

private:
	ModeBase* _ownerGame; // 所有しているゲームモードへのポインタ

};

