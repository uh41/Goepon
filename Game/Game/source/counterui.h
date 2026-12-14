/*********************************************************************/
// * \file   CounterUi.h
// * \brief  カウンターUIクラス
// *
// * \author 石森虹大
/*********************************************************************/


#pragma once
#include "uibase.h"

namespace counter
{
	static constexpr auto COUNTER_TREASURE_X = 255;//1809.0f
	static constexpr auto COUNTER_TREASURE_Y = 90;//100.0f
	static constexpr auto COUNTER_MAKIMONO_X = 175;
	static constexpr auto COUNTER_MAKIMONO_Y = 70;
	static constexpr auto COUNTER_TREASURE_NEXT_X = 25;
	static constexpr auto COUNTER_MAKIMONO_NEXT_X = 25;
}

class CounterUi : public UiBase
{
	typedef UiBase base;
public:
	CounterUi();
	virtual ~CounterUi() = default;
	virtual bool Initialize() override;
	virtual bool Terminate() override;
	virtual bool Process() override;
	virtual bool Render() override;

	void RenderNumber(int number, int x, int y,bool drawZero = true);

	int GetTreasureCount() const { return _treasureCount; }
	void SetTreasureCount(int count) { _treasureCount = count; }

	void DecreaseTreasureCount();

protected:
	at::art<int, 10> _handleNum; // 数字画像
	int _treasureCount; // 宝物のカウント
};

