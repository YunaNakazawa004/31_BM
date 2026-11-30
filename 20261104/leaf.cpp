//========================================================================
// 
// 葉 [ leaf.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "leaf.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "Xmodel.h"
#include "texture.h"
#include "debugproc.h"

#include "particle3D.h"
#include "camera.h"
#include "map.h"
#include "fog.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define SHAKE_SPEED			(0.005f)			// 揺れるスピード
#define SHAKE_VALUE			(0.0005f)			// どれくらい揺れるか
#define COLL_DIST			(40.0f)				// 当たり判定オブジェクトとの最長距離(これより小さいときに傾く)
#define ERROR_NUM			(99999999)			// 試行回数エラー
#define FLOW_RADIUS			(0.04f)				// 波紋の半径
#define FLOW_DEPTH			(1.0f)				// 波紋の深さ
#define FLOW_SPEED			(0.3f)				// 波紋の速さ
#define LEAF_COLOR			(D3DXCOLOR(0.9f, 1.0f, 0.4f, 1.0f))		// 既定の色

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
const char* CLeaf::m_Filename = "";			// ファイル名
int CLeaf::m_nIdxTexture = -1;				// テクスチャのインデックス

//========================================================================
// テクスチャのロード処理
//========================================================================
HRESULT CLeaf::Load(const char* pFilename)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_nIdxTexture = pTexture->Register(pFilename);

	if (m_nIdxTexture == -1)
	{// テクスチャが設定できていない
		OutputDebugStringA("! ! ! テクスチャの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// テクスチャのアンロード処理
//========================================================================
void CLeaf::Unload(void)
{
	// テクスチャのインデックスを削除
	m_nIdxTexture = -1;
}

//========================================================================
// 葉クラスの生成処理
//========================================================================
CLeaf* CLeaf::Create(const int nMax)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CLeaf* pLeaf = nullptr;

	if (pLeaf == nullptr)
	{// NULLチェック
		// 葉の生成
		pLeaf = new CLeaf;
	}

	if (pLeaf != nullptr)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pLeaf->Init(nMax)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 葉の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		return pLeaf;
	}

	OutputDebugStringA("! ! ! 葉の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 葉クラスのコンストラクタ
//========================================================================
CLeaf::CLeaf()
{
	// 葉クラスの値をクリア
	m_pVtxBuff = nullptr;
	m_pIdxBuff = nullptr;
	m_nMax = 0;
	m_nNumUse = 0;
	m_vPos.clear();
	m_vRot.clear();
	m_vRotShake.clear();
	m_vRotOff.clear();
	m_vRotOffW.clear();
	m_vCol.clear();
	m_vfRadius.clear();
	m_vfShake.clear();
	m_vbUpdate.clear();
	m_vStart.clear();
	m_vNor.clear();
	m_vfFlow.clear();
	m_vbFinish.clear();
	m_nNumFlow = 0;
}

//========================================================================
// 葉クラスのデストラクタ
//========================================================================
CLeaf::~CLeaf()
{
}

//========================================================================
// 葉の初期化処理
//========================================================================
HRESULT CLeaf::Init(const int nMax)
{
	// ローカル変数
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	VERTEX_3D* pVtx;		// 頂点情報の設定
	DWORD* pIdx;			// インデックス情報へのポインタ

	// 葉の値を初期化
	m_nMax = nMax;
	m_nNumUse = 0;
	m_nNumFlow = 0;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * m_nMax * 4,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		nullptr);

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntVtx = 0; nCntVtx < m_nMax; nCntVtx++)
	{
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);

		// 法線の設定
		pVtx[0].nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
		pVtx[1].nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
		pVtx[2].nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
		pVtx[3].nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);

		// 頂点カラーの設定
		pVtx[0].col = COLOR_WHITE;
		pVtx[1].col = COLOR_WHITE;
		pVtx[2].col = COLOR_WHITE;
		pVtx[3].col = COLOR_WHITE;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);

		pVtx += 4;
	}

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// インデックスバッファの設定
	pDevice->CreateIndexBuffer(sizeof(DWORD) * (m_nMax * (4 + 2)),
		D3DUSAGE_WRITEONLY,
		D3DFMT_INDEX32,
		D3DPOOL_MANAGED,
		&m_pIdxBuff,
		nullptr);

	// インデックスバッファをロックし、頂点情報へのポインタを取得
	m_pIdxBuff->Lock(0, 0, (void**)&pIdx, 0);

	// 6つのインデックスを四角形に指定
	for (int nCntIdx = 0; nCntIdx < m_nMax * 4; nCntIdx += 4)
	{
		pIdx[0] = nCntIdx + 2;
		pIdx[1] = nCntIdx;
		pIdx[2] = nCntIdx + 1;
		pIdx[3] = nCntIdx + 2;
		pIdx[4] = nCntIdx + 1;
		pIdx[5] = nCntIdx + 3;

		pIdx += 6;
	}

	// インデックスバッファをアンロックする
	m_pIdxBuff->Unlock();

	return S_OK;
}

