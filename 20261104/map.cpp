//========================================================================
// 
// マップ [ map.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "map.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "texture.h"
#include "debugproc.h"

#include "line.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define FLOW_RADIUS			(0.04f)				// 波紋の半径
#define FLOW_DEPTH			(1.0f)				// 波紋の深さ
#define FLOW_SPEED			(0.3f)				// 波紋の速さ

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CMap::m_aIdxTexture[TYPE_MAX] = {};			// テクスチャのインデックス

//========================================================================
// テクスチャの生成
//========================================================================
HRESULT CMap::Load(const char* pFilename1, const char* pFilename2)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_aIdxTexture[0] = pTexture->Register(pFilename1);
	m_aIdxTexture[1] = pTexture->Register(pFilename2);

	if (m_aIdxTexture[0] == -1 || m_aIdxTexture[1] == -1)
	{// テクスチャが設定できていない
		OutputDebugStringA("! ! ! テクスチャの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// テクスチャの破棄
//========================================================================
void CMap::Unload(void)
{
	// テクスチャのインデックスを削除
	memset(&m_aIdxTexture[0], -1, sizeof m_aIdxTexture);
}

//========================================================================
// マップクラスの生成処理
//========================================================================
CMap* CMap::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CMap* pMap = nullptr;

	if (pMap == nullptr)
	{// NULLチェック
		// マップの生成
		pMap = new CMap;
	}

	if (pMap != nullptr)
	{// NULLチェック
		// テクスチャを設定
		pMap->BindTexture(&m_aIdxTexture[0]);

		// 初期化処理
		if (FAILED(pMap->Init(pos, rot, block, size)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! マップの初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pMap->SetType(TYPE_MESH);

		return pMap;
	}

	OutputDebugStringA("! ! ! マップの生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// マップクラスのコンストラクタ
//========================================================================
CMap::CMap(const int nPriority) : CMeshFieldM(nPriority)
{
	// マップクラスの値をクリア
	m_vnStart.clear();
	m_vfGrow.clear();
	m_vbFinish.clear();
	m_nNumGrow = 0;
}

//========================================================================
// マップクラスのデストラクタ
//========================================================================
CMap::~CMap()
{
}

//========================================================================
// マップクラスの初期化処理
//========================================================================
HRESULT CMap::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
	// 初期化処理
	CMeshFieldM::Init(pos, rot, block, size);

	// マップ読み込み
	ReadData("data\\map.bin");

	// 値を初期化
	m_vnStart.clear();
	m_vfGrow.clear();
	m_vbFinish.clear();
	m_nNumGrow = 0;

	return S_OK;
}

//========================================================================
// マップクラスの終了処理
//========================================================================
void CMap::Uninit(void)
{
	// 終了処理
	CMeshFieldM::Uninit();
}

//========================================================================
// マップクラスの更新処理
//========================================================================
void CMap::Update(void)
{
	// 波紋
	Grow();
}

//========================================================================
// マップクラスの描画処理
//========================================================================
void CMap::Draw(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// テクスチャステージステート0の設定
	pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);

	// テクスチャステージステート1の設定
	pDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_BLENDCURRENTALPHA);
	pDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	pDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
	pDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	pDevice->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TFACTOR);

	// 描画処理
	CMeshFieldM::Draw();

	// テクスチャステージステートの設定
	pDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);

	// テクスチャステージステートの設定
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
}

//========================================================================
// 波紋のスタート位置を設定する
//========================================================================
void CMap::SetStartGrow(const int nIdx)
{
	// 設定されていない値なら設定する
	for (int nCnt = 0; nCnt < m_nNumGrow; nCnt++)
	{
		if (m_vnStart.at(nCnt) == nIdx)
		{// すでに使われている
			return;
		}
	}

	// 初期値を設定
	m_vnStart.push_back(nIdx);
	m_vfGrow.push_back(0.0f);
	m_vbFinish.push_back(false);

	m_nNumGrow++;
}

