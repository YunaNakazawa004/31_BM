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

	// ステンシルシャドウを生成
	if (m_pShadowSt == nullptr)
	{// NULLチェック
		m_pShadowSt = CShadowSt::Create(pos);

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			m_pShadowSt->Load("data\\MODEL\\shadowSt.x");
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
}

//========================================================================
// 倒木クラスの描画処理
//========================================================================
void CFallenTree::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}