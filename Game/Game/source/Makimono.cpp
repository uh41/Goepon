/*********************************************************************/
// * \file   Makimono.cpp
// * \brief  Šª•¨‚ÌƒNƒ‰ƒX
// *
// * \author ÎX“ø‘å
/*********************************************************************/

#include "Makimono.h"

namespace
{
	constexpr float DEFAULT_DRAW_SIZE = 60.0f;
}

bool Makimono::Initialize()
{
	base::Initialize();
	
	if(!LoadModel(mv1::makimono_01))
	{
		// “Ç‚Ýž‚ÝŽ¸”s
		return false;
	}

	InitializeMakimono(
		vec::Vec3{ 0.0f, 0.0f, 0.0f },
		vec::Vec3{ 0.0f, 0.0f, -1.0f },
		false,
		DEFAULT_DRAW_SIZE);
	_isVisible = true;

	ModelMatrixSetUp();

	return true;
}

bool Makimono::Terminate()
{
	base::Terminate();
	haveMakimono = false;
	_isVisible = false;
	return true;
}

bool Makimono::Process()
{
	base::Process();

	ModelMatrixSetUp();
	return true;
}

bool Makimono::Render()
{
	base::Render();

	if(!_isVisible) { return true; }

	float vorty = atan2(_vDir.x * -1, _vDir.z * -1);

	MATRIX mRotY = MGetRotY(vorty);

	MV1SetPosition(_handle, DxlibConverter::VecToDxLib(_vPos));

	MATRIX mTrans = MGetTranslate(DxlibConverter::VecToDxLib(_vPos));
	MATRIX mScale = MGetScale(VGet(1.8f, 1.8f, 1.8f));

	MATRIX m = MGetIdent();
	m = MMult(m, mRotY);
	m = MMult(m, mScale);
	m = MMult(m, mTrans);

	MV1SetMatrix(_handle, m);
	MV1DrawModel(_handle);

	return true;
}

void Makimono::InitializeMakimono(
	vec::Vec3 position, 
	vec::Vec3 direction, 
	int haveMakimono, 
	float drawSize)
{
	_vPos = position;
	_vDir = direction;
	_isVisible = true;
	this->haveMakimono = haveMakimono;
	_drawSize = drawSize;
}