//========================================================================
// 葉の終了処理
//========================================================================
void CLeaf::Uninit(void)
{
	// 頂点バッファの破棄
	if (m_pVtxBuff != nullptr)
	{
		m_pVtxBuff->Release();
		m_pVtxBuff = nullptr;
	}

	// インデックスバッファの破棄
	if (m_pIdxBuff != nullptr)
	{
		m_pIdxBuff->Release();
		m_pIdxBuff = nullptr;
	}
}

//========================================================================
// 葉の更新処理
//========================================================================
void CLeaf::Update(void)
{
	CCamera* pCamera = CManager::GetCamera();
	CDebugProc* pDebug = CManager::GetDebugProc();

	// 波紋
	Flow();

	for (int nCntLeaf = 0; nCntLeaf < m_nNumUse; nCntLeaf++)
	{
		// カメラの中にいるかどうか
		if (pCamera->IsInside(m_vPos.at(nCntLeaf), m_vfRadius.at(nCntLeaf)) == false ||
			pCamera->GetDistance(m_vPos.at(nCntLeaf)) > CManager::GetFog()->GetEnd())
		{// 更新するかどうか
			m_vbUpdate.at(nCntLeaf) = false;

			continue;
		}

		m_vbUpdate.at(nCntLeaf) = true;

		// ゆらゆら
		m_vfShake.at(nCntLeaf) += SHAKE_SPEED;
		m_vRotShake.at(nCntLeaf).z += cosf(m_vfShake.at(nCntLeaf)) * SHAKE_VALUE;
	}
}

