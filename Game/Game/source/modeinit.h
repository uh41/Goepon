/*********************************************************************/
// * \file   modeinit.h
// * \brief  学校のロゴクラス
// *
// * \author 鈴木裕稀
/*********************************************************************/

#pragma once
#include "appframe.h"

class ModeInit : public ModeBase
{
public:

	ModeInit();
	virtual ~ModeInit();
	virtual bool Initialize()override;
	virtual bool Terminate()override;
	virtual bool Process()override;
	virtual bool Render()override;
};

