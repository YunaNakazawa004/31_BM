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

#include <iostream>
#include <fstream>
#include <string>

//************************************************************************
// マクロ定義
//************************************************************************
#define RADIUS				(40.0f)				// 半径
#define SHAKE_SPEED			(0.02f)				// 揺れるスピード
#define SHAKE_VALUE			(0.003f)			// どれくらい揺れるか

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CGrass::m_aIdxModel[NUM_GRASS] = {};		// 草モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CGrass::Load(void)
{
	// ローカル変数宣言
	CXModel* pXModel = CManager::GetXModel();			// モデル管理へのポインタ

	// テクスチャの設定
	m_aIdxModel[0] = pXModel->Register("data\\MODEL\\grass_S.x");
	m_aIdxModel[1] = pXModel->Register("data\\MODEL\\grass_M.x");
	m_aIdxModel[2] = pXModel->Register("data\\MODEL\\grass_L.x");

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
CGrass* CGrass::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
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
		if (FAILED(pGrass->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 草の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// オブジェクトの種類を設定
		pGrass->SetType(TYPE_GRASS);

		return pGrass;
	}

	OutputDebugStringA("! ! ! 草の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 草クラスのコンストラクタ
//========================================================================
CGrass::CGrass(const int nPriority) :CObject(nPriority)
{
	// 草クラスの値をクリア
	m_pos = DEFAULT_VECTOR3;
	m_rot = DEFAULT_VECTOR3;
	m_fRadius = 0.0f;
	m_col = COLOR_WHITE;
	m_vpGrass.clear();
	m_nNumGrass = 0;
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
HRESULT CGrass::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 草クラスの値を初期化
	m_pos = pos;
	m_rot = rot;
	m_fRadius = RADIUS;
	m_col = DEFAULT_COLOR;
	
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		m_vpGrass.at(nCnt)->pGrass = nullptr;
		m_vpGrass.at(nCnt)->vVtxPos.clear();
		m_vpGrass.at(nCnt)->vVtxCol.clear();
		m_vpGrass.at(nCnt)->nNumVtx = 0;
		m_vpGrass.at(nCnt)->fShake = 0.0f;
		m_vpGrass.at(nCnt)->rotShake = DEFAULT_VECTOR3;
		m_vpGrass.at(nCnt)->rotColl = DEFAULT_VECTOR3;
	}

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

	// ファイルから草を読み込み
	SetData("data\\grass.txt");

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

	// 自分自身を破棄
	CObject::Release();
}

//========================================================================
// 草クラスの更新処理
//========================================================================
void CGrass::Update(void)
{
	// 更新の可否を設定
	if (CManager::GetCamera()->IsInside(m_pos, m_fRadius) == false ||
		CManager::GetCamera()->GetDistance(m_pos) > CManager::GetFog()->GetEnd())
	{// カメラに映っていない/距離が遠い
		SetUpdate(false);

		return;
	}

	// 上記のどちらでもない
	SetUpdate(true);

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		if (CManager::GetCamera()->GetDistance(m_pos) > 1000.0f)
		{// カメラから遠い
			continue;
		}

		// ローカル変数
		D3DXVECTOR3 rot = m_vpGrass.at(nCntGrass)->pGrass->GetRotation();
		rot -= m_vpGrass.at(nCntGrass)->rotShake + m_vpGrass.at(nCntGrass)->rotColl;

		// ゆらゆら
		m_vpGrass.at(nCntGrass)->fShake += SHAKE_SPEED;
		m_vpGrass.at(nCntGrass)->rotShake.x += sinf(m_vpGrass.at(nCntGrass)->fShake) * SHAKE_VALUE;
		m_vpGrass.at(nCntGrass)->rotShake.z += cosf(m_vpGrass.at(nCntGrass)->fShake) * SHAKE_VALUE;

		// 向きを設定
		m_vpGrass.at(nCntGrass)->pGrass->SetRotation(rot + m_vpGrass.at(nCntGrass)->rotShake + m_vpGrass.at(nCntGrass)->rotColl);
	}
}

//========================================================================
// 草クラスの描画処理
//========================================================================
void CGrass::Draw(void)
{
	D3DXMATRIX mtxRot, mtxTrans;

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		// 色を設定する
		m_vpGrass.at(nCntGrass)->pGrass->SetVtxColor(&m_vpGrass.at(nCntGrass)->vVtxCol);

		// 描画処理
		m_vpGrass.at(nCntGrass)->pGrass->Draw();
	}
}

//========================================================================
// 色を設定
//========================================================================
void CGrass::SetColor(D3DXCOLOR col)
{
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		for (int nCntVtx = 0; nCntVtx < m_vpGrass.at(nCnt)->nNumVtx; nCntVtx++)
		{
			m_vpGrass.at(nCnt)->vVtxCol.at(nCntVtx) = col;
		}
	}
}

//========================================================================
// 色を設定
//========================================================================
void CGrass::SetColorWOAlpha(D3DXCOLOR col)
{
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		for (int nCntVtx = 0; nCntVtx < m_vpGrass.at(nCnt)->nNumVtx; nCntVtx++)
		{
			m_vpGrass.at(nCnt)->vVtxCol.at(nCntVtx).r = col.r;
			m_vpGrass.at(nCnt)->vVtxCol.at(nCntVtx).g = col.g;
			m_vpGrass.at(nCnt)->vVtxCol.at(nCntVtx).b = col.b;
		}
	}

	m_col = GRASS_COLOR;
}

//========================================================================
// 色を設定
//========================================================================
void CGrass::SetColorGrass(const int nIdxGrass, D3DXCOLOR col)
{
	if (nIdxGrass < 0 || nIdxGrass > m_nNumGrass)
	{// 範囲外
		return;
	}

	for (int nCnt = 0; nCnt < m_vpGrass.at(nCnt)->nNumVtx; nCnt++)
	{
		// 色を保存
		m_vpGrass.at(nIdxGrass)->vVtxCol.at(nCnt) = col;
	}
}

