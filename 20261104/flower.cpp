//========================================================================
// 
// 花 [ flower.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "flower.h"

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
#include "particleX.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define RADIUS			(15.0f)			// 半径

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CFlower::m_aIdxModel[TYPE_MAX] = {};			// モデルのインデックス
int CFlower::m_nNumClose = 0;						// つぼみ状態の花の数

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CFlower::Load(void)
{
	// ローカル変数宣言
	CXModel* pXModel = CManager::GetXModel();			// モデル管理へのポインタ

	// テクスチャの設定
	m_aIdxModel[0] = pXModel->Register("data\\MODEL\\flower000.x");
	m_aIdxModel[1] = pXModel->Register("data\\MODEL\\flower001.x");

	if (m_aIdxModel[0] == -1 || m_aIdxModel[1] == -1)
	{// モデルが設定できていない
		OutputDebugStringA("! ! ! モデルの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// モデルのアンロード処理
//========================================================================
void CFlower::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_aIdxModel[0], -1, sizeof m_aIdxModel);
}

//========================================================================
// 花クラスの生成処理
//========================================================================
CFlower* CFlower::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CFlower* pFlower = nullptr;

	if (pFlower == nullptr)
	{// NULLチェック
		// 花の生成
		pFlower = new CFlower;
	}

	if (pFlower != nullptr)
	{// NULLチェック
		// モデルを設定
		pFlower->BindModel(m_aIdxModel[0]);

		// 初期化処理
		if (FAILED(pFlower->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 花の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pFlower->SetType(TYPE_FLOWER);

		return pFlower;
	}

	OutputDebugStringA("! ! ! 花の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 花クラスのコンストラクタ
//========================================================================
CFlower::CFlower(const int nPriority) :CObjectX(nPriority)
{
	// 花クラスの値をクリア
	m_pShadowSt = nullptr;
	m_fRadius = 0.0f;
	m_type = 0;
	m_nCounter = 0;
}

//========================================================================
// 花クラスのデストラクタ
//========================================================================
CFlower::~CFlower()
{
}

//========================================================================
// 花クラスの初期化処理
//========================================================================
HRESULT CFlower::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 花の初期化
	m_fRadius = RADIUS;
	m_type = 0;
	m_nCounter = 0;

	// 高さを計算
	HeightCalc();

	// ステンシルシャドウを生成
	if (m_pShadowSt == nullptr)
	{// NULLチェック
		m_pShadowSt = CShadowSt::Create(pos);

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			m_pShadowSt->Load("data\\MODEL\\shadowSt.x");
		}
	}

	// 総数を増やす
	m_nNumClose++;

	return S_OK;
}

//========================================================================
// 花クラスの終了処理
//========================================================================
void CFlower::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 花クラスの更新処理
//========================================================================
void CFlower::Update(void)
{
	if (m_type == TYPE_OPEN && GetModel() != m_aIdxModel[TYPE_OPEN])
	{// 開花状態になった
		// モデルを変更
		BindModel(m_aIdxModel[m_type]);

		// パーティクル
		CParticleX::Create("data\\MODEL\\leaf000.x", D3DXVECTOR3(GetPosition().x, GetPosition().y + 20.0f, GetPosition().z), 
			1, 9, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI, FULL_PI, FULL_PI),
			D3DXVECTOR3(3.0f, 3.0f, 3.0f), 0.97f, CParticleX::TYPE_NORMAL, -0.03f, 100, 5.0f, true, 20.0f);
		CParticleX::Create("data\\MODEL\\leaf001.x", D3DXVECTOR3(GetPosition().x, GetPosition().y + 20.0f, GetPosition().z), 
			1, 6, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI, FULL_PI, FULL_PI),
			D3DXVECTOR3(3.0f, 3.0f, 3.0f), 0.97f, CParticleX::TYPE_NORMAL, -0.01f, 100, 3.0f, true, 20.0f);

		// 種類を変える
		m_type = TYPE_MAX;

		// 総数を減らす
		m_nNumClose--;
	}
}

//========================================================================
// 花クラスの描画処理
//========================================================================
void CFlower::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}

//========================================================================
// 当たり判定
//========================================================================
CFlower* CFlower::Collision(const D3DXVECTOR3 pos, const float fRadius)
{
	if (m_nNumClose <= 0)
	{// つぼみ状態の花がない
		return nullptr;
	}

	CFlower* pColl = nullptr;
	int nNumClose = 0;

	for (int nCntPri = 0; nCntPri < PRIORITY_MAX; nCntPri++)
	{
#ifdef LIST
		CObject* pObj = CObject::GetTop(nCntPri);

		while (pObj != nullptr)
		{
			CObject* pObjNext = pObj->GetNext();			// 次のオブジェクトを保存
			CObject::TYPE type;

			// オブジェクトの種類を取得
			type = pObj->GetType();

			if (type == CObject::TYPE_FLOWER)
			{// 花オブジェクトなら当たり判定する
				if (dynamic_cast<CFlower*>(pObj)->m_type == CFlower::TYPE_OPEN)
				{// すでに開花したものは飛ばす
					pObj = pObjNext;			// 次のオブジェクトを代入

					continue;
				}

				D3DXVECTOR3 posFlower, dist;

				// 花の位置を取得
				posFlower = dynamic_cast<CFlower*>(pObj)->GetPosition();

				// 距離を計算
				dist = pos - posFlower;

				if ((D3DXVec3Length(&dist) < dynamic_cast<CFlower*>(pObj)->m_fRadius + fRadius))
				{// 花と重なった
					// 種類を変える
					dynamic_cast<CFlower*>(pObj)->m_type = TYPE_OPEN;

					pColl = dynamic_cast<CFlower*>(pObj);
				}

				nNumClose++;
			}

			if (m_nNumClose <= nNumClose)
			{// つぼみ状態の花を調べ終わった
				return pColl;
			}

			pObj = pObjNext;			// 次のオブジェクトを代入
		}

#else
		for (int nCntObj = 0; nCntObj < MAX_OBJECT; nCntObj++)
		{
			CObject* pObj;

			// オブジェクトを取得
			pObj = GetObject(nCntPri, nCntObj);

			if (pObj != nullptr)
			{// NULLチェック
				CObject::TYPE type;

				// オブジェクトの種類を取得
				type = pObj->GetType();

				if (type == CObject::TYPE_FLOWER)
				{// 花オブジェクトなら当たり判定する
					D3DXVECTOR3 posBalloon, dist;

					// 花の位置を取得
					posBalloon = dynamic_cast<CFlower*>(pObj)->GetPosition();

					// 距離を計算
					dist = pos - posBalloon;

					if ((D3DXVec3Length(&dist) < dynamic_cast<CFlower*>(pObj)->m_fRadius + fRadius))
					{// 花と重なった
						// 割れる処理
						dynamic_cast<CFlower*>(pObj)->Break(true);

						pColl = dynamic_cast<CFlower*>(pObj);
					}
				}
			}
		}

#endif
	}

	return pColl;
}