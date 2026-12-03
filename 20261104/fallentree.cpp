//========================================================================
// 
// 倒木 [ fallentree.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "fallentree.h"

#include "renderer.h"
#include "MTrenderer.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "texture.h"
#include "XModel.h"
#include "debugproc.h"

#include "shadowSt.h"
#include "map_object.h"
#include "light.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CFallenTree::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CFallenTree::Load(const char* pFilename)
{
	// ローカル変数宣言
	CXModel* pXModel = CManager::GetXModel();			// モデル管理へのポインタ

	// テクスチャの設定
	m_nIdxModel = pXModel->Register(pFilename);

	if (m_nIdxModel == -1)
	{// モデルが設定できていない
		OutputDebugStringA("! ! ! モデルの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// モデルのアンロード処理
//========================================================================
void CFallenTree::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// 倒木クラスの生成処理
//========================================================================
CFallenTree* CFallenTree::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CFallenTree* pFallenTree = nullptr;

	if (pFallenTree == nullptr)
	{// NULLチェック
		// 倒木の生成
		pFallenTree = new CFallenTree;
	}

	if (pFallenTree != nullptr)
	{// NULLチェック
		// モデルファイル設定
		m_nIdxModel = nIdxModel;
		pFallenTree->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pFallenTree->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 倒木の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pFallenTree->SetType(TYPE_MAPOBJECT);

		return pFallenTree;
	}

	OutputDebugStringA("! ! ! 倒木の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 倒木クラスのコンストラクタ
//========================================================================
CFallenTree::CFallenTree(const int nPriority) :CObjectX(nPriority)
{
	// 倒木クラスの値をクリア
	m_vVtxPos.clear();
	m_vnVtx.clear();
	m_nNumVtx = 0;
	m_pShadowSt = nullptr;
	m_nCounter = 0;
}

//========================================================================
// 倒木クラスのデストラクタ
//========================================================================
CFallenTree::~CFallenTree()
{
}

//========================================================================
// 倒木クラスの初期化処理
//========================================================================
HRESULT CFallenTree::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 倒木の初期化
	m_nCounter = 0;

	// 頂点座標を取得
	GetVtx(&m_vVtxPos, nullptr, nullptr);

	// 影に使う頂点を設定
	m_vnVtx.push_back(20);
	m_vnVtx.push_back(21);
	m_vnVtx.push_back(46);
	m_vnVtx.push_back(64);
	m_vnVtx.push_back(82);
	m_vnVtx.push_back(100);
	m_vnVtx.push_back(102);
	m_vnVtx.push_back(104);
	m_vnVtx.push_back(106);
	m_vnVtx.push_back(111);
	m_vnVtx.push_back(72);
	m_vnVtx.push_back(54);
	m_vnVtx.push_back(36);
	m_vnVtx.push_back(2);
	m_vnVtx.push_back(1);
	m_vnVtx.push_back(0);
	m_vnVtx.push_back(28);
	m_vnVtx.push_back(24);
	m_vnVtx.push_back(20);

	m_nNumVtx = 19;

	// ステンシルシャドウを生成
	if (m_pShadowSt == nullptr)
	{// NULLチェック
		// 影を生成
		m_pShadowSt = CShadowSt::Create(DEFAULT_VECTOR3, 1);

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			m_pShadowSt->CreateCylinder(pos, D3DXVECTOR2((float)m_nNumVtx - 1.0f, 1.0f));
		}
	}

	return S_OK;
}

//========================================================================
// 倒木クラスの終了処理
//========================================================================
void CFallenTree::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 倒木クラスの更新処理
//========================================================================
void CFallenTree::Update(void)
{
	m_pShadowSt->SetRotation(GetRotation());

	// 影の更新
	UpdateShadow();
}

//========================================================================
// 倒木クラスの描画処理
//========================================================================
void CFallenTree::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}

//========================================================================
// 影の更新
//========================================================================
void CFallenTree::UpdateShadow(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	CXModel* pXModel = CManager::GetXModel();				// モデルへのポインタ
	CLight* pLight = CManager::GetLight();					// ライトの取得
	D3DLIGHT9 light;				// ライト情報
	D3DXVECTOR3 vecLight;			// ライトのベクトル
	D3DXVECTOR3 rotShadow;			// 影の向き

	// ライトの位置を設定
	pDevice->GetLight(0, &light);
	vecLight.x = light.Direction.x;
	vecLight.y = light.Direction.y;
	vecLight.z = light.Direction.z;
	D3DXVec3Normalize(&vecLight, &vecLight);

	// 自分の向きを合成
	rotShadow.x = pLight->GetRotV();
	rotShadow.y = pLight->GetRotH() - GetRotation().y;
	rotShadow.z = 0.0f;

	// ライトの向きを補正
	vecLight.x = sinf(rotShadow.y) * sinf((D3DX_PI * 0.5f) - rotShadow.x);
	vecLight.y = cosf((D3DX_PI * 0.5f) - rotShadow.x);
	vecLight.z = cosf(rotShadow.y) * sinf((D3DX_PI * 0.5f) - rotShadow.x);
	D3DXVec3Normalize(&vecLight, &vecLight);		// ベクトルを正規化する

	for (int nCntShadowVtx = 0; nCntShadowVtx < m_pShadowSt->GetVtxNum(); nCntShadowVtx++)
	{
		int nIdx = m_vnVtx.at(nCntShadowVtx % m_nNumVtx);

		if (nIdx < 0 || nIdx >= (int)pXModel->GetMesh(m_nIdxModel)->GetNumVertices())
		{// 範囲外の数値
			continue;
		}

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			D3DXVECTOR3 pos = m_vVtxPos.at(nIdx);

			if (nCntShadowVtx / m_nNumVtx == 1)
			{// 下側の頂点の設定
				pos.x += vecLight.x * 1000.0f;
				pos.y = vecLight.y * 1000.0f;
				pos.z += vecLight.z * 1000.0f;
			}

			m_pShadowSt->SetVtxPos(nCntShadowVtx, pos);
		}
	}
}