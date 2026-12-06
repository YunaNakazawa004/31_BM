//========================================================================
// 
// フォグ [ fog.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "fog.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "texture.h"
#include "debugproc.h"

#include "object.h"

//************************************************************************
// マクロ定義
//************************************************************************

//========================================================================
// フォグクラスのコンストラクタ
//========================================================================
CFog::CFog()
{
	// フォグクラスの値をクリア
	m_col = COLOR_WHITE;
	m_fStart = 0.0f;
	m_fStartDest = 0.0f;
	m_fEnd = 0.0f;
	m_fEndDest = 0.0f;
	m_bFog = true;
}

//========================================================================
// フォグクラスのデストラクタ
//========================================================================
CFog::~CFog()
{
}

//========================================================================
// フォグクラスの初期化処理
//========================================================================
HRESULT CFog::Init(const D3DXCOLOR col, const float fStart, const float fEnd)
{
	// フォグの情報の初期化
	m_col = col;
	m_fStart = fStart;
	m_fStartDest = fStart;
	m_fEnd = fEnd;
	m_fEndDest = fEnd;
	m_bFog = true;

	// 設定
	Set();

	return S_OK;
}

//========================================================================
// フォグクラスの終了処理
//========================================================================
void CFog::Uninit(void)
{
}

//========================================================================
// フォグクラスの更新処理
//========================================================================
void CFog::Update(void)
{
	// 開始地点の慣性
	m_fStart += (m_fStartDest - m_fStart) * 0.1f;

	// 終了地点の慣性
	m_fEnd += (m_fEndDest - m_fEnd) * 0.1f;

	// 設定
	Set();
}

//========================================================================
// フォグクラスの描画処理
//========================================================================
void CFog::Draw(void)
{
}

//========================================================================
// フォグの色を設定
//========================================================================
void CFog::SetColor(const D3DXCOLOR col)
{
	// 色を適用
	m_col = col;
}

//========================================================================
// フォグの範囲を設定
//========================================================================
void CFog::SetRadius(const float fStart, const float fEnd)
{
	// 始点と終点を適用
	m_fStart = fStart;
	m_fEnd = fEnd;
}

//========================================================================
// フォグの範囲を設定
//========================================================================
void CFog::SetRadiusDest(const float fStart, const float fEnd)
{
	// 始点と終点を適用
	m_fStartDest = fStart;
	m_fEndDest = fEnd;
}

//========================================================================
// フォグを設定
//========================================================================
void CFog::Set(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// フォグを有効にする
	pDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);

	// フォグカラー設定
	pDevice->SetRenderState(D3DRS_FOGCOLOR, m_col);

	// バーテックスフォグ(線形公式)を使用
	pDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);		// D3DRS_FOGTABLEMODE (ピクセルフォグ) / D3DRS_FOGVERTEXMODE (バーテックスフォグ)

	// フォグ範囲設定
	pDevice->SetRenderState(D3DRS_FOGSTART, *((LPDWORD)(&m_fStart)));
	pDevice->SetRenderState(D3DRS_FOGEND, *((LPDWORD)(&m_fEnd)));

	// 範囲ベースのフォグを使用
	pDevice->SetRenderState(D3DRS_RANGEFOGENABLE, TRUE);
}

//========================================================================
// フォグの効力を切り替え
//========================================================================
void CFog::Swap(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// 切り替え
	m_bFog = (m_bFog) ? false : true;

	// フォグを有効にする
	pDevice->SetRenderState(D3DRS_FOGENABLE, m_bFog);
}