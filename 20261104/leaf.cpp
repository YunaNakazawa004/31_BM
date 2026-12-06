//========================================================================
// 
// 葉 [ leaf.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "leaf.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "texture.h"
#include "debugproc.h"
#include "Xmodel.h"

#include "line.h"
#include "object.h"
#include "map.h"

#include <iostream>
#include <fstream>
#include <string>

//************************************************************************
// マクロ定義
//************************************************************************
#define SHAKE_SPEED			(0.08f)				// 揺れるスピード
#define SHAKE_VALUE			(0.006f)			// どれくらい揺れるか

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
std::vector<int> CLeaf::m_vIdxInfo;					// 色情報の頂点番号
D3DXCOLOR CLeaf::m_DefColInfo = COLOR_WHITE;		// 既定の色情報
std::vector<D3DXCOLOR> CLeaf::m_vColInfo;			// 各頂点の色情報
const D3DXVECTOR3 CLeaf::m_aDefPos[NUM_VTX] = {		// 既定の頂点位置
	{D3DXVECTOR3(0.0f, 5.0f, 0.0f) },
	{D3DXVECTOR3(1.0f, 0.0f, 0.0f) },
	{D3DXVECTOR3(-1.0f, 0.0f, 0.0f) },
};

//========================================================================
// 葉クラスの生成処理
//========================================================================
CLeaf* CLeaf::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return NULL;
	}
#endif

	CLeaf* pLeaf = NULL;

	if (pLeaf == NULL)
	{// NULLチェック
		// 葉の生成
		pLeaf = new CLeaf;
	}

	if (pLeaf != NULL)
	{// NULLチェック
		// 葉ファイル設定
		pLeaf->BindModel(nIdxModel);

		// 初期化処理
		if (FAILED(pLeaf->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 葉の初期化に失敗しました ! ! !\n");

			return NULL;
		}

		return pLeaf;
	}

	OutputDebugStringA("! ! ! 葉の生成に失敗しました ! ! !\n");

	return NULL;
}

//========================================================================
// 葉クラスのコンストラクタ
//========================================================================
CLeaf::CLeaf()
{
	// 葉クラスの値をクリア
	m_nIdxModel = -1;
	memset(&m_aTexture[0], -1, sizeof m_aTexture);
	m_pos = DEFAULT_VECTOR3;
	m_rot = DEFAULT_VECTOR3;
	m_rotShake = DEFAULT_VECTOR3;
	m_rotColl = DEFAULT_VECTOR3;
	m_scale = DEFAULT_VECTOR3;
	m_bDisp = true;
	memset(&m_aVtx[0], 0, sizeof m_aVtx);
	m_vVtxPos.clear();
	m_vVtxCol.clear();
	m_nNumVtx = 0;
	m_fShake = 0.0f;
}

//========================================================================
// 葉クラスのデストラクタ
//========================================================================
CLeaf::~CLeaf()
{
}

//========================================================================
// 葉クラスの初期化処理
//========================================================================
HRESULT CLeaf::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// ローカル変数宣言
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ
	CXModel* pXModel = CManager::GetXModel();				// モデルへのポインタ

	// 初期化処理
	m_pos = pos;
	m_rot = rot;
	m_scale = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
	m_rotShake = DEFAULT_VECTOR3;
	m_rotColl = DEFAULT_VECTOR3;
	m_vVtxPos.clear();
	m_vVtxCol.clear();
	m_fShake = 0.0f;
	m_nNumVtx = NUM_VTX;

	// 頂点を設定
	for (int nCntVtx = 0; nCntVtx < NUM_VTX; nCntVtx++)
	{
		// サイズを考慮した頂点位置
		D3DXVECTOR3 posSize = m_aDefPos[nCntVtx] * (float)(m_nIdxModel + 1);

		m_aVtx[nCntVtx].pos = posSize;
		m_aVtx[nCntVtx].nor = D3DXVECTOR3(0.0f, 0.0f, -1.0f);
		m_aVtx[nCntVtx].col = COLOR_WHITE;
	}

	// テクスチャ座標
	m_aVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
	m_aVtx[1].tex = D3DXVECTOR2(0.0f, 1.0f);
	m_aVtx[2].tex = D3DXVECTOR2(1.0f, 1.0f);

	// 色の設定
	for (int nCntVtx = 0; nCntVtx < NUM_VTX; nCntVtx++)
	{
		SetColor(m_DefColInfo);
	}

	// 変更のある頂点に色を設定
	for (int nCntCol = 0; nCntCol < (int)m_vColInfo.size(); nCntCol++)
	{
		SetColor(m_vIdxInfo.at(nCntCol), m_vColInfo.at(nCntCol));
	}

	return S_OK;
}

