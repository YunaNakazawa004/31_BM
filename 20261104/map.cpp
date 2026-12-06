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
int CMap::m_aIdxTexture[2] = {};			// テクスチャのインデックス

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
	m_type = 0;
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

	// 値を初期化
	m_type = 0;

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
}

//========================================================================
// マップクラスの描画処理
//========================================================================
void CMap::Draw(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	if (m_type == TYPE_ALPHA)
	{// 透明度基準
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
	}
	else if (m_type == TYPE_ADD)
	{// 加算合成
		// テクスチャステージステート0の設定
		pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

		// テクスチャステージステート1の設定
		pDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		pDevice->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		pDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
	}

	// 描画処理
	CMeshFieldM::Draw();

	// テクスチャステージステートの設定
	pDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);

	if (m_type == TYPE_ALPHA)
	{// 透明度基準
		// テクスチャステージステートの設定
		pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
	}
}