//========================================================================
// 葉の描画処理
//========================================================================
void CLeaf::Draw(void)
{
	// ローカル変数宣言
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	CTexture* pTexture = CManager::GetTexture();
	D3DXMATRIX mtxWorld;
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DXMATRIX mtx;					// 単位行
	VERTEX_3D* pVtx;				// 頂点情報の設定
	int nNumUse = 0;				// 描画する数

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntLeaf = 0; nCntLeaf < m_nNumUse; nCntLeaf++)
	{
		if (m_vbUpdate.at(nCntLeaf) == false)
		{// 更新しない
			continue;
		}

		// ワールドマトリックスの初期化
		D3DXMatrixIdentity(&m_vMtxWorld.at(nCntLeaf));

		// 向きを合計
		m_vRot.at(nCntLeaf) = m_vRotShake.at(nCntLeaf) + m_vRotOff.at(nCntLeaf) + m_vRotOffW.at(nCntLeaf);

		// 向きを反映
		D3DXMatrixRotationYawPitchRoll(&mtxRot, m_vRot.at(nCntLeaf).y, m_vRot.at(nCntLeaf).x, m_vRot.at(nCntLeaf).z);
		D3DXMatrixMultiply(&m_vMtxWorld.at(nCntLeaf), &m_vMtxWorld.at(nCntLeaf), &mtxRot);

		// 位置を反映
		D3DXMatrixTranslation(&mtxTrans, m_vPos.at(nCntLeaf).x, m_vPos.at(nCntLeaf).y, m_vPos.at(nCntLeaf).z);
		D3DXMatrixMultiply(&m_vMtxWorld.at(nCntLeaf), &m_vMtxWorld.at(nCntLeaf), &mtxTrans);

		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(-m_vfRadius.at(nCntLeaf), m_vfRadius.at(nCntLeaf) * 2.0f, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(m_vfRadius.at(nCntLeaf), m_vfRadius.at(nCntLeaf) * 2.0f, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(-m_vfRadius.at(nCntLeaf), 0.0f, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(m_vfRadius.at(nCntLeaf), 0.0f, 0.0f);

		// 頂点座標の設定
		D3DXVec3TransformCoord(&pVtx[0].pos, &pVtx[0].pos, &m_vMtxWorld.at(nCntLeaf));
		D3DXVec3TransformCoord(&pVtx[1].pos, &pVtx[1].pos, &m_vMtxWorld.at(nCntLeaf));
		D3DXVec3TransformCoord(&pVtx[2].pos, &pVtx[2].pos, &m_vMtxWorld.at(nCntLeaf));
		D3DXVec3TransformCoord(&pVtx[3].pos, &pVtx[3].pos, &m_vMtxWorld.at(nCntLeaf));

		// 頂点カラーの設定
		pVtx[0].col = m_vCol.at(nCntLeaf);
		pVtx[1].col = m_vCol.at(nCntLeaf);
		pVtx[2].col = m_vCol.at(nCntLeaf);
		pVtx[3].col = m_vCol.at(nCntLeaf);

		// ポインタを進める
		pVtx += 4;

		nNumUse++;
	}

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);

	//ワールドマトリックスの初期化
	D3DXMatrixIdentity(&mtx);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &mtx);

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// インデックスバッファをデータストリームに設定
	pDevice->SetIndices(m_pIdxBuff);

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, pTexture->GetAddress(m_nIdxTexture));

	// エフェクトの描画
	pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,		// STRIPではなくLISTで指定
		0, 0, nNumUse * 4,								// 頂点数
		0, nNumUse * 2);									// 一枚のビルボードに三角形を2つ

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);
}

//========================================================================
// 設定
//========================================================================
void CLeaf::Set(const D3DXVECTOR3 pos)
{
	if (m_nNumUse >= m_nMax)
	{// 最大数を超えるなら終了
		return;
	}

	// 位置を調整
	float fHeight = 0.0f;		// 地面の高さ
	D3DXVECTOR2 polygonIdx = { -1.0f,-1.0f };		// ポリゴン番号

	// ポリゴン番号を取得
	polygonIdx = CManager::GetMap()->GetPolygonIdx(pos);

	// 地面の高さを取得
	fHeight = CManager::GetMap()->GetHeight(pos, polygonIdx);

	// 各配列に追加
	m_vPos.push_back(D3DXVECTOR3(pos.x, fHeight, pos.z));
	m_vRot.push_back(DEFAULT_VECTOR3);
	m_vRotShake.push_back(DEFAULT_VECTOR3);
	m_vRotOff.push_back(DEFAULT_VECTOR3);
	m_vRotOffW.push_back(DEFAULT_VECTOR3);
	m_vCol.push_back(LEAF_COLOR);
	m_vfRadius.push_back(20.0f);
	m_vfShake.push_back(0.0f);
	m_vbUpdate.push_back(true);

	D3DXMATRIX mtx;		// 単位行列
	m_vMtxWorld.push_back(mtx);

	// 総数を増やす
	m_nNumUse++;
}

