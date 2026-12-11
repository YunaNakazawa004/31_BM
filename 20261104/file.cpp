//========================================================================
// 
// ファイル [ file.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "file.h"

#include "manager.h"
#include "ball.h"
#include "ball_manager.h"
#include "wind.h"
#include "field.h"
#include "wallM.h"
#include "map_object.h"
#include "map.h"

#include <iostream>
#include <fstream>
#include <string>

//========================================================================
// ファイルクラスのコンストラクタ
//========================================================================
CFile::CFile()
{
}

//========================================================================
// ファイルクラスのデストラクタ
//========================================================================
CFile::~CFile()
{
}

//========================================================================
// オブジェクト配置
//========================================================================
CObject* CFile::SetObject(const char* pFilename, const CObject::TYPE type)
{
	// ローカル変数宣言
	std::string filename = pFilename;	// 読み込むファイル名
	std::fstream file(filename);		// ファイル
	std::string line = {};				// テキストを読み込む
	CObject* pObject = nullptr;			// 生成するオブジェクト

	if (file.is_open() == true)
	{// ファイルが開けた
		// ファイルの内容を読み込む
		while (file >> line)
		{
			if (line.find("#") != std::string::npos)
			{// コメント
				std::getline(file, line);

				continue;
			}

			if (line.find("FIELDSET") != std::string::npos && (type == CObject::TYPE_FIELD || type == CObject::TYPE_WALL))
			{// フィールドを設定
				std::string pFieldTexture = "";			// 地面のテクスチャ
				std::string pWallTexture = "";			// 壁のテクスチャ
				D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 初期位置
				D3DXVECTOR3 size = DEFAULT_VECTOR3;		// サイズ
				D3DXVECTOR2 block = DEFAULT_VECTOR2;	// 分割数

				file >> line;					// 次の文字

				if (line.find("FIELDTEXTURE") != std::string::npos)
				{// 地面のテクスチャ
					file >> line;				// =
					file >> pFieldTexture;		// 地面のテクスチャ

					file >> line;				// 次の文字
				}
				
				if (line.find("WALLTEXTURE") != std::string::npos)
				{// 壁のテクスチャ
					file >> line;				// =
					file >> pWallTexture;		// 壁のテクスチャ

					file >> line;				// 次の文字
				}

				if (line.find("POS") != std::string::npos)
				{// 初期位置
					file >> line;				// =
					file >> pos.x;				// 位置
					file >> pos.y;				// 位置
					file >> pos.z;				// 位置

					file >> line;				// 次の文字
				}

				if (line.find("SIZE") != std::string::npos)
				{// サイズ
					file >> line;				// =
					file >> size.x;				// サイズ
					file >> size.y;				// サイズ
					file >> size.z;				// サイズ

					file >> line;				// 次の文字
				}
				
				if (line.find("BLOCK") != std::string::npos)
				{// 分割数(1メッシュあたりのサイズ)
					file >> line;				// =
					file >> block.x;			// 分割数
					file >> block.y;			// 分割数

					file >> line;				// 次の文字
				}

				if (line.find("END_FIELDSET") != std::string::npos)
				{// フィールド設定を終わる
					CField::Load(pFieldTexture.c_str());
					CWallM::Load(pWallTexture.c_str());

					// マップを生成
					pObject = CMap::Create(D3DXVECTOR3(pos.x, pos.y, pos.z), DEFAULT_VECTOR3, block, D3DXVECTOR2(size.x, size.z));
					
					// マップの中心を設定
					CManager::SetCenter(D3DXVECTOR3(pos.x, pos.y, pos.z));

					// 移動限界を設定
					CManager::SetLimit(D3DXVECTOR2((block.x * size.x), (block.y * size.z)));

					// 壁を生成
					CWallM::Create(D3DXVECTOR3(pos.x, pos.y - (block.x * size.x * 2.0f) / 40.0f, (block.y * size.z) - pos.z), DEFAULT_VECTOR3,
						D3DXVECTOR2(40.0f, 1.0f), D3DXVECTOR2((block.x * size.x) / 40.0f, (block.x * size.x) / 40.0f));
					CWallM::Create(D3DXVECTOR3(pos.x, pos.y - (block.x * size.x * 2.0f) / 40.0f, (block.y * size.z) + pos.z), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f),
						D3DXVECTOR2(40.0f, 1.0f), D3DXVECTOR2((block.x * size.x) / 40.0f, (block.x * size.x) / 40.0f));
					CWallM::Create(D3DXVECTOR3(-(block.x * size.x) - pos.x, pos.y - (block.y * size.z * 2.0f) / 80.0f, pos.z), D3DXVECTOR3(0.0f, D3DX_PI * 0.5f, 0.0f),
						D3DXVECTOR2(80.0f, 1.0f), D3DXVECTOR2((block.y * size.z) / 80.0f, (block.y * size.z) / 80.0f));
					CWallM::Create(D3DXVECTOR3((block.x * size.x) + pos.x, pos.y - (block.y * size.z * 2.0f) / 80.0f, pos.z), D3DXVECTOR3(0.0f, D3DX_PI * -0.5f, 0.0f),
						D3DXVECTOR2(80.0f, 1.0f), D3DXVECTOR2((block.y * size.z) / 80.0f, (block.y * size.z) / 80.0f));

					continue;
				}
			}

			if (line.find("BALLSET") != std::string::npos && type == CObject::TYPE_BALL)
			{// 球の情報を設定
				std::string pModelFile = "";			// モデルファイル名
				float fRadius = 0.0f;					// 半径
				float fSpeed = 0.0f, fInertia = 0.0f;	// 回転速度、回転減衰
				int nNumBall = 0;						// 球の数
				D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 位置
				float fRange = 0.0f;					// 範囲
				
				file >> line;					// 次の文字

				if (line.find("MODELFILE") != std::string::npos)
				{// モデルファイル
					file >> line;				// =
					file >> pModelFile;			// モデルファイル名

					file >> line;				// 次の文字
				}
				
				if (line.find("RADIUS") != std::string::npos)
				{// 半径
					file >> line;				// =
					file >> fRadius;			// 半径

					file >> line;				// 次の文字
				}

				if (line.find("SPEED") != std::string::npos)
				{// 回転速度
					file >> line;				// =
					file >> fSpeed;				// 回転速度

					file >> line;				// 次の文字
				}
				
				if (line.find("INERTIA") != std::string::npos)
				{// 回転減衰
					file >> line;				// =
					file >> fInertia;			// 回転減衰

					file >> line;				// 次の文字
				}
				
				if (line.find("NUM_BALL") != std::string::npos)
				{// 球の数
					file >> line;				// =
					file >> nNumBall;			// 球の数

					file >> line;				// 次の文字
				}
				
				if (line.find("POS") != std::string::npos)
				{// 位置
					file >> line;				// =
					file >> pos.x;				// 位置
					file >> pos.y;				// 位置
					file >> pos.z;				// 位置

					file >> line;				// 次の文字
				}
				
				if (line.find("RANGE") != std::string::npos)
				{// 範囲
					file >> line;				// =
					file >> fRange;				// 範囲

					file >> line;				// 次の文字
				}

				if (line.find("END_BALLSET") != std::string::npos)
				{// 球設定を終わる
					CBall::Load(pModelFile.c_str());
					pObject = CBallManager::Create(fRadius, fSpeed, fInertia);
					dynamic_cast<CBallManager*>(pObject)->Random(nNumBall, pos, fRange);

					continue;
				}
			}
			
			if (line.find("WINDSET") != std::string::npos && type == CObject::TYPE_WIND)
			{// 風を設定
				std::string pModelFile = "";			// モデルファイル名
				D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 初期位置
				D3DXVECTOR3 vec = DEFAULT_VECTOR3;		// 風の向き
				float fStrength = 0.0f;					// 強さ
				float fAffect = 0.0f;					// 影響力
				int nBird = 0;							// 鳥の有無

				file >> line;					// 次の文字

				if (line.find("MODELFILE") != std::string::npos)
				{// モデルファイル
					file >> line;				// =
					file >> pModelFile;			// モデルファイル名

					file >> line;				// 次の文字
				}
				
				if (line.find("POS") != std::string::npos)
				{// 初期位置
					file >> line;				// =
					file >> pos.x;				// 位置
					file >> pos.y;				// 位置
					file >> pos.z;				// 位置

					file >> line;				// 次の文字
				}
				
				if (line.find("VEC") != std::string::npos)
				{// 風の向き
					file >> line;				// =
					file >> vec.x;				// 風の向き
					file >> vec.y;				// 風の向き
					file >> vec.z;				// 風の向き

					file >> line;				// 次の文字
				}

				if (line.find("STRENGTH") != std::string::npos)
				{// 強さ
					file >> line;				// =
					file >> fStrength;			// 強さ

					file >> line;				// 次の文字
				}
				
				if (line.find("AFFECT") != std::string::npos)
				{// 影響力
					file >> line;				// =
					file >> fAffect;			// 影響力

					file >> line;				// 次の文字
				}
				
				if (line.find("BIRD") != std::string::npos)
				{// 鳥の有無
					file >> line;				// =
					file >> nBird;				// 鳥の有無

					file >> line;				// 次の文字
				}

				if (line.find("END_WINDSET") != std::string::npos)
				{// 風設定を終わる
					CWind::Load(pModelFile.c_str());
					pObject = CWind::Create(pos, DEFAULT_VECTOR3, vec, fStrength, fAffect, nBird);

					continue;
				}
			}
			
			if (line.find("OBJECTSET") != std::string::npos && type == CObject::TYPE_MAPOBJECT)
			{// 配置オブジェクトを設定
				CMapObject* pMapObject = CManager::GetMapObject();
				int nNumModelFile = 0;					// モデルファイルの数
				std::string pModelFile = "";			// モデルファイル名
				int nNumObject = 0;						// 配置オブジェクトの数
				D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 初期位置
				D3DXVECTOR3 rot = DEFAULT_VECTOR3;		// 初期向き
				int nIdxModel = -1;						// モデルのインデックス

				file >> line;					// 次の文字

				if (line.find("NUM_MODELFILE") != std::string::npos)
				{// モデルファイル数
					file >> line;				// =
					file >> nNumModelFile;		// モデルファイル数

					file >> line;				// 次の文字

					for (int nCntFile = 0; nCntFile < nNumModelFile; nCntFile++)
					{
						if (line.find("MODELFILE") != std::string::npos)
						{// モデルファイル
							file >> line;				// =
							file >> pModelFile;			// モデルファイル名

							pMapObject->Load(pModelFile.c_str());

							file >> line;				// 次の文字
						}
					}
				}

				if (line.find("NUM_OBJECT") != std::string::npos)
				{// 配置オブジェクト数
					file >> line;				// =
					file >> nNumObject;			// 配置オブジェクト数

					file >> line;				// 次の文字

					for (int nCntFile = 0; nCntFile < nNumObject; nCntFile++)
					{
						if (line.find("OBJECT") != std::string::npos)
						{// 配置オブジェクト
							file >> line;				// 次の文字
						}

						if (line.find("POS") != std::string::npos)
						{// 初期位置
							file >> line;				// =
							file >> pos.x;				// 位置
							file >> pos.y;				// 位置
							file >> pos.z;				// 位置

							file >> line;				// 次の文字
						}

						if (line.find("ROT") != std::string::npos)
						{// 初期向き
							file >> line;				// =
							file >> rot.x;				// 向き
							file >> rot.y;				// 向き
							file >> rot.z;				// 向き

							rot.x = (rot.x / 180.0f) * D3DX_PI;
							rot.y = (rot.y / 180.0f) * D3DX_PI;
							rot.z = (rot.z / 180.0f) * D3DX_PI;

							file >> line;				// 次の文字
						}

						if (line.find("INDEX") != std::string::npos)
						{// モデルのインデックス
							file >> line;				// =
							file >> nIdxModel;			// モデルのインデックス

							file >> line;				// 次の文字
						}


						if (line.find("END_OBJECT") != std::string::npos)
						{// 配置オブジェクト
							// 生成
							pMapObject->Create(pos, rot, nIdxModel);

							file >> line;				// 次の文字
						}
					}
				}

				if (line.find("END_OBJECTSET") != std::string::npos)
				{// 配置オブジェクト設定を終わる
					continue;
				}
			}
			
			if (line.find("END_SCRIPT") != std::string::npos)
			{// ファイルの読み込みが完了
				break;
			}
		}

		// ファイルを閉じる
		file.close();
	}
	else
	{// ファイルが開けなかった
		OutputDebugStringA("! ! ! ファイルを開けませんでした ! ! !\n");

		return nullptr;
	}

	return pObject;
}