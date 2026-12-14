/*********************************************************************/
// * \file   TitleTanuki.h
// * \brief  タイトル用のタヌキクラス
// *
// * \author 石森虹大
/*********************************************************************/

#pragma once
#include "CharaBase.h"	
class TitleTanuki: public CharaBase
{
	typedef CharaBase base;
public:
	bool Initialize() override;
	bool Terminate() override;
	bool Process() override;
	bool Render() override;

protected:
};