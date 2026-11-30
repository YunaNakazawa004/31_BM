//========================================================================
// 
// 木 [	tree.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "tree.h"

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
#define DEFAULT_SIZE		(10.0f)			// 規定のサイズ

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CTree::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CTree::Load(const char* pFilename)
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
void CTree::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// 木クラスの生成処理
//========================================================================
CTree* CTree::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CTree* pTree = nullptr;

	if (pTree == nullptr)
	{// NULLチェック
		// 木の生成
		pTree = new CTree;
	}

	if (pTree != nullptr)
	{// NULLチェック
		// モデルファイル設定
		m_nIdxModel = nIdxModel;
		pTree->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pTree->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 木の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pTree->SetType(TYPE_MAPOBJECT);

		return pTree;
	}

	OutputDebugStringA("! ! ! 木の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 木クラスのコンストラクタ
//========================================================================
CTree::CTree(const int nPriority) :CObjectX(nPriority)
{
	// 木クラスの値をクリア
	m_pSSBase = nullptr;
	m_pSSLeaf1 = nullptr;
	m_pSSLeaf2 = nullptr;
	m_nCounter = 0;
}

//========================================================================
// 木クラスのデストラクタ
//========================================================================
CTree::~CTree()
{
}

//========================================================================
// 木クラスの初期化処理
//========================================================================
HRESULT CTree::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 木の初期化
	m_nCounter = 0;

	// ステンシルシャドウを生成
	if (m_pSSBase == nullptr)
	{// NULLチェック
		m_pSSBase = CShadowSt::Create(pos);

		if (m_pSSBase != nullptr)
		{// NULLチェック
			m_pSSBase->Load("data\\MODEL\\shadowSt.x");
			m_pSSBase->SetScale(D3DXVECTOR3(3.0f, 10.0f, 15.0f));			// Z方向のスケールを変えて、長さを調整
		}
	}
	
	// ステンシルシャドウを生成
	if (m_pSSLeaf1 == nullptr)
	{// NULLチェック
		D3DXVECTOR3 posSS = DEFAULT_VECTOR3;
		posSS.x = pos.x + sinf(rot.y) * 80.0f;
		posSS.y = pos.y + 260.0f;
		posSS.z = pos.z + cosf(rot.y) * 100.0f;

		m_pSSLeaf1 = CShadowSt::Create(posSS);

		if (m_pSSLeaf1 != nullptr)
		{// NULLチェック
			m_pSSLeaf1->Load("data\\MODEL\\shadowSt.x");
			m_pSSLeaf1->SetScale(D3DXVECTOR3(15.0f, 15.0f, 15.0f));
		}
	}
	
	// ステンシルシャドウを生成
	if (m_pSSLeaf2 == nullptr)
	{// NULLチェック
		D3DXVECTOR3 posSS = DEFAULT_VECTOR3;
		posSS.x = pos.x + sinf(rot.y) * -120.0f;
		posSS.y = pos.y + 190.0f;
		posSS.z = pos.z + cosf(rot.y) * -50.0f;

		m_pSSLeaf2 = CShadowSt::Create(posSS);

		if (m_pSSLeaf2 != nullptr)
		{// NULLチェック
			m_pSSLeaf2->Load("data\\MODEL\\shadowSt.x");
			m_pSSLeaf2->SetScale(D3DXVECTOR3(7.0f, 7.0f, 7.0f));
		}
	}

	return S_OK;
}

//========================================================================
// 木クラスの終了処理
//========================================================================
void CTree::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 木クラスの更新処理
//========================================================================
void CTree::Update(void)
{
}

//========================================================================
// 木クラスの描画処理
//========================================================================
void CTree::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}