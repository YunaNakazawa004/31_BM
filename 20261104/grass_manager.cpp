//========================================================================
// 
// 草マネージャー [ grass_manager.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "grass_manager.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "Xmodel.h"
#include "debugproc.h"

#include "leaf.h"
#include "grass.h"
#include "particleX.h"

#include <iostream>
#include <fstream>
#include <string>

//************************************************************************
// マクロ定義
//************************************************************************
#define ERROR_NUM			(999999)			// 試行回数エラー
#define FLOW_RADIUS			(0.04f)				// 波紋の半径
#define FLOW_DEPTH			(1.0f)				// 波紋の深さ
#define FLOW_SPEED			(0.2f)				// 波紋の速さ

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************

//========================================================================
// 草マネージャークラスの生成処理
//========================================================================
CGrassManager* CGrassManager::Create(const int nValue)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CGrassManager* pGrassManager = nullptr;

	if (pGrassManager == nullptr)
	{// NULLチェック
		// 草マネージャーの生成
		pGrassManager = new CGrassManager;
	}

	if (pGrassManager != nullptr)
	{// NULLチェック
		// ファイルから草を読み込み
		CLeaf::ReadData("data\\grass.txt");

		// ファイルから草を読み込み
		CGrass::ReadData("data\\grass.txt");

		// 初期化処理
		if (FAILED(pGrassManager->Init(nValue)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 草マネージャーの初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// オブジェクトの種類を設定
		pGrassManager->SetType(TYPE_GRASSMANAGER);

		return pGrassManager;
	}

	OutputDebugStringA("! ! ! 草マネージャーの生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 草マネージャークラスのコンストラクタ
//========================================================================
CGrassManager::CGrassManager(const int nPriority) :CObject(nPriority)
{
	// 草マネージャークラスの値をクリア
	m_vpGrass.clear();
	m_nNumGrass = 0;
}

//========================================================================
// 草マネージャークラスのデストラクタ
//========================================================================
CGrassManager::~CGrassManager()
{
}

//========================================================================
// 草マネージャークラスの初期化処理
//========================================================================
HRESULT CGrassManager::Init(const int nValue)
{
	// 草マネージャークラスの値を初期化
	m_vpGrass.clear();
	m_nNumGrass = 0;

	// ランダム生成
	Random(nValue);

	return S_OK;
}

//========================================================================
// 草マネージャークラスの終了処理
//========================================================================
void CGrassManager::Uninit(void)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		if (m_vpGrass.at(nCntGrass) != nullptr)
		{// NULLチェック
			// 終了処理
			m_vpGrass.at(nCntGrass)->Uninit();

			delete m_vpGrass.at(nCntGrass);
			m_vpGrass.at(nCntGrass) = nullptr;
		}
	}

	// 自分自身を破棄
	CObject::Release();
}

//========================================================================
// 草マネージャークラスの更新処理
//========================================================================
void CGrassManager::Update(void)
{
	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		// 更新処理
		m_vpGrass.at(nCntGrass)->Update();
	}
}

//========================================================================
// 草マネージャークラスの描画処理
//========================================================================
void CGrassManager::Draw(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	CDebugProc* pDebug = CManager::GetDebugProc();
	int nCnt = 0;

	// ライティングオフ
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		if (m_vpGrass.at(nCntGrass)->GetUpdate() == false)
		{// 更新しない
			continue;
		}

		// 描画処理
		m_vpGrass.at(nCntGrass)->Draw();

		nCnt++;
	}

	// ライティングオン
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	pDebug->Print("見えている草の数 : %d\n", nCnt * 5);
}

//========================================================================
// マトリックスを取得
//========================================================================
D3DXMATRIX CGrassManager::GetMatrix(void)
{
	D3DXMATRIX mtx;		// 単位行列

	return mtx;
}

//========================================================================
// 当たり判定
//========================================================================
bool CGrassManager::CollisionAll(const D3DXVECTOR3 pos, const float fRadius)
{
	bool bColl = false;

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		if (m_vpGrass.at(nCntGrass)->GetUpdate() == false)
		{// 更新されていない
			continue;
		}

		D3DXVECTOR3 dist;

		// 距離を計算
		dist = pos - m_vpGrass.at(nCntGrass)->GetPosition();

		if ((D3DXVec3Length(&dist) < (m_vpGrass.at(nCntGrass)->GetRadius() + fRadius)))
		{// 近いなら当たり判定
			m_vpGrass.at(nCntGrass)->Collision(pos);

			bColl = true;
		}
	}

	return bColl;
}

//========================================================================
// ランダム生成
//========================================================================
void CGrassManager::Random(const int nValue)
{
	// ローカル変数
	D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 設置する位置
	D3DXVECTOR3 rot = DEFAULT_VECTOR3;		// 設置する向き
	D3DXVECTOR3 posOff = DEFAULT_VECTOR3;	// 設置する一個区画あたりの基準位置
	D3DXVECTOR2 block = DEFAULT_VECTOR2;	// 区画の分割数
	D3DXVECTOR3 center = CManager::GetCenter();		// 中心
	D3DXVECTOR2 limit = CManager::GetLimit();		// 限界値
	float fLengthX = (limit.x * 2.0f);	// 設置できる最大距離（X方向）
	float fLengthZ = (limit.y * 2.0f);	// 設置できる最大距離（Z方向)
	float fLengthAreaX = 0.0f;		// 一個区画あたりのX距離
	float fLengthAreaZ = 0.0f;		// 一個区画あたりのZ距離
	int nOneArea = 0;	// 一個区画あたりに設置する数
	int nCount = 0;		// 生成した数
	int nLoopNum = 0;	// 試行回数

	// 区画の分割数を決める
	if (nValue >= 25)
	{// 最低数
		block.x = 5.0f;
		block.y = 5.0f;
	}
	else
	{// それより小さい
		block.x = sqrtf((float)nValue);
		block.y = sqrtf((float)nValue);
	}

	// 一個区画あたりの情報を決める
	nOneArea = (int)(((float)nValue + (block.x * block.y) - 1.0f) / (block.x * block.y));
	fLengthAreaX = fLengthX / block.x;
	fLengthAreaZ = fLengthZ / block.y;

	do
	{// 必要数設置できるまで繰り返す
		// 所属する区画を決める
		posOff.x = (((nCount / nOneArea) % (int)block.x) * fLengthAreaX) - (limit.x);
		posOff.y = 0.0f;
		posOff.z = (((nCount / (nOneArea * (int)block.y)) % (int)block.y) * fLengthAreaZ) - (limit.y);

		// 区画内での位置を決める
		pos.x = center.x + posOff.x + (rand() % (int)(fLengthAreaX));
		pos.y = center.y + posOff.y;
		pos.z = center.z + posOff.z + (rand() % (int)(fLengthAreaZ));

		// 生成
		m_vpGrass.push_back(CGrass::Create(pos, rot));
		m_nNumGrass++;
		nCount++;

		nLoopNum++;		// 試行回数をカウント

		if (nLoopNum > ERROR_NUM)
		{// 試行回数が多くなりすぎた
			OutputDebugStringA("! ! ! 草のランダム生成が完了しませんでした ! ! !\n");

			break;
		}
	} while (nCount < nValue);
}