//========================================================================
// 葉クラスの終了処理
//========================================================================
void CLeaf::Uninit(void)
{
}

//========================================================================
// 葉クラスの更新処理
//========================================================================
void CLeaf::Update(void)
{
	// ゆらゆら
	m_fShake += SHAKE_SPEED;
	m_rotShake.x += sinf(m_fShake) * SHAKE_VALUE;
	//m_rotShake.z += sinf(m_fShake) * SHAKE_VALUE;

	// 当たり判定を元に戻す
	m_rotColl.x += (0.0f - m_rotColl.x) * 0.05f;
	m_rotColl.z += (0.0f - m_rotColl.z) * 0.05f;
}

//========================================================================
// 葉クラスの描画処理
//========================================================================
void CLeaf::Draw(D3DXMATRIX mtxParent)
{
	if (m_bDisp == false)
	{// 表示しない場合
		return;
	}
}

//========================================================================
// マトリックスを計算
//========================================================================
D3DXMATRIX CLeaf::MatrixCalc(D3DXMATRIX mtxParent)
{
	D3DXMATRIX mtxRot, mtxTrans, mtxScale;					// 計算用マトリックス
	D3DXVECTOR3 rot = m_rot + m_rotShake + m_rotColl;

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// スケールを反映
	D3DXMatrixScaling(&mtxScale, m_scale.x, m_scale.y, m_scale.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxScale);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, rot.y, rot.x, rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// 算出した「パーツのワールドマトリックス」と「親のマトリックス」をかけ合わせる
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxParent);

	return m_mtxWorld;
}

//========================================================================
// 位置設定
//========================================================================
void CLeaf::SetPosition(const D3DXVECTOR3 pos)
{
	// 位置を変更
	m_pos = pos;
}

//========================================================================
// スケール設定
//========================================================================
void CLeaf::SetScale(const D3DXVECTOR3 scale)
{
	// スケールを変更
	m_scale = scale;
}

//========================================================================
// 角度設定
//========================================================================
void CLeaf::SetRotation(const D3DXVECTOR3 rot)
{
	// 向きを変更
	m_rot = rot;

	// X向きを調整
	CObject::CorrectAngle(&m_rot.x, m_rot.x);

	// Y向きを調整
	CObject::CorrectAngle(&m_rot.y, m_rot.y);

	// Z向きを調整
	CObject::CorrectAngle(&m_rot.z, m_rot.z);
}

//========================================================================
// 角度設定
//========================================================================
void CLeaf::SetRotColl(const D3DXVECTOR3 rotColl)
{
	// 向きを変更
	m_rotColl = rotColl;

	// X向きを調整
	CObject::CorrectAngle(&m_rotColl.x, m_rotColl.x);

	// Y向きを調整
	CObject::CorrectAngle(&m_rotColl.y, m_rotColl.y);

	// Z向きを調整
	CObject::CorrectAngle(&m_rotColl.z, m_rotColl.z);
}

