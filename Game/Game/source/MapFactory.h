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

    /// <summary>
    /// インスタンスを生成する
    /// </summary>
    static MapBase* CreateMap(MapType mapType);

    /// <summary>
    /// マップを破棄する
    /// </summary>
    /// <param name="map">指定されたマップ</param>
    /// <returns></returns>
	static MapBase* DestroyMap(MapBase* map);

    /// <summary>
	/// 文字列からマップデータを取得する
    /// </summary>
    /// <param name="mapTypeName"></param>
    /// <returns></returns>
    static MapType  GetMapTypeFromString(const std::string& mapTypeName);
};