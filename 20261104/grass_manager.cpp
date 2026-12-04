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
	m_vStart.clear();
	m_vNor.clear();
	m_vfFlow.clear();
	m_vbFinish.clear();
	m_nNumFlow = 0;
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
	m_vStart.clear();
	m_vNor.clear();
	m_vfFlow.clear();
	m_vbFinish.clear();
	m_nNumFlow = 0;

	// ランダム生成
	Random(nValue);

	return S_OK;
}

//========================================================================
// 草マネージャークラスの終了処理
//========================================================================
void CGrassManager::Uninit(void)
{
	// 自分自身を破棄
	CObject::Release();
}

//========================================================================
// 草マネージャークラスの更新処理
//========================================================================
void CGrassManager::Update(void)
{
	// 波紋
	Flow();
}

//========================================================================
// 草マネージャークラスの描画処理
//========================================================================
void CGrassManager::Draw(void)
{
	return;
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	
	// ライティングオフ
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		if (m_vpGrass.at(nCntGrass)->GetUpdate() == false)
		{// 更新しない
			continue;
		}

		m_vpGrass.at(nCntGrass)->Draw();
	}

	// ライティングオン
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);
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
			if (m_vpGrass.at(nCntGrass)->GetColor().r == DEFAULT_COLOR.r)
			{// 色がまだついてないときだけ
				// パーティクル用
				D3DXVECTOR3 nor;
				nor.x = 1.0f;
				nor.y = 1.0f;
				nor.z = 1.0f;
				D3DXVec3Normalize(&nor, &nor);

				CParticleX::Create("data\\MODEL\\leaf000.x", m_vpGrass.at(nCntGrass)->GetPosition(), 1, 3, nor, D3DXVECTOR3(FULL_PI, FULL_PI * 0.5f, FULL_PI),
					D3DXVECTOR3(3.0f, 3.0f, 3.0f), 0.97f, CParticleX::TYPE_NORMAL, -0.03f, 100, 3.0f, true, 20.0f);
				CParticleX::Create("data\\MODEL\\leaf001.x", m_vpGrass.at(nCntGrass)->GetPosition(), 1, 2, nor, D3DXVECTOR3(FULL_PI * 0.2f, FULL_PI * 1.0f, FULL_PI * 0.2f),
					D3DXVECTOR3(3.0f, 3.0f, 3.0f), 0.97f, CParticleX::TYPE_NORMAL, -0.01f, 100, 3.0f, true, 20.0f);

				// 色を変更
				m_vpGrass.at(nCntGrass)->SetColorWOAlpha(GRASS_COLOR);
			}

			bColl = true;
		}
	}

	return bColl;
}

//========================================================================
// 波紋のスタート位置を設定する
//========================================================================
void CGrassManager::SetStartFlow(const D3DXVECTOR3 start, const D3DXVECTOR3 rot)
{
	// 設定されていない値なら設定する
	for (int nCnt = 0; nCnt < m_nNumFlow; nCnt++)
	{
		if (m_vStart.at(nCnt).x == start.x && m_vStart.at(nCnt).y == start.y)
		{// すでに使われている
			return;
		}
	}

	// スタート位置、向きを計算
	D3DXVECTOR2 startXZ, nor;
	startXZ.x = start.x;
	startXZ.y = start.z;
	nor.x = sinf(rot.y);
	nor.y = cosf(rot.y);

	// 初期値を設定
	m_vStart.push_back(startXZ);
	m_vfFlow.push_back(0.0f);
	m_vNor.push_back(nor);
	m_vbFinish.push_back(false);
	D3DXVec2Normalize(&m_vNor.at(m_nNumFlow), &m_vNor.at(m_nNumFlow));

	m_nNumFlow++;
}