//========================================================================
// ランダム生成
//========================================================================
void CLeaf::Random(const int nValue)
{
	// ローカル変数
	D3DXVECTOR3 pos = DEFAULT_VECTOR3;		// 設置する位置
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

		// 重なり確認
		//if (CollisionAll(pos, 1.0f, true) == false)		// 他オブジェクトとの当たり判定にする（今後）
		{// ぶつかる距離に葉がない
			// 生成
			Set(pos);
			nCount++;
		}

		nLoopNum++;		// 試行回数をカウント

		if (nLoopNum > ERROR_NUM)
		{// 試行回数が多くなりすぎた
			OutputDebugStringA("! ! ! 葉のランダム生成が完了しませんでした ! ! !\n");

			break;
		}
	} while (nCount < nValue);
}

//========================================================================
// 葉との当たり判定
//========================================================================
bool CLeaf::CollisionAll(const D3DXVECTOR3 pos, const float fRadius, const bool bMe)
{
	bool bColl = false;

	for (int nCntLeaf = 0; nCntLeaf < m_nNumUse; nCntLeaf++)
	{
		if (m_vbUpdate.at(nCntLeaf) == false)
		{// 更新されていない
			continue;
		}

		D3DXVECTOR3 dist;

		// 距離を計算
		dist = pos - m_vPos.at(nCntLeaf);

		if ((D3DXVec3Length(&dist) < (m_vfRadius.at(nCntLeaf) + fRadius) * 2.0f))
		{// 近いなら当たり判定
			if (bMe == true)
			{// 位置決めの場合
				return true;
			}

			// 当たり判定
			Collision(pos, nCntLeaf);

			bColl = true;
		}
	}

	return bColl;
}

//========================================================================
// 当たり判定(距離によって傾く)
//========================================================================
void CLeaf::Collision(const D3DXVECTOR3 pos, const int nIdx)
{
	// ローカル変数
	D3DXVECTOR3 rotDest;		// 目的の向き
	D3DXVECTOR2 dist;			// 距離
	float fDist;				// 距離

	// 距離を計算
	dist.x = m_vPos.at(nIdx).x - pos.x;
	dist.y = m_vPos.at(nIdx).z - pos.z;
	fDist = D3DXVec2Length(&dist);

	if (fDist < COLL_DIST)
	{// 距離が近い
		D3DXVec2Normalize(&dist, &dist);

		// 向きのオフセットに代入
		rotDest.x = sinf(dist.y) * cosf(m_vRot.at(nIdx).y) * ((COLL_DIST - fDist) * 0.05f);
		rotDest.z = sinf(dist.x) * cosf(m_vRot.at(nIdx).y + D3DX_PI) * ((COLL_DIST - fDist) * 0.05f);
	}
	else
	{// 近くなくなった
		rotDest.x = 0.0f;
		rotDest.z = 0.0f;
	}

	// X向きを調整
	CObject::CorrectAngle(&rotDest.x, rotDest.x);

	// Z向きを調整
	CObject::CorrectAngle(&rotDest.z, rotDest.z);

	m_vRotOff.at(nIdx).x += (rotDest.x - m_vRotOff.at(nIdx).x) * 0.1f;
	m_vRotOff.at(nIdx).z += (rotDest.z - m_vRotOff.at(nIdx).z) * 0.1f;

	// X向きを調整
	CObject::CorrectAngle(&m_vRotOff.at(nIdx).x, m_vRotOff.at(nIdx).x);

	// Z向きを調整
	CObject::CorrectAngle(&m_vRotOff.at(nIdx).z, m_vRotOff.at(nIdx).z);
}

