//========================================================================
// 
// 蓮の葉 [ lily.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "lily.h"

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

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CLily::Load(const char* pFilename)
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
void CLily::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// 蓮の葉クラスの生成処理
//========================================================================
CLily* CLily::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CLily* pLily = nullptr;

	if (pLily == nullptr)
	{// NULLチェック
		// 蓮の葉の生成
		pLily = new CLily;
	}

	if (pLily != nullptr)
	{// NULLチェック
		// モデルファイル設定
		pLily->m_nIdxModel = nIdxModel;
		pLily->BindModel(pLily->m_nIdxModel);

		// 初期化処理
		if (FAILED(pLily->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 蓮の葉の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pLily->SetType(TYPE_MAPOBJECT);

		return pLily;
	}

	OutputDebugStringA("! ! ! 蓮の葉の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 蓮の葉クラスのコンストラクタ
//========================================================================
CLily::CLily(const int nPriority) :CObjectX(nPriority)
{
	// 蓮の葉クラスの値をクリア
	m_pShadowSt = nullptr;
	m_nCounter = 0;
}

//========================================================================
// 蓮の葉クラスのデストラクタ
//========================================================================
CLily::~CLily()
{
}

//========================================================================
// 蓮の葉クラスの初期化処理
//========================================================================
HRESULT CLily::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 蓮の葉の初期化
	m_nCounter = 0;

	// ステンシルシャドウを生成
	if (m_pShadowSt == nullptr)
	{// NULLチェック
		m_pShadowSt = CShadowSt::Create(pos);

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			m_pShadowSt->Load("data\\MODEL\\shadowSt.x");
			m_pShadowSt->SetScale(D3DXVECTOR3(GetRadius() / DEFAULT_SIZE, GetRadius() / DEFAULT_SIZE, GetRadius() / DEFAULT_SIZE));
		}
	}

	return S_OK;
}

//========================================================================
// 蓮の葉クラスの終了処理
//========================================================================
void CLily::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 蓮の葉クラスの更新処理
//========================================================================
void CLily::Update(void)
{
}

//========================================================================
// 蓮の葉クラスの描画処理
//========================================================================
void CLily::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}