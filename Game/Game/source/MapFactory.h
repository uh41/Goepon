/*********************************************************************/
// * \file   MapFactory.h
// * \brief  マップを生成するファクトリクラス
// *
// * \author 石森虹大
/*********************************************************************/

#pragma once
#include "MapBase.h"
#include"appframe.h"

enum class MapType
{
    Map1,
    Map2,
    Map3,
    // 今後追加されるマップタイプ
};

class MapFactory
{
public:
    static MapBase* CreateMap(MapType mapType);
	static MapBase* DestroyMap(MapBase* map);
    static MapType  GetMapTypeFromString(const std::string& mapTypeName);
};