/*********************************************************************/
// * \file   treasureeffect.h
// * \brief  お宝のエフェクトクラス
// *
// * \author 鈴木裕稀
/*********************************************************************/

#pragma once
#include "effectbase.h"

class TreasureBase;

class TreasureEffect : public EffectBase
{
	typedef EffectBase base;
public:
	TreasureEffect();
	virtual ~TreasureEffect() = default;

	virtual bool Initialize() override;
	virtual bool Terminate() override;
	virtual bool Process() override;
	virtual bool Render() override;

	void SetTreasure(at::vspc<TreasureBase> treasure) { _treasureBase = treasure; }

	void StopEffect(TreasureBase* treasure);

protected:
	at::vspc<TreasureBase> _treasureBase;

	// 宝箱ごとの再生ハンドル管理
	at::umtc<TreasureBase*, int> _playHandles;
};

