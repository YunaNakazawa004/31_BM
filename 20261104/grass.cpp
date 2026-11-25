//========================================================================
// 
// 草 [ grass.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "grass.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "texture.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CGrass::m_nIdxTexture = -1;				// テクスチャのインデックス

//========================================================================
// テクスチャの生成
//========================================================================
HRESULT CGrass::Load(void)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_nIdxTexture = pTexture->Register("data\\TEXTURE\\grass.png");

	if (m_nIdxTexture == -1)
	{// テクスチャが設定できていない
		OutputDebugStringA("! ! ! テクスチャの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// テクスチャの破棄
//========================================================================
void CGrass::Unload(void)
{
	// テクスチャのインデックスを削除
	m_nIdxTexture = -1;
}

//========================================================================
// 草クラスの生成処理
//========================================================================
CGrass* CGrass::Create(const D3DXVECTOR3 pos, const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CGrass* pGrass = nullptr;

	if (pGrass == nullptr)
	{// NULLチェック
		// 草の生成
		pGrass = new CGrass;
	}

	if (pGrass != nullptr)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pGrass->Init(pos, block, size)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 草の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// テクスチャ設定
		pGrass->BindTexture(m_nIdxTexture);

		// オブジェクトの種類を設定
		pGrass->SetType(TYPE_GRASS);

		return pGrass;
	}

	OutputDebugStringA("! ! ! 草の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 草クラスのコンストラクタ
//========================================================================
CGrass::CGrass(const int nPriority) :CMeshField(nPriority)
{
	// 草クラスの値をクリア
	memset(&m_start[0], 0, sizeof m_start);
	m_fFlowSpeed = 0.0f;
	m_fFlowDepth = 0.0f;
	m_fFlowRadius = 0.0f;
	memset(&m_fFlow[0], 0, sizeof m_fFlow);
	memset(&m_nor[0], 0, sizeof m_nor);
}

//========================================================================
// 草クラスのデストラクタ
//========================================================================
CGrass::~CGrass()
{
}

//========================================================================
// 草クラスの初期化処理
//========================================================================
HRESULT CGrass::Init(const D3DXVECTOR3 pos, const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
	// 初期化処理
	CMeshField::Init(pos, DEFAULT_VECTOR3, block, size);
	SetColor(COLOR_BEIGE);

	// 値を初期化
	for (int nCntStart = 0; nCntStart < MAX_BOUND; nCntStart++)
	{
		m_start[nCntStart] = D3DXVECTOR2(-1.0f, -1.0f);
	}

	m_fFlowSpeed = 0.3f;
	m_fFlowDepth = 1.0f;
	m_fFlowRadius = 0.04f;
	memset(&m_fFlow[0], 0, sizeof m_fFlow);
	memset(&m_nor[0], 0, sizeof m_nor);

	m_start[0] = D3DXVECTOR2(15.0f, 100.0f);

	return S_OK;
}

//========================================================================
// 草クラスの終了処理
//========================================================================
void CGrass::Uninit(void)
{
	// 終了処理
	CMeshField::Uninit();
}

//========================================================================
// 草クラスの更新処理
//========================================================================
void CGrass::Update(void)
{
	// 波紋処理
	Flow();
}

//========================================================================
// 草クラスの描画処理
//========================================================================
void CGrass::Draw(void)
{
	// 描画処理
	CMeshField::Draw();
}

//========================================================================
// 波紋のスタート位置を設定する
//========================================================================
void CGrass::SetStartFlow(const D3DXVECTOR2 start, const D3DXVECTOR2 nor)
{
	if (start.x < 0 || start.y < 0)
	{// 範囲外の数値だったら抜ける
		return;
	}

	for (int nCntStart = 0; nCntStart < MAX_BOUND; nCntStart++)
	{
		if (m_start[nCntStart].x < 0.0f && m_start[nCntStart].y < 0.0f)
		{// 使っていない
			m_start[nCntStart] = start;
			m_fFlow[nCntStart] = 0.0f;
			m_nor[nCntStart] = nor;
			D3DXVec2Normalize(&m_nor[nCntStart], &m_nor[nCntStart]);

			return;
		}
	}
}

//========================================================================
// 草と当たり判定(現在位置に波紋を起こす)
//========================================================================
void CGrass::CollisionAll(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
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

			if (type == CObject::TYPE_GRASS)
			{// 草なら波紋
				// 向きを計算
				D3DXVECTOR2 nor = DEFAULT_VECTOR2;
				nor.x = sinf(rot.y);
				nor.y = cosf(rot.y);

				// 波紋
				dynamic_cast<CGrass*>(pObj)->SetStartFlow(dynamic_cast<CGrass*>(pObj)->GetPolygonIdx(pos), nor);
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

				if (type == CObject::TYPE_GRASS)
				{// 草なら波紋
					// 向きを計算
					D3DXVECTOR2 nor = DEFAULT_VECTOR2;
					nor.x = sinf(rot.y);
					nor.y = cosf(rot.y);

					// 波紋
					dynamic_cast<CGrass*>(pObj)->SetStartFlow(dynamic_cast<CGrass*>(pObj)->GetPolygonIdx(pos), nor);
				}
			}
		}

#endif
	}
}

//========================================================================
// 波紋処理
//========================================================================
void CGrass::Flow(void)
{
	int aStartVtx[MAX_BOUND];
	memset(&aStartVtx[0], -1, sizeof aStartVtx);
	int nNonStart = 0;		// 無効なスタート地点

	for (int nCntStart = 0; nCntStart < MAX_BOUND; nCntStart++)
	{
		// スタート位置の頂点
		aStartVtx[nCntStart] = (int)m_start[nCntStart].x + ((int)m_start[nCntStart].y * ((int)GetBlock().x + 1));

		if (aStartVtx[nCntStart] < 0 || aStartVtx[nCntStart] > GetNumVtx())
		{// 範囲外
			nNonStart++;
		}
	}

	if (nNonStart >= MAX_BOUND)
	{// 全て無効なスタート地点
		Reset();

		return;
	}

	// 最も遠い頂点
	float aLongest[MAX_BOUND];
	int aLongestVtx[MAX_BOUND];
	memset(&aLongest[0], 0, sizeof aLongest);
	memset(&aLongestVtx[0], -1, sizeof aLongestVtx);

	for (int nCnt = 0; nCnt < GetNumVtx(); nCnt++)
	{
		// 現在位置
		D3DXVECTOR3 posVtx = GetPosVtx(nCnt);
		D3DXCOLOR colVtx = GetColor(nCnt);

		D3DXVECTOR2 dist;		// 距離
		D3DXVECTOR2 distNor = DEFAULT_VECTOR2;
		float fAverage = 0.0f;

		for (int nCntStart = 0; nCntStart < MAX_BOUND; nCntStart++)
		{
			if (aStartVtx[nCntStart] < 0 || aStartVtx[nCntStart] > GetNumVtx())
			{// 範囲外
				continue;
			}

			// 距離の計算
			dist.x = posVtx.x - GetPosVtx(aStartVtx[nCntStart]).x;
			dist.y = posVtx.z - GetPosVtx(aStartVtx[nCntStart]).z;
			float fLength = D3DXVec2Length(&dist);

			if (fLength > 5000.0f)
			{// 遠すぎる
				continue;
			}

			// 始点からのベクトル
			D3DXVec2Normalize(&distNor, &dist);

			// 指向性
			D3DXVECTOR2 diff = distNor - m_nor[nCntStart];
			float fDiff = D3DXVec2Length(&diff) * 2.0f;		// *2.0fが範囲（大きくするほど狭まる）

			if (fDiff > 1.0f)
			{// 上限
				fDiff = 1.0f;
			}

			if (aLongest[nCntStart] < fLength && fDiff < 1.0f)
			{// 最も遠い距離を更新
				aLongest[nCntStart] = fLength;
				aLongestVtx[nCntStart] = nCnt;
			}

			// 距離に応じた波紋の深さ
			float fFlowCorrect = (m_fFlow[nCntStart] - (m_fFlowRadius * fLength)) * (1.0f - fDiff);

			if (fFlowCorrect < 0)
			{// 下限
				fFlowCorrect = 0.0f;
			}

			if (fFlowCorrect >= D3DX_PI * 2.0f)
			{// 一周分
				fFlowCorrect = 0.0f;

				if (nCnt == aLongestVtx[nCntStart])
				{// 最も遠い頂点が一周した
					m_start[nCntStart] = D3DXVECTOR2(-1.0f, -1.0f);
				}
			}

			fAverage += fFlowCorrect;		// 平均を取るために加算
		}

		float fChange = sinf(fAverage / (float)MAX_BOUND) * m_fFlowDepth;
		colVtx.r = fChange;
		colVtx.g = fChange;
		colVtx.b = fChange;

		SetColor(nCnt, colVtx);
	}

	for (int nCntStart = 0; nCntStart < MAX_BOUND; nCntStart++)
	{
		if (aStartVtx[nCntStart] < 0 || aStartVtx[nCntStart] > GetNumVtx())
		{// 範囲外
			continue;
		}

		m_fFlow[nCntStart] += m_fFlowSpeed;
	}

	// 法線の計算
	SetNor();
}

//========================================================================
// 頂点位置リセット
//========================================================================
void CGrass::Reset(void)
{
	memset(&m_fFlow[0], 0, sizeof m_fFlow);

	for (int nCnt = 0; nCnt < GetNumVtx(); nCnt++)
	{
		// 現在位置
		D3DXVECTOR3 posVtx = GetPosVtx(nCnt);
		posVtx.y = 0.0f;

		SetPosVtx(nCnt, posVtx);
	}

	// 色をリセット
	SetColor(COLOR_BEIGE);

	// 法線の計算
	SetNor();
}