//========================================================================
// 波紋のスタート位置を設定する
//========================================================================
void CLeaf::SetStartFlow(const D3DXVECTOR3 start, const D3DXVECTOR3 rot)
{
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
void CLeaf::Flow(void)
{
	if (m_nNumFlow <= 0)
	{// 波紋が立ってない
		return;
	}

	// 最も遠い頂点
	float* pLongest = new float[m_nNumFlow];
	int* pLongestLeaf = new int[m_nNumFlow];

	// 初期化
	for (int nCntStart = 0; nCntStart < m_nNumFlow; nCntStart++)
	{
		pLongest[nCntStart] = 0.0f;
		pLongestLeaf[nCntStart] = -1;
	}

	for (int nCntLeaf = 0; nCntLeaf < m_nNumUse; nCntLeaf++)
	{
		if (m_vbUpdate.at(nCntLeaf) == false)
		{// 更新されていない
			continue;
		}

		// 現在位置
		D3DXVECTOR3 posLeaf = m_vPos.at(nCntLeaf);
		D3DXCOLOR colLeaf = m_vCol.at(nCntLeaf);
		D3DXVECTOR3 rotDest = DEFAULT_VECTOR3;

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

			if (fDiff > 1.0f)
			{// 上限
				fDiff = 1.0f;
			}

			if (pLongest[nCntStart] < fLength && fDiff < 1.0f)
			{// 最も遠い距離を更新
				pLongest[nCntStart] = fLength;
				pLongestLeaf[nCntStart] = nCntLeaf;
			}

			// 距離に応じた波紋の深さ
			float fFlowCorrect = (m_vfFlow.at(nCntStart) - (FLOW_RADIUS * fLength)) * (1.0f - fDiff);

			if (fFlowCorrect < 0)
			{// 下限
				fFlowCorrect = 0.0f;
			}

			if (fFlowCorrect >= D3DX_PI * 2.0f)
			{// 一周分
				fFlowCorrect = 0.0f;

				if (pLongestLeaf[nCntStart] == nCntLeaf)
				{// 最も遠い頂点が一周した
					m_vbFinish.at(nCntStart) = true;
				}
			}

			fAverage += fFlowCorrect;		// 平均を取るために加算
		}

		// 変更値を計算
		float fChange = sinf(fAverage / (float)m_nNumFlow) * FLOW_DEPTH;

		// 角度を設定
		rotDest.x = sinf(dist.y) * cosf(m_vRot.at(nCntLeaf).y) * (fChange * 1.0f);
		rotDest.z = sinf(dist.x) * cosf(m_vRot.at(nCntLeaf).y + D3DX_PI) * (fChange * 1.0f);

		// X向きを調整
		CObject::CorrectAngle(&rotDest.x, rotDest.x);

		// Z向きを調整
		CObject::CorrectAngle(&rotDest.z, rotDest.z);

		// 角度の慣性
		m_vRotOffW.at(nCntLeaf).x += (rotDest.x - m_vRotOffW.at(nCntLeaf).x) * 0.1f;
		m_vRotOffW.at(nCntLeaf).z += (rotDest.z - m_vRotOffW.at(nCntLeaf).z) * 0.1f;

		// X向きを調整
		CObject::CorrectAngle(&m_vRotOffW.at(nCntLeaf).x, m_vRotOffW.at(nCntLeaf).x);

		// Z向きを調整
		CObject::CorrectAngle(&m_vRotOffW.at(nCntLeaf).z, m_vRotOffW.at(nCntLeaf).z);
	}

	for (int nCntStart = 0; nCntStart < m_nNumFlow; nCntStart++)
	{
		m_vfFlow.at(nCntStart) += FLOW_SPEED;
	}

	if (pLongest != nullptr)
	{// NULLチェック
		delete[] pLongest;
		pLongest = nullptr;
	}

	if (pLongestLeaf != nullptr)
	{// NULLチェック
		delete[] pLongestLeaf;
		pLongestLeaf = nullptr;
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

//=============================================================================
// リセット
//=============================================================================
void CLeaf::Reset(void)
{
	// 全部クリアする
	m_vMtxWorld.clear();
	m_vPos.clear();
	m_vRot.clear();
	m_vRotShake.clear();
	m_vRotOff.clear();
	m_vRotOffW.clear();
	m_vCol.clear();
	m_vfRadius.clear();
	m_vfShake.clear();
	m_vbUpdate.clear();
	m_vStart.clear();
	m_vNor.clear();
	m_vfFlow.clear();
	m_vbFinish.clear();
	m_nNumUse = 0;
	m_nNumFlow = 0;
}