/*********************************************************************/
// * \file   TitleCamera.cpp
// * \brief  タイトルカメラのクラス
// *
// * \author 石森虹大
/*********************************************************************/

#include "TitleCamera.h"

bool TitleCamera::Initialize()
{
	base::Initialize();

	// タイトルカメラの初期設定
	_vPos = vec::Vec3(50.0f, 120.0f, -250.0f);
	_vTarget = vec::Vec3(25.0f, 50.0f, 0.0f);
	_clipNear = 1.0f;
	_clipFar = 10000.0f;
	_forvScale = 1.0f;

	
	return true;
}

bool TitleCamera::Terminate()
{
	base::Terminate();
	return true;
}

bool TitleCamera::Process()
{
	return true;
}

bool TitleCamera::Render()
{
	return true;
}