//========================================================================
// 頂点カラー設定
//========================================================================
void CLeaf::SetColor(const D3DXCOLOR col)
{
	for (int nCntVtx = 0; nCntVtx < m_nNumVtx; nCntVtx++)
	{
		m_aVtx[nCntVtx].col = col;
	}
}

//========================================================================
// 頂点カラー設定
//========================================================================
void CLeaf::SetColor(const int nIdx, const D3DXCOLOR col)
{
	if (nIdx < 0 || nIdx >= m_nNumVtx)
	{// 範囲外
		return;
	}

	m_aVtx[nIdx].col = col;
}

//========================================================================
// 頂点カラー設定
//========================================================================
void CLeaf::SetColorWOAlpha(const D3DXCOLOR col)
{
	for (int nCntVtx = 0; nCntVtx < m_nNumVtx; nCntVtx++)
	{
		D3DXCOLOR colX = m_aVtx[nCntVtx].col;

		colX.r = col.r;
		colX.g = col.g;
		colX.b = col.b;

		m_aVtx[nCntVtx].col = colX;
	}
}

//========================================================================
// 高さを計算
//========================================================================
void CLeaf::HeightCalc(D3DXMATRIX mtxParent)
{
	// 位置を調整
	float fHeight = 0.0f;		// 地面の高さ
	D3DXVECTOR2 polygonIdx = { -1.0f,-1.0f };		// ポリゴン番号
	D3DXVECTOR3 pos = m_pos;		// ワールド座標

	// ワールド座標に変換
	D3DXVec3TransformCoord(&pos, &m_pos, &mtxParent);

	// ポリゴン番号を取得
	polygonIdx = CManager::GetMap()->GetPolygonIdx(pos);

	// 地面の高さを取得
	fHeight = CManager::GetMap()->GetHeight(pos, polygonIdx);

	// 座標を設定
	m_pos.y = fHeight;
}

//========================================================================
// 頂点データを設定
//========================================================================
void CLeaf::SetVertex(D3DXMATRIX mtxParent, VERTEX_3D* pVtx)
{
	// マトリックスを計算
	D3DXMATRIX mtxWorld = MatrixCalc(mtxParent);

	for (int nCntVtx = 0; nCntVtx < NUM_VTX; nCntVtx++)
	{
		// 位置を計算
		D3DXVECTOR3 pos;
		D3DXVec3TransformCoord(&pos, &m_aVtx[nCntVtx].pos, &mtxWorld);

		// 頂点情報を設定
		pVtx->pos = pos;
		pVtx->nor = m_aVtx[nCntVtx].nor;
		pVtx->col = m_aVtx[nCntVtx].col;
		pVtx->tex = m_aVtx[nCntVtx].tex;

		pVtx++;
	}
}

//========================================================================
// 頂点データを設定
//========================================================================
void CLeaf::SetVertexPos(D3DXMATRIX mtxParent, VERTEX_3D* pVtx)
{
	// マトリックスを計算
	D3DXMATRIX mtxWorld = MatrixCalc(mtxParent);

	for (int nCntVtx = 0; nCntVtx < NUM_VTX; nCntVtx++)
	{
		// 位置を計算
		D3DXVECTOR3 pos;
		D3DXVec3TransformCoord(&pos, &m_aVtx[nCntVtx].pos, &mtxWorld);

		// 頂点情報を設定
		pVtx->pos = pos;

		pVtx++;
	}
}

//========================================================================
// 頂点データを設定
//========================================================================
void CLeaf::SetVertexCol(VERTEX_3D* pVtx)
{
	for (int nCntVtx = 0; nCntVtx < NUM_VTX; nCntVtx++)
	{
		// 色を設定
		pVtx->col = m_aVtx[nCntVtx].col;

		pVtx++;
	}
}