//========================================================================
// 波紋処理
//========================================================================
void CGrassManager::Flow(void)
{
	if (m_nNumFlow <= 0)
	{// 波紋が立ってない
		return;
	}

	// 最も遠い頂点
	float* pLongest = new float[m_nNumFlow];
	int* pLongestGrass = new int[m_nNumFlow];

	// 初期化
	for (int nCntStart = 0; nCntStart < m_nNumFlow; nCntStart++)
	{
		pLongest[nCntStart] = 0.0f;
		pLongestGrass[nCntStart] = -1;
	}

	for (int nCntGrass = 0; nCntGrass < m_nNumGrass; nCntGrass++)
	{
		if (m_vpGrass.at(nCntGrass)->GetUpdate() == false)
		{// 更新されていない
			continue;
		}

		// 草の数（細かく）
		int nNumLeaf = m_vpGrass.at(nCntGrass)->GetNum();

		// 現在の色
		D3DXCOLOR col = m_vpGrass.at(nCntGrass)->GetColor();		

		for (int nCntLeaf = 0; nCntLeaf < nNumLeaf; nCntLeaf++)
		{
			// 草を取得
			CGrass::Grass* pGrass = m_vpGrass.at(nCntGrass)->GetGrass(nCntLeaf);
			D3DXMATRIX mtxGrass = m_vpGrass.at(nCntGrass)->GetMatrix();

			for (int nCntVtx = 0; nCntVtx < (int)pGrass->vVtxPos.size(); nCntVtx++)
			{
				// 現在位置
				D3DXVECTOR3 posLeaf = DEFAULT_VECTOR3;
				D3DXVec3TransformCoord(&posLeaf, &pGrass->vVtxPos.at(nCntVtx), &mtxGrass);

				D3DXVECTOR2 dist;		// 距離
				D3DXVECTOR2 distNor = DEFAULT_VECTOR2;
				float fAverage = 0.0f;

				for (int nCntStart = 0; nCntStart < m_nNumFlow; nCntStart++)
				{
					// 距離の計算
					dist.x = posLeaf.x - m_vStart.at(nCntStart).x;
					dist.y = posLeaf.z - m_vStart.at(nCntStart).y;
					float fLength = D3DXVec2Length(&dist);

					if (fLength > 5000.0f)
					{// 遠すぎる
						continue;
					}

					// 始点からのベクトル
					D3DXVec2Normalize(&distNor, &dist);

					// 指向性
					D3DXVECTOR2 diff = distNor - m_vNor.at(nCntStart);
					float fDiff = D3DXVec2Length(&diff) * 2.0f;		// *2.0fが範囲（大きくするほど狭まる）

					if (fDiff >= 1.0f)
					{// 上限
						fDiff = 1.0f;
					}

					if (pLongest[nCntStart] < fLength && fDiff < 1.0f)
					{// 最も遠い距離を更新
						pLongest[nCntStart] = fLength;
						pLongestGrass[nCntStart] = nCntGrass;
					}

					// 距離に応じた波紋の深さ
					float fFlowCorrect = (m_vfFlow.at(nCntStart) - (FLOW_RADIUS * fLength)) * (1.0f - fDiff);

					if (fFlowCorrect < 0)
					{// 下限
						fFlowCorrect = 0.0f;
					}

					if (fFlowCorrect > D3DX_PI * 2.0f)
					{// 一周分
						fFlowCorrect = 0.0f;

						if (pLongestGrass[nCntStart] == nCntGrass)
						{// 最も遠い頂点が一周した
							m_vbFinish.at(nCntStart) = true;
						}
					}

					fAverage += fFlowCorrect;		// 平均を取るために加算
				}

				// 変更値を計算
				float fChange = cosf(fAverage / (float)m_nNumFlow) * FLOW_DEPTH;

				// 値を調整
				fChange -= 1.0f;
				fChange *= -0.5f;

				// 色を変更
				pGrass->vVtxCol.at(nCntVtx).r = col.r + fChange;
				pGrass->vVtxCol.at(nCntVtx).g = col.g + fChange;
				pGrass->vVtxCol.at(nCntVtx).b = col.b + fChange;
			}
		}
	}

	if (pLongest != nullptr)
	{// NULLチェック
		delete[] pLongest;
		pLongest = nullptr;
	}

	if (pLongestGrass != nullptr)
	{// NULLチェック
		delete[] pLongestGrass;
		pLongestGrass = nullptr;
	}

	for (int nCntStart = 0; nCntStart < m_nNumFlow; nCntStart++)
	{
		m_vfFlow.at(nCntStart) += FLOW_SPEED;
	}

	for (int nCntStart = 0; nCntStart < m_nNumFlow; nCntStart++)
	{
		if (m_vbFinish.at(nCntStart) == true)
		{// 終了している場合
			m_vStart.erase(m_vStart.begin() + nCntStart);
			m_vNor.erase(m_vNor.begin() + nCntStart);
			m_vfFlow.erase(m_vfFlow.begin() + nCntStart);
			m_vbFinish.erase(m_vbFinish.begin() + nCntStart);

			m_nNumFlow--;

			// はじめからもう一度確認
			nCntStart = 0;
		}
	}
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
	float fLengthX = (CManager::GetLimit().x * 2.0f);	// 設置できる最大距離（X方向）
	float fLengthZ = (CManager::GetLimit().y * 2.0f);	// 設置できる最大距離（Z方向)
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
		posOff.x = (((nCount / nOneArea) % (int)block.x) * fLengthAreaX) - (CManager::GetLimit().x);
		posOff.y = 0.0f;
		posOff.z = (((nCount / (nOneArea * (int)block.y)) % (int)block.y) * fLengthAreaZ) - (CManager::GetLimit().y);

		// 区画内での位置を決める
		pos.x = CManager::GetCenter().x + posOff.x + (rand() % (int)(fLengthAreaX));
		pos.y = CManager::GetCenter().y + posOff.y;
		pos.z = CManager::GetCenter().z + posOff.z + (rand() % (int)(fLengthAreaZ));

		rot.y = RANDOM_ROT((int)(FULL_PI * 100.0f));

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