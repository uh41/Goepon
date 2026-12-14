
/*********************************************************************/
// * \file   map.cpp
// * \brief  マップクラス
// *
// * \author 鈴木裕稀
// * \date   2025/12/25
// * \作業内容: 新規作成 鈴木裕稀　2025/12/15
//				Jsonファイル読み込み　鈴木裕稀　2025/12/25
//				ライトの実装　　　　　石森虹大
//				シャドウマップの実装　石森虹大						
/*********************************************************************/

#include "map.h"
#include "appframe.h"

// 初期化
bool Map::Initialize()
{
	if(!base::Initialize()) { return false; }

	// マップ
	_iHandleSkySphere = MV1LoadModel("res/SkySphere/skysphere.mv1");

	constexpr int MAP_SELECT = 2;

	if(MAP_SELECT == 0)
	{
		// ダンジョン
		_iHandleMap = MV1LoadModel("res/map/SM_map.mv1");
		_iFrameMapCollision = MV1SearchFrame(_iHandleMap, "pPlane1");

		// コリジョン情報の生成
		MV1SetupCollInfo(_iHandleMap, _iFrameMapCollision, 16, 16, 16);
		MV1SetFrameVisible(_iHandleMap, _iFrameMapCollision, FALSE);
	}
	else if(MAP_SELECT == 1)
	{
		// フィールド
		_iHandleMap = MV1LoadModel("res/Ground/Ground.mv1");
		_iFrameMapCollision = MV1SearchFrame(_iHandleMap, "ground_navmesh");

		// コリジョン情報の生成
		MV1SetupCollInfo(_iHandleMap, _iFrameMapCollision, 16, 16, 16);
		MV1SetFrameVisible(_iHandleMap, _iFrameMapCollision, FALSE);
	}
	else if(MAP_SELECT == 2)
	{
		_sPath = "res/map/";
		_sJsonFile = "beta.json";
		_sJsonObjectName = "stage";

		_iFile.open(_sPath + _sJsonFile);
		nlohmann::json json;

		_iFile >> json;

		nlohmann::json stage = json.at(_sJsonObjectName);
		for(auto& data : stage)
		{
			mymath::BLOCKPOS pos;

			// 明示的に初期化しておく
			pos.name.clear();
			pos.x = pos.y = pos.z = 0.0f;
			pos.rx = pos.ry = pos.rz = 0.0f;
			pos.sx = pos.sy = pos.sz = 1.0f;
			pos.modelHandle = -1;
			pos.drawFrame = -1;
			pos.collisionFrame = -1;

			data.at("objectName").get_to(pos.name);
			// UEは左手座標系/Zup →左手座標系/Yup に変換しつつ取得
			data.at("translate").at("x").get_to(pos.x);
			data.at("translate").at("z").get_to(pos.y);
			data.at("translate").at("y").get_to(pos.z);
			pos.z *= -1.0f;
			data.at("rotate").at("x").get_to(pos.rx);
			data.at("rotate").at("z").get_to(pos.ry);
			data.at("rotate").at("y").get_to(pos.rz);
			pos.rx = DEG2RAD(pos.rx);
			pos.ry = DEG2RAD(pos.ry);
			pos.rz = DEG2RAD(pos.rz);
			data.at("scale").at("x").get_to(pos.sx);
			data.at("scale").at("z").get_to(pos.sy);
			data.at("scale").at("y").get_to(pos.sz);

			// 名前のモデルがすでに読み込み済か？
			if(_mModelHandle.count(pos.name) == 0)
			{
				// まだ読み込まれていない。読み込みを行う
				std::string filename = _sPath + pos.name + ".mv1";
				int h = MV1LoadModel(filename.c_str());
				_mModelHandle[pos.name] = h;
				if(h < 0)
				{
					DxLib::printfDx("Failed to load model: %s (path=%s)\n", pos.name.c_str(), filename.c_str());
				}
			}
			// 名前から使うモデルハンドル＆表示フレームを決める
			if(_mModelHandle.count(pos.name) > 0)
			{
				pos.modelHandle = _mModelHandle[pos.name];
				if(pos.modelHandle >= 0)
				{
					pos.drawFrame = MV1SearchFrame(pos.modelHandle, pos.name.c_str());
				}
			}

			// Collision フレームは各ブロックごとに求めて保存（グローバル変数を上書きしない）
			pos.collisionFrame = -1;
			if(pos.modelHandle >= 0)
			{
				// まずは想定名で検索
				pos.collisionFrame = MV1SearchFrame(pos.modelHandle, "collision");

				// 見つからなければモデル内フレームを列挙して "Collision" を含むものを探す
				if(pos.collisionFrame < 0)
				{
					int frameNum = MV1GetFrameNum(pos.modelHandle);
					//DxLib::printfDx("Model '%s' has %d frames\n", pos.name.c_str(), frameNum);
					for(int fi = 0; fi < frameNum; ++fi)
					{
						const char* fname = MV1GetFrameName(pos.modelHandle, fi);
						if(fname)
						{
							//DxLib::printfDx("  frame[%d] = %s\n", fi, fname);
							std::string s(fname);
							if(s.find("Collision") != std::string::npos || s.find("collision") != std::string::npos)
							{
								pos.collisionFrame = fi;
								//DxLib::printfDx("  -> selected collision frame %d ('%s') for model '%s'\n", fi, fname, pos.name.c_str());
								break;
							}
						}
					}
				}

				// 見つかったらコリジョン情報を生成、見つからなければ警告
				if(pos.collisionFrame >= 0)
				{
					MV1SetupCollInfo(pos.modelHandle, pos.collisionFrame, 16, 16, 16);
					MV1SetFrameVisible(pos.modelHandle, pos.collisionFrame, FALSE);
				}
				else
				{
					//DxLib::printfDx("Warning: Collision frame not found for model '%s' (handle=%d)\n", pos.name.c_str(), pos.modelHandle);
				}
			}
			else
			{
				//DxLib::printfDx("Warning: model handle invalid for '%s'\n", pos.name.c_str());
			}

			// データをコンテナに追加（モデル番号があれば）
			if(pos.modelHandle != -1)
			{
				_vBlockPos.push_back(pos);
			}
		}


		_ground_handle = LoadGraph(img::BG_stone);
		// 以降の初期化（省略せず元の処理を入れてください）
		_half_polygon_size = GROUND_POLYGON_SIZE * 0.5f;
		_start_x = -_half_polygon_size * StCas<float>(GROUND_X);
		_start_z = -_half_polygon_size * StCas<float>(GROUND_Z);
		_ground_normal = VGet(0.0f, 1.0f, 0.0f);
		_diffuse = GetColorU8(255, 255, 255, 255);
		_specular = GetColorU8(0, 0, 0, 0);
		_ground_pos_0 = VGet(0.0f, -20.0f, 0.0f);
		_ground_pos_1 = VGet(0.0f, -20.0f, GROUND_POLYGON_SIZE);
		_ground_pos_2 = VGet(GROUND_POLYGON_SIZE, -20.0f, 0.0f);
		_ground_pos_3 = VGet(GROUND_POLYGON_SIZE, -20.0f, GROUND_POLYGON_SIZE);
		_ground_pos_list = { _ground_pos_0, _ground_pos_1, _ground_pos_2, _ground_pos_3 };
		_u_list = { 0.0f, 0.0f, 1.0f, 1.0f };
		_v_list = { 0.0f, 1.0f, 0.0f, 1.0f };
	}
	else if(MAP_SELECT == 3)
	{
		// 地面を使うパターン（モデルは読み込まない）
		_iHandleMap = -1;
		_iFrameMapCollision = -1;

	}
	
	// シャドウマップの生成
	_iHandleShadowMap = MakeShadowMap(2048, 2048);

	// ライト初期設定
	_mainLight.SetDir(VGet(-1.0f, -1.0f, 0.5f));

	// 環境光（弱め）
	_mainLight.SetAmbient(VGet(0.05f, 0.03f, 0.02f), 1.0f);

	// 拡散光（オレンジ寄り）
	_mainLight.SetDiffuse(VGet(1.0f, 0.75f, 0.45f), 1.0f);

	// 鏡面反射（白寄りに少し）
	_mainLight.SetSpecular(VGet(0.8f, 0.8f, 0.8f), 1.0f);

	_mainLight.SetCastShadow(true);
	return true;
}