//========================================================================
// 頂点データ上の頂点カラーの位置を取得
//========================================================================
int CLeaf::GetColorOff(void)
{
	// ローカル変数
	CXModel* pXModel = CManager::GetXModel();				// モデルへのポインタ
	D3DVERTEXELEMENT9 decl[MAX_FVF_DECL_SIZE];
	pXModel->GetMesh(m_nIdxModel)->GetDeclaration(decl);	// メッシュの頂点宣言を取得
	int nColorOff = -1;

	for (int nCnt = 0; decl[nCnt].Stream != 0xFF; nCnt++)
	{
		if (decl[nCnt].Usage == D3DDECLUSAGE_COLOR && decl[nCnt].UsageIndex == 0)
		{// 色情報を見つけた
			nColorOff = decl[nCnt].Offset;

			break;
		}
	}

	return nColorOff;
}

//========================================================================
// 頂点座標を取得
//========================================================================
HRESULT CLeaf::GetVtx(void)
{
	// ローカル変数
	CXModel* pXModel = CManager::GetXModel();				// モデルへのポインタ
	int nNumVtx = pXModel->GetMesh(m_nIdxModel)->GetNumVertices();			// 頂点数
	int nStride = pXModel->GetMesh(m_nIdxModel)->GetNumBytesPerVertex();	// 頂点ごとのバイト数
	int nColorOff = GetColorOff();		// 頂点カラーの先頭からのバイト数

	// 頂点数を代入
	m_nNumVtx = nNumVtx;

	// 頂点バッファをロック
	BYTE* pVtx = nullptr;

	if (FAILED(pXModel->GetMesh(m_nIdxModel)->LockVertexBuffer(D3DLOCK_READONLY, (void**)&pVtx)))
	{// 失敗した場合
		return E_FAIL;
	}

	for (int nCntVtx = 0; nCntVtx < nNumVtx; nCntVtx++)
	{
		// 通常の場合、頂点データの先頭12バイトが座標を表す
		D3DXVECTOR3* pPos = (D3DXVECTOR3*)(pVtx + (nCntVtx * nStride));
		D3DCOLOR Col = (D3DCOLOR)(pVtx + (nCntVtx * nStride) + nColorOff);
		D3DXCOLOR colX(Col);

		// 頂点座標
		m_vVtxPos.push_back(*pPos);

		// 頂点カラー
		m_vVtxCol.push_back(colX);
	}

	// 頂点バッファをアンロック
	pXModel->GetMesh(m_nIdxModel)->UnlockVertexBuffer();

	return S_OK;
}

//========================================================================
// 頂点カラー設定
//========================================================================
void CLeaf::SetVtxColor(void)
{
	// ローカル変数
	CXModel* pXModel = CManager::GetXModel();				// モデルへのポインタ
	int nNumVtx = pXModel->GetMesh(m_nIdxModel)->GetNumVertices();			// 頂点数
	int nStride = pXModel->GetMesh(m_nIdxModel)->GetNumBytesPerVertex();	// 頂点ごとのバイト数
	int nColorOff = GetColorOff();		// 頂点カラーの先頭からのバイト数

	// 頂点バッファをロック
	BYTE* pVtx = nullptr;

	pXModel->GetMesh(m_nIdxModel)->LockVertexBuffer(0, (void**)&pVtx);

	for (int nCntVtx = 0; nCntVtx < nNumVtx; nCntVtx++)
	{
		// 頂点カラーの位置を取得
		D3DCOLOR* pCol = (D3DCOLOR*)(pVtx + (nCntVtx * nStride) + nColorOff);

		*pCol = (D3DXCOLOR)m_vVtxCol.at(nCntVtx);
	}

	// 頂点バッファをアンロック
	pXModel->GetMesh(m_nIdxModel)->UnlockVertexBuffer();
}

//========================================================================
// データを読み込む
//========================================================================
HRESULT CLeaf::ReadData(const char* pFilename)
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

						// 色を保存
						m_DefColInfo = col;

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
							// 色を保存
							m_vIdxInfo.push_back(nIdx);
							m_vColInfo.push_back(col);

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