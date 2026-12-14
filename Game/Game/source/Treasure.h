/*********************************************************************/
// * \file   Treasure.h
// * \brief  お宝ベースクラス
// *
// * \author 石森虹大
/*********************************************************************/

#pragma once
#include "appframe.h"
#include "objectbase.h"
#include "TreasureBase.h"

class Treasure : public TreasureBase
{
	typedef TreasureBase base;
public:
	bool Initialize() override; // 初期化
	bool Terminate()  override; // 終了
	bool Process()    override; // 処理
	bool Render()     override; // 描画

protected:    
	int _attachIndex;    
};