// 終了
bool Map::Terminate()
{
	// スカイスフィアモデルの削除
	if(_iHandleSkySphere >= 0)
	{
		MV1DeleteModel(_iHandleSkySphere);
		_iHandleSkySphere = -1;
	}

	// メインマップモデルの削除
	if(_iHandleMap >= 0)
	{
		MV1DeleteModel(_iHandleMap);
		_iHandleMap = -1;
	}

	// シャドウマップの削除
	if(_iHandleShadowMap >= 0)
	{
		DeleteShadowMap(_iHandleShadowMap);
		_iHandleShadowMap = -1;
	}

	// 地面テクスチャハンドルの削除
	if(_ground_handle >= 0)
	{
		DeleteGraph(_ground_handle);
		_ground_handle = -1;
	}

	// 個別モデルハンドルの削除
	for(auto& pair : _mModelHandle)
	{
		if(pair.second >= 0)
		{
			MV1DeleteModel(pair.second);
		}
	}
	_mModelHandle.clear();

	// ベクターのクリア
	_ground_vertex.clear();
	_ground_index.clear();
	_vBlockPos.clear();

	// ファイルストリームのクローズ
	if(_iFile.is_open())
	{
		_iFile.close();
	}

	base::Terminate();
	return true;
}

// 計算処理
bool Map::Process()
{
	base::Process();

	auto offset_index = 0;
	_ground_vertex.clear();
	_ground_index.clear();
	//_ground_vertex.reserve(static_cast<int>(GROUND_Z * GROUND_X) * 4);
	//_ground_index.reserve(static_cast<int>(GROUND_Z * GROUND_X) * 6);

	for(int i= 0; i < GROUND_Z * GROUND_X; i++)
	{
		int z = i / StCas<int>(GROUND_X);// 行
		int x = i % StCas<int>(GROUND_X);// 列

		auto offset_x = _start_x + StCas<float>(x) * GROUND_POLYGON_SIZE;
		auto offset_z = _start_z + StCas<float>(z) * GROUND_POLYGON_SIZE;

		for(int j = 0; j < 4; j++)
		{
			VERTEX3D vertex;
			VECTOR base = _ground_pos_list[j];

			base.x += offset_x;
			base.z += offset_z;

			vertex.pos = base;
			vertex.norm = _ground_normal;
			vertex.dif = _diffuse;
			vertex.spc = _specular;
			vertex.u = _u_list[j];
			vertex.v = _v_list[j];

			_ground_vertex.push_back(vertex);
		}

		// 2枚の三角形のインデックス
		auto index = StCas<unsigned short>(i * 4);
		_ground_index.push_back(StCas<unsigned short>(index + 0));
		_ground_index.push_back(StCas<unsigned short>(index + 1));
		_ground_index.push_back(StCas<unsigned short>(index + 2));
		_ground_index.push_back(StCas<unsigned short>(index + 2));
		_ground_index.push_back(StCas<unsigned short>(index + 1));
		_ground_index.push_back(StCas<unsigned short>(index + 3));
	}

	for(auto& block : _vBlockPos)
	{
		if(block.modelHandle < 0)
		{
			continue;
		}

		MV1SetPosition(block.modelHandle, VGet(block.x, block.y, block.z));
		MV1SetRotationXYZ(block.modelHandle, VGet(block.rx, block.ry, block.rz));
		MV1SetScale(block.modelHandle, VGet(block.sx, block.sy, block.sz));

		// コリジョン情報を transform 後の状態に更新（重要）
		MV1RefreshCollInfo(block.modelHandle, -1);
	}

	// SkySphere（スケール・位置）設定
	if(_iHandleSkySphere >= 0)
	{
		// 例：200倍（必要な値に調整）
		float kSkySphereScale = 200.0f;
		MV1SetScale(_iHandleSkySphere, VGet(kSkySphereScale, kSkySphereScale, kSkySphereScale));

		// 原点固定だと移動で端が見えるので、カメラに追従させる（推奨）
		if(_cam)
		{
			MV1SetPosition(_iHandleSkySphere, DxlibConverter::VecToDxLib(_cam->GetPos()));
		}

		// 変換後の当たり判定更新が不要なら、この行はいりません
		// MV1RefreshCollInfo(_iHandleSkySphere, -1);
	}


	return true;
}