//========================================================================
// 波紋処理
//========================================================================
void CMap::Grow(void)
{
	if (m_nNumGrow <= 0)
	{// 波紋が立ってない
		return;
	}

	// 最も遠い頂点
	float* pLongest = new float[m_nNumGrow];
	int* pLongestLeaf = new int[m_nNumGrow];

	// 初期化
	for (int nCntStart = 0; nCntStart < m_nNumGrow; nCntStart++)
	{
		pLongest[nCntStart] = 0.0f;
		pLongestLeaf[nCntStart] = -1;
	}

	VERTEX_3D_MULTI* pVtx;					// 頂点情報へのポインタ

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	GetVtxBuff()->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntVtx = 0; nCntVtx < GetNumVtx(); nCntVtx++)
	{
		// 現在位置
		D3DXVECTOR3 posVtx = pVtx[nCntVtx].pos;
		D3DXCOLOR colVtx = pVtx[nCntVtx].col;
		D3DXVECTOR3 rotDest = DEFAULT_VECTOR3;

		D3DXVECTOR2 dist;		// 距離
		D3DXVECTOR2 distNor = DEFAULT_VECTOR2;
		float fAverage = 0.0f;

		for (int nCntStart = 0; nCntStart < m_nNumGrow; nCntStart++)
		{
			// 距離の計算
			dist.x = posVtx.x - pVtx[m_vnStart.at(nCntStart)].pos.x;
			dist.y = posVtx.z - pVtx[m_vnStart.at(nCntStart)].pos.z;
			float fLength = D3DXVec2Length(&dist);

			if (fLength > 120.0f)
			{// 遠すぎる
				continue;
			}

			if (pLongest[nCntStart] < fLength)
			{// 最も遠い距離を更新
				pLongest[nCntStart] = fLength;
				pLongestLeaf[nCntStart] = nCntVtx;
			}

			// 距離に応じた波紋の深さ
			float fFlowCorrect = (m_vfGrow.at(nCntStart) - (FLOW_RADIUS * fLength));

			if (fFlowCorrect < 0.0f)
			{// 下限
				fFlowCorrect = 0.0f;
			}

			if (fFlowCorrect >= D3DX_PI)
			{// 一周分
				fFlowCorrect = D3DX_PI;

				if (pLongestLeaf[nCntStart] == nCntVtx)
				{// 最も遠い頂点が一周した
					m_vbFinish.at(nCntStart) = true;
				}
			}

			fAverage += fFlowCorrect;		// 平均を取るために加算
		}

		// 変更値を計算
		float fChange = cosf(fAverage / (float)m_nNumGrow) * FLOW_DEPTH;

		// 値を調整
		fChange -= 1.0f;
		fChange *= 0.5f;

		// 透明度を変更
		colVtx.a += fChange;

		// 色を設定
		pVtx[nCntVtx].col = colVtx;
	}

	// 頂点バッファをアンロックする
	GetVtxBuff()->Unlock();

	for (int nCntStart = 0; nCntStart < m_nNumGrow; nCntStart++)
	{
		m_vfGrow.at(nCntStart) += FLOW_SPEED;
	}

	if (pLongest != nullptr)
	{// NULLチェック
		delete[] pLongest;
		pLongest = nullptr;
	}

	if (pLongestLeaf != nullptr)
	{// NULLチェック
		delete[] pLongestLeaf;
		pLongestLeaf = nullptr;
	}

	for (int nCntStart = 0; nCntStart < m_nNumGrow; nCntStart++)
	{
		if (m_vbFinish.at(nCntStart) == true)
		{// 終了している場合
			m_vnStart.erase(m_vnStart.begin() + nCntStart);
			m_vfGrow.erase(m_vfGrow.begin() + nCntStart);
			m_vbFinish.erase(m_vbFinish.begin() + nCntStart);

			m_nNumGrow--;

			// はじめからもう一度確認
			nCntStart = 0;
		}
	}
}