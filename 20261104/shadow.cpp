//========================================================================
// 
// 影 [ shadow.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "shadow.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "debugproc.h"
#include "texture.h"

#include "goal.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define ALPHA_MINUS			(0.001f)					// アルファ値の減衰
#define SIZE_MINUS			(-0.1f)						// 半径の変更量

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CShadow::m_nIdxTexture = -1;				// テクスチャのインデックス

//========================================================================
// テクスチャの生成
//========================================================================
HRESULT CShadow::Load(void)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_nIdxTexture = pTexture->Register("data\\TEXTURE\\effect000.jpg");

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
void CShadow::Unload(void)
{
	// テクスチャのインデックスを削除
	m_nIdxTexture = -1;
}

//========================================================================
// 影クラスの生成処理
//========================================================================
CShadow* CShadow::Create(const D3DXVECTOR3 pos, const float fRadius, const float fWater)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CShadow* pShadow = nullptr;

	if (pShadow == nullptr)
	{// NULLチェック
		// 影の生成
		pShadow = new CShadow;
	}

	if (pShadow != nullptr)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pShadow->Init(pos, fRadius, fWater)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 影の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// オブジェクトの種類を設定
		pShadow->SetType(TYPE_SHADOW);

		// テクスチャの割り当て
		pShadow->BindTexture(m_nIdxTexture);

		return pShadow;
	}

	OutputDebugStringA("! ! ! 影の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 影クラスのコンストラクタ
//========================================================================
CShadow::CShadow(const int nPriority) :CObject3D(nPriority)
{
	// 影クラスの値をクリア
	m_fRadius = 0.0f;
	m_fWater = 0.0f;
	m_state = 0;
	m_nCounterState = 0;
}

//========================================================================
// 影クラスのデストラクタ
//========================================================================
CShadow::~CShadow()
{
}

//========================================================================
// 影クラスの初期化処理
//========================================================================
HRESULT CShadow::Init(const D3DXVECTOR3 pos, const float fRadius, const float fWater)
{
	if (FAILED(CObject3D::Init(pos, fRadius, 0.0f, fRadius)))
	{// 影の初期化に失敗した場合
		OutputDebugStringA("! ! ! 影の初期化に失敗しました ! ! !\n");

		return E_FAIL;
	}

	// 色
	SetColor(D3DXCOLOR(0.3f, 0.4f, 0.5f, 0.4f));

	// 影クラスの値を初期化
	m_fRadius = fRadius;
	m_fWater = fWater;
	m_state = FADE_IN;
	m_nCounterState = 0;

	return S_OK;
}

//========================================================================
// 影クラスの終了処理
//========================================================================
void CShadow::Uninit(void)
{
	CObject3D::Uninit();
}

//========================================================================
// 影クラスの更新処理
//========================================================================
void CShadow::Update(void)
{
	// ローカル変数宣言
	CDebugProc* pDebugProc = CManager::GetDebugProc();					// デバッグ表示の取得
	D3DXVECTOR3 GoalPos = CManager::GetGoal()->GetPosition();			// ゴールの場所
	D3DXVECTOR3 pos = GetPosition();
	D3DXVECTOR3 dist = DEFAULT_VECTOR3;
	D3DXCOLOR col = GetColor();

	if (m_state == FADE_OUT)
	{// フェードアウト
		// ゴールの位置へ
		pos += (GoalPos - pos) * 0.003f;

		// 距離を計算
		dist = GoalPos - pos;

		if (D3DXVec3Length(&dist) < 250.0f && m_fWater != 0.0f)
		{// ほとんどついた
			CManager::GetGoal()->SetNutrition(m_fWater, 0.0f);

			m_fWater = 0.0f;
		}

		// 不透明度を減らす
		col.a += (0.0f - col.a) * 0.003f;
	}
	else if (m_state == FADE_IN)
	{// フェードイン
		m_nCounterState++;

		if (m_nCounterState > 120)
		{// 一定時間でフェードアウトへ
			m_nCounterState = 0;
			m_state = FADE_OUT;
		}
	}

	// 位置/サイズ/色を適用
	SetPosition(pos);
	SetColor(col);

	if (m_fRadius < 0.0f || col.a < 0.0f || m_fWater <= 0.0f)
	{// 影が消える場合
		// 終了処理
		Uninit();

		return;
	}
}

//========================================================================
// 影クラスの描画処理
//========================================================================
void CShadow::Draw(void)
{
	// ローカル変数宣言
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();			// デバイスへのポインタ
	D3DXMATRIX mtxWorld;
	float fBias = -0.0001f;			// 深度

	// ライティングオフ
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// Zファイティング防止
	pDevice->SetRenderState(D3DRS_DEPTHBIAS, *((DWORD*)&fBias));

	// Zテストを無効にする
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESS);
	pDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

	// レンダーステートを減算合成にする
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	// 描画処理
	CObject3D::Draw();

	// レンダーステートを元に戻す
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	// Zテストを有効にする
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	pDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);

	// Zファイティング防止を元に戻す
	pDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);

	// ライティングオン
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);
}