// 描画処理
bool Map::Render()
{
	base::Render();

	// 3D基本設定
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);
	SetUseBackCulling(TRUE);

	// ライト設定
	const int extent = 800; // シャドウマップの範囲
	_mainLight.ApplyShadowMap(_iHandleShadowMap, DxlibConverter::VecToDxLib(_cam->GetTarget()), extent);

	// 2回まわして、path = 0; シャドウマップへの描画、path = 1; モデルの描画(シャドウ適用）	
	VECTOR lightdir = VGet(-1.0f, -1.0f, 0.5f);
#if 1 // 平行ライト
	SetGlobalAmbientLight(GetColorF(0.f, 0.f, 0.f, 0.f));
	ChangeLightTypeDir(lightdir);
#endif
#if 0 // ポイントライト
	SetGlobalAmbientLight(GetColorF(0.f, 0.f, 0.f, 0.f));
	ChangeLightTypePoint(VAdd(_pos, VGet(0.50f, 0)), 1000.f, 0.f, 0.005f, 0.f);
#endif

	// シャドウマップが想定するライトの方向もセット
	SetShadowMapLightDirection(_iHandleShadowMap, lightdir);

	// シャドウマップに描画する範囲を設定
	// カメラの注視点を中心にする
	float lenght = 800.f;
	DxlibConverter::SetShadowMapDrawArea(
		_iHandleShadowMap,
		vec3::VAdd(_cam->GetTarget(), vec3::VGet(-lenght, -1.0f, -lenght)),
		vec3::VAdd(_cam->GetTarget(), vec3::VGet(lenght, lenght, lenght))
	);
	// 2回まわして、path = 0: シャドウマップへの描画、path = 1: モデルの：描画
	for(int path = 0; path < 2; path++)
	{
		if(path == 0)
		{
			// シャドウマップへの描画準備
			ShadowMap_DrawSetup(_iHandleShadowMap);

			// シャドウキャスターを描画(スカイは通常描かない)
			if(_iHandleMap >= 0) MV1DrawModel(_iHandleMap);
			for(auto & block : _vBlockPos)
			{
				MV1SetPosition(block.modelHandle, VGet(block.x, block.y, block.z));
				MV1SetRotationXYZ(block.modelHandle, VGet(block.rx, block.ry, block.rz));
				MV1SetScale(block.modelHandle, VGet(block.sx, block.sy, block.sz));
				MV1DrawModel(block.modelHandle);
			}
		}
		else // path == 1
		{
			// シャドウマップへの描画終了
			ShadowMap_DrawEnd();

			// 描画に使用するシャドウマップを設定
			//SetUseShadowMap(0, _iHandleShadowMap);

			// ライト設定をレンダラに適用（アンビエント・ライト種別等）
			_mainLight.ApplyRenderer();

			// 本描画パス：マップ・スカイスフィア・ブロックを描画（シャドウマップが適用される）
			if (_iHandleMap >= 0) MV1DrawModel(_iHandleMap);
			if (_iHandleSkySphere >= 0) MV1DrawModel(_iHandleSkySphere);
			for (auto& block : _vBlockPos)
			{
				MV1SetPosition(block.modelHandle, VGet(block.x, block.y, block.z));
				MV1SetRotationXYZ(block.modelHandle, VGet(block.rx, block.ry, block.rz));
				MV1SetScale(block.modelHandle, VGet(block.sx, block.sy, block.sz));
				MV1DrawModel(block.modelHandle);
			}
		}
	}
	// シャドウマップの解除
	//SetUseShadowMap(0, -1);

	if (_ground_handle == -1)
	{
		return false;
	}

	// 地面を描画
	auto vertex_num = StCas<int>(_ground_vertex.size());
	auto index_num = StCas<int>(_ground_index.size());

	// ポリゴンが1つもなければ描画しない
	if(3 > vertex_num || 3 > index_num)
	{
		return false;
	}
	auto polygon_num = index_num / 3;
	DrawPolygonIndexed3D(_ground_vertex.data(), vertex_num, _ground_index.data(), polygon_num, _ground_handle, FALSE);

	for(auto & block : _vBlockPos)
	{
		// ブロックモデルを描画
		MV1SetPosition(block.modelHandle, VGet(block.x, block.y, block.z));
		MV1SetRotationXYZ(block.modelHandle, VGet(block.rx, block.ry, block.rz));
		MV1SetScale(block.modelHandle, VGet(block.sx, block.sy, block.sz));
		MV1DrawModel(block.modelHandle);
	}

	return true;
}

// モデルの読み込み
bool Map::LoadModel(std::string fileName, std::string attachFrameName)
{
	// モデルの読み込み
	_iHandleMap = ResourceServer::MV1LoadModel(fileName.c_str());
	if(_handle < 0)
	{
		return false;
	}

	// アタッチフレーム名が指定されていれば、アタッチフレームのインデックスを取得
	if(!attachFrameName.empty())
	{
		// アタッチフレームのインデックスを取得
		_iFrameMapCollision = MV1SearchFrame(_handle, attachFrameName.c_str());
		// アタッチフレームが見つからなかった場合はエラー
		if(_iFrameMapCollision >= 0)
		{
			// アタッチフレームを非表示にする
			MV1SetFrameVisible(_handle, _iFrameMapCollision, FALSE);
		}
	}
	return true;
}