//========================================================================
// 色を設定
//========================================================================
void CGrass::SetColorVtx(const int nIdxVtx, D3DXCOLOR col)
{
	for (int nCnt = 0; nCnt < m_nNumGrass; nCnt++)
	{
		if (nIdxVtx < 0 || nIdxVtx > m_vpGrass.at(nCnt)->nNumVtx)
		{// 範囲外
			continue;
		}

		// 色を保存
		m_vpGrass.at(nCnt)->vVtxCol.at(nIdxVtx) = col;
	}
}

//========================================================================
// 更新の可否を設定
//========================================================================
void CGrass::SetUpdate(const bool bUpdate)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		m_vpGrass.at(nCntGrass)->pGrass->SetUpdate(bUpdate);
	}

	CObject::SetUpdate(bUpdate);
}

//========================================================================
// 近づいた場合の処理
//========================================================================
void CGrass::Collision(const D3DXVECTOR3 pos)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		// ローカル変数
		D3DXVECTOR3 rotDest;		// 目的の向き
		D3DXVECTOR2 dist;			// 距離
		float fDist;				// 距離

		// 向き
		D3DXVECTOR3 rot = m_vpGrass.at(nCntGrass)->pGrass->GetRotation();
		rot -= m_vpGrass.at(nCntGrass)->rotShake + m_vpGrass.at(nCntGrass)->rotColl;

		// 距離を計算
		dist.x = m_vpGrass.at(nCntGrass)->pGrass->GetPosition().x - pos.x;
		dist.y = m_vpGrass.at(nCntGrass)->pGrass->GetPosition().z - pos.z;
		fDist = D3DXVec2Length(&dist);

		if (fDist < m_fRadius * 2.0f)
		{// 距離が近い
			D3DXVec2Normalize(&dist, &dist);

			// 向きのオフセットに代入
			rotDest.z = sinf(dist.x) * cosf(rot.y + D3DX_PI) * (((m_fRadius * 2.0f) - fDist) * 0.05f);
		}
		else
		{// 近くなくなった
			rotDest.z = 0.0f;
		}

		// Z向きを調整
		CObject::CorrectAngle(&rotDest.z, rotDest.z);

		m_vpGrass.at(nCntGrass)->rotColl.z += (rotDest.z - m_vpGrass.at(nCntGrass)->rotColl.z) * 0.1f;

		// Z向きを調整
		CObject::CorrectAngle(&m_vpGrass.at(nCntGrass)->rotColl.z, m_vpGrass.at(nCntGrass)->rotColl.z);

		// 向きを設定
		m_vpGrass.at(nCntGrass)->pGrass->SetRotation(rot + m_vpGrass.at(nCntGrass)->rotShake + m_vpGrass.at(nCntGrass)->rotColl);
	}
}

//========================================================================
// 草データを読み込み
//========================================================================
HRESULT CGrass::SetData(const char* pFilename)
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

							file >> line;				// 次の文字
						}

						if (line.find("END_GRASS") != std::string::npos)
						{// 設定終了
							Grass* pGrass = new Grass;

							// 生成
							m_vpGrass.push_back(pGrass);
							m_vpGrass.at(m_nNumGrass)->pGrass = CObjectX::Create(pos, rot,
								CObject::TYPE_GRASS, nIdxModel, 3);

							// 親を設定
							m_vpGrass.at(m_nNumGrass)->pGrass->SetParent(this);

							// 位置を調整
							m_vpGrass.at(m_nNumGrass)->pGrass->HeightCalc();

							// 頂点データを取得
							m_vpGrass.at(m_nNumGrass)->pGrass->GetVtx(&m_vpGrass.at(m_nNumGrass)->vVtxPos, &m_vpGrass.at(m_nNumGrass)->vVtxCol, &m_vpGrass.at(m_nNumGrass)->nNumVtx);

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

			if (line.find("COLORSET") != std::string::npos)
			{// 色を設定
				int nNumColor = 0;		// 設定する数
				int nIdx = -1;			// 頂点番号
				D3DXCOLOR col;			// 設定する色

				file >> line;					// 次の文字

				if (line.find("NUM_COLOR") != std::string::npos)
				{// 設定する数
					file >> line;				// =
					file >> nNumColor;			// 読み込む数

					file >> line;				// 次の文字

					if (line.find("DEFAULT") != std::string::npos)
					{// 既定の色
						file >> line;				// =
						file >> col.r;				// 色
						file >> col.g;				// 色
						file >> col.b;				// 色
						file >> col.a;				// 色

						// 色を適用
						SetColor(col);

						file >> line;				// 次の文字
					}

					for (int nCntGrass = 0; nCntGrass < nNumColor; nCntGrass++)
					{
						if (line.find("COLOR") != std::string::npos)
						{// 草
							file >> line;				// 次の文字
						}

						if (line.find("INDEX") != std::string::npos)
						{// 頂点番号
							file >> line;				// =
							file >> nIdx;				// 頂点番号

							file >> line;				// 次の文字
						}

						if (line.find("COL") != std::string::npos)
						{// 色
							file >> line;				// =
							file >> col.r;				// 色
							file >> col.g;				// 色
							file >> col.b;				// 色
							file >> col.a;				// 色

							file >> line;				// 次の文字
						}

						if (line.find("END_COLOR") != std::string::npos)
						{// 設定終了
							// 色を適用
							SetColorVtx(nIdx, col);

							file >> line;				// 次の文字
						}
					}
				}

				if (line.find("END_COLORSET") != std::string::npos)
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