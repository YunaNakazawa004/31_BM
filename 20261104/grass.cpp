//========================================================================
// 
// 草 [ grass.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "grass.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "Xmodel.h"

#include "map.h"
#include "camera.h"
#include "fog.h"
#include "particle3D.h"
#include "leaf.h"
#include "stage_manager.h"
#include "goal.h"

#include <iostream>
#include <fstream>
#include <string>

//************************************************************************
// マクロ定義
//************************************************************************
#define RADIUS				(20.0f)				// 半径
#define COLL_DIST			(m_fRadius)			// 倒れ始める距離

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CGrass::m_aIdxModel[NUM_GRASS] = {};		// 草モデルのインデックス
std::vector<int> CGrass::m_vModelInfo;			// 草のモデル情報
std::vector<D3DXVECTOR3> CGrass::m_vPosInfo;	// 草の位置情報
std::vector<D3DXVECTOR3> CGrass::m_vRotInfo;	// 草の向き情報
int CGrass::m_nNumGrass = 0;					// 草の数

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CGrass::Load(void)
{
	// ローカル変数宣言
	CXModel* pXModel = CManager::GetXModel();			// モデル管理へのポインタ

	// テクスチャの設定
	m_aIdxModel[0] = pXModel->Register("data\\MODEL\\grass1_S.x");
	m_aIdxModel[1] = pXModel->Register("data\\MODEL\\grass1_M.x");
	m_aIdxModel[2] = pXModel->Register("data\\MODEL\\grass1_L.x");

	if (m_aIdxModel[0] == -1 || m_aIdxModel[1] == -1 || m_aIdxModel[2] == -1)
	{// モデルが設定できていない
		OutputDebugStringA("! ! ! モデルの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// モデルのアンロード処理
//========================================================================
void CGrass::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_aIdxModel[0], -1, sizeof m_aIdxModel);
}

//========================================================================
// 草クラスの生成処理
//========================================================================
CGrass* CGrass::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, VERTEX_3D* pVtx)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CGrass* pGrass = nullptr;

	if (pGrass == nullptr)
	{// NULLチェック
		// 草の生成
		pGrass = new CGrass;
	}

	if (pGrass != nullptr)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pGrass->Init(pos, rot, pVtx)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 草の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		return pGrass;
	}

	OutputDebugStringA("! ! ! 草の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 草クラスのコンストラクタ
//========================================================================
CGrass::CGrass()
{
	// 草クラスの値をクリア
	m_pos = DEFAULT_VECTOR3;
	m_rot = DEFAULT_VECTOR3;
	m_fRadius = 0.0f;
	m_col = COLOR_WHITE;
	m_colOld = COLOR_WHITE;
	m_vpGrass.clear();
	m_bMove = true;
}

//========================================================================
// 草クラスのデストラクタ
//========================================================================
CGrass::~CGrass()
{
}

//========================================================================
// 草クラスの初期化処理
//========================================================================
HRESULT CGrass::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, VERTEX_3D* pVtx)
{
	// 草クラスの値を初期化
	m_pos = pos;
	m_rot = rot;
	m_fRadius = RADIUS;
	m_col = DEFAULT_COLOR;
	m_colOld = DEFAULT_COLOR;
	m_bMove = true;

	// マトリックスを計算
	D3DXMATRIX mtxRot, mtxTrans;

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// 生成
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		m_vpGrass.push_back(CLeaf::Create(m_vPosInfo.at(nCntGrass), m_vRotInfo.at(nCntGrass), 
			m_vModelInfo.at(nCntGrass)));
	
		// 高さを計算
		m_vpGrass.at(nCntGrass)->HeightCalc(m_mtxWorld);
		
		// 頂点情報を設定
		m_vpGrass.at(nCntGrass)->SetVertex(m_mtxWorld, pVtx + (nCntGrass * NUM_VTX));
	}

	return S_OK;
}

//========================================================================
// 草クラスの終了処理
//========================================================================
void CGrass::Uninit(void)
{
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		if (m_vpGrass.at(nCnt) != nullptr)
		{// NULLチェック
			delete m_vpGrass.at(nCnt);
			m_vpGrass.at(nCnt) = nullptr;
		}
	}
}

//========================================================================
// 草クラスの更新処理
//========================================================================
void CGrass::Update(void)
{
	m_bUpdate = false;
	m_bMove = false;

	// 更新の可否を設定
	if (CManager::GetCamera()->IsInside(m_pos, m_fRadius) == false ||
		CManager::GetCamera()->GetDistance(m_pos) > CManager::GetFog()->GetEnd() - 300.0f ||
		((CManager::GetStageManager()->GetStage() == CStageManager::STAGE_GOAL ||
			CManager::GetStageManager()->GetStageCamera() == CStageManager::STAGE_GOAL) &&
		CManager::GetGoal()->Collision(m_pos, m_fRadius) == true))
	{// カメラに映っていない/距離が遠い
		return;
	}

	// 上記のどちらでもない
	m_bUpdate = true;

	if (CManager::GetCamera()->GetDistance(m_pos) > 1000.0f)
	{// カメラから遠い
		return;
	}

	// 動いてる
	m_bMove = true;

	// 前回の色を保存
	m_colOld = m_col;

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		// 更新処理
		m_vpGrass.at(nCntGrass)->Update();
	}
}

//========================================================================
// 草クラスの描画処理
//========================================================================
void CGrass::Draw(void)
{
}

//========================================================================
// 色を設定
//========================================================================
void CGrass::SetColor(D3DXCOLOR col)
{
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		m_vpGrass.at(nCnt)->SetColor(col);
	}
}

//========================================================================
// 色を設定
//========================================================================
void CGrass::SetColorWOAlpha(D3DXCOLOR col)
{
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		m_vpGrass.at(nCnt)->SetColorWOAlpha(col);
	}

	m_col = GRASS_COLOR;
}

//========================================================================
// 頂点情報を設定
//========================================================================
void CGrass::SetVertex(VERTEX_3D* pVtx, const bool bAll)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		// 全てを設定するか、葉ごとに設定するか
		m_vpGrass.at(nCntGrass)->SetVertexPos(m_mtxWorld, pVtx + (nCntGrass * NUM_VTX), (bAll) ? true : m_bMove);

		if (m_colOld != m_col)
		{// 色が変わっている
			m_vpGrass.at(nCntGrass)->SetVertexCol(pVtx + (nCntGrass * NUM_VTX));
		}
	}
}

//========================================================================
// 近づいた場合の処理
//========================================================================
void CGrass::Collision(const D3DXVECTOR3 pos, const float fRadius)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		// ローカル変数
		D3DXVECTOR3 rotColl = m_vpGrass.at(nCntGrass)->GetRotColl();		// 現在の向き
		D3DXVECTOR3 rotDest = m_vpGrass.at(nCntGrass)->GetRotColl();		// 目的の向き
		D3DXVECTOR2 dist;			// 距離
		float fDist;				// 距離

		// 距離を計算
		dist.x = m_pos.x - pos.x;
		dist.y = m_pos.z - pos.z;
		fDist = D3DXVec2Length(&dist);

		if (fDist < COLL_DIST + fRadius)
		{// 近い
			D3DXVec2Normalize(&dist, &dist);

			// 向きのオフセットに代入
			rotDest.x = sinf(dist.y) * (((COLL_DIST + fRadius) - fDist) * 0.1f);
			rotDest.z = sinf(-dist.x) * (((COLL_DIST + fRadius) - fDist) * 0.2f);

			if (rotDest.x > D3DX_PI * 0.5f)
			{// 最大値
				rotDest.x = D3DX_PI * 0.5f;
			}
			else if (rotDest.x < -D3DX_PI * 0.5f)
			{// 最小値
				rotDest.x = -D3DX_PI * 0.5f;
			}

			if (rotDest.z > D3DX_PI * 0.5f)
			{// 最大値
				rotDest.z = D3DX_PI * 0.5f;
			}
			else if (rotDest.z < -D3DX_PI * 0.5f)
			{// 最小値
				rotDest.z = -D3DX_PI * 0.5f;
			}

			// X向きを調整
			CObject::CorrectAngle(&rotDest.x, rotDest.x);

			// Z向きを調整
			CObject::CorrectAngle(&rotDest.z, rotDest.z);
		}

		// 向きを設定
		rotColl.x += (rotDest.x - rotColl.x) * 0.01f;
		rotColl.z += (rotDest.z - rotColl.z) * 0.01f;
		m_vpGrass.at(nCntGrass)->SetRotColl(rotColl);
	}
}

//========================================================================
// 高さを計算
//========================================================================
void CGrass::HeightCalc(void)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		m_vpGrass.at(nCntGrass)->HeightCalc(m_mtxWorld);
	}
}

//========================================================================
// 草データを読み込み
//========================================================================
HRESULT CGrass::ReadData(const char* pFilename)
{
	std::fstream file(pFilename);		// ファイル
	std::string line = {};				// テキストを読み込む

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

			if (line.find("GRASSSET") != std::string::npos)
			{// 草を設定
				int nNumGrass = 0;						// 生成する数
				int nIdxModel = -1;						// モデルのインデックス
				D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 初期位置
				D3DXVECTOR3 rot = DEFAULT_VECTOR3;		// 向き

				file >> line;					// 次の文字

				if (line.find("NUM_GRASS") != std::string::npos)
				{// 読み込む数
					file >> line;				// =
					file >> nNumGrass;			// 読み込む数

					file >> line;				// 次の文字

					for (int nCntGrass = 0; nCntGrass < nNumGrass; nCntGrass++)
					{
						if (line.find("GRASS") != std::string::npos)
						{// 草
							file >> line;				// 次の文字
						}

						if (line.find("MODELFILE") != std::string::npos)
						{// モデルのインデックス
							file >> line;				// =
							file >> nIdxModel;			// モデルのインデックス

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
						{// 向き
							file >> line;				// =
							file >> rot.x;				// 向き
							file >> rot.y;				// 向き
							file >> rot.z;				// 向き

							rot.x = (rot.x / 180.0f) * D3DX_PI;
							rot.y = (rot.y / 180.0f) * D3DX_PI;
							rot.z = (rot.z / 180.0f) * D3DX_PI;

							CObject::CorrectAngle(&rot.x, rot.x);
							CObject::CorrectAngle(&rot.y, rot.y);
							CObject::CorrectAngle(&rot.z, rot.z);

							file >> line;				// 次の文字
						}

						if (line.find("END_GRASS") != std::string::npos)
						{// 設定終了
							// データを保存
							m_vModelInfo.push_back(nIdxModel);
							m_vPosInfo.push_back(pos);
							m_vRotInfo.push_back(rot);

							m_nNumGrass++;

							file >> line;				// 次の文字
						}
					}
				}

				if (line.find("END_GRASSSET") != std::string::npos)
				{// 設定終了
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

		return E_FAIL;
	}

	return S_OK;
}