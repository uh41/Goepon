/*********************************************************************/
// * \file   Makimono.h
// * \brief  巻物のクラス
// *
// * \author 石森虹大
/*********************************************************************/

#pragma once
#include "charabase.h"
#include "appframe.h"	
class Makimono : public CharaBase
{
	typedef CharaBase base;
public:
	
	bool Initialize() override;
	bool Terminate() override;
	bool Process() override;
	bool Render() override;

	// デバック用(モデルを表示/非表示)
	bool IsVisible() const { return _isVisible; }
	void SetVisible(bool isVisible) { _isVisible = isVisible; }

	int HaveMakimono() const       { return haveMakimono; }
	void SetHaveMakimono(int have) { haveMakimono = have; }
protected:
	int  haveMakimono;
	bool  _isVisible;
	float _drawSize;

private:
	/// <summary>
	/// 巻物の初期化
	/// </summary>
	/// <param name="position"></param>
	/// <param name="direction"></param>
	/// <param name="haveMakimono"></param>
	/// <param name="drawSize"></param>
	void InitializeMakimono(vec::Vec3 position, vec::Vec3 direction, int haveMakimono, float drawSize);
	
};

