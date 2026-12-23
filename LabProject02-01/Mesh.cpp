#include "stdafx.h"
#include "Mesh.h"
#include "GraphicsPipeline.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CPolygon::CPolygon(int nVertices)
{
	m_nVertices = nVertices;
	m_pVertices = new CVertex[nVertices];
}

CPolygon::~CPolygon()
{
	if (m_pVertices) delete[] m_pVertices;
}

void CPolygon::SetVertex(int nIndex, CVertex& vertex)
{
	if ((0 <= nIndex) && (nIndex < m_nVertices) && m_pVertices)
	{
		m_pVertices[nIndex] = vertex;
	}
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CMesh::CMesh(int nPolygons)
{
	m_nPolygons = nPolygons;
	m_ppPolygons = new CPolygon*[nPolygons];		//배열의 인덱스가 참조 주소값을 갖기에 거기다가 포인터를 하나 더 끼면 이중포인터같은 효과를 발한다.
}

CMesh::~CMesh()
{
	if (m_ppPolygons)
	{
		for (int i = 0; i < m_nPolygons; i++) if (m_ppPolygons[i]) delete m_ppPolygons[i];
		delete[] m_ppPolygons;
	}
}

void CMesh::SetPolygon(int nIndex, CPolygon *pPolygon)
{
	if ((0 <= nIndex) && (nIndex < m_nPolygons)) m_ppPolygons[nIndex] = pPolygon;
}

void Draw2DLine(HDC hDCFrameBuffer, XMFLOAT3& f3PreviousProject, XMFLOAT3& f3CurrentProject)
{
	XMFLOAT3 f3Previous = CGraphicsPipeline::ScreenTransform(f3PreviousProject);
	XMFLOAT3 f3Current = CGraphicsPipeline::ScreenTransform(f3CurrentProject);
	::MoveToEx(hDCFrameBuffer, (long)f3Previous.x, (long)f3Previous.y, NULL);
	::LineTo(hDCFrameBuffer, (long)f3Current.x, (long)f3Current.y);
}

void CMesh::Render(HDC hDCFrameBuffer)				//메쉬내의 폴리곤의 정점을 기준으로 (여기선 선으로 그리기때문에) 선의 위치가 투영사각형의 범위 여부인지 확인해서 모든 폴리곤을 그리는 작업.
{
	XMFLOAT3 f3InitialProject, f3PreviousProject;
	bool bPreviousInside = false, bInitialInside = false, bCurrentInside = false, bIntersectInside = false;

	for (int j = 0; j < m_nPolygons; j++)
	{
		int nVertices = m_ppPolygons[j]->m_nVertices;
		CVertex* pVertices = m_ppPolygons[j]->m_pVertices;

		f3PreviousProject = f3InitialProject = CGraphicsPipeline::Project(pVertices[0].m_xmf3Position);
		bPreviousInside = bInitialInside = (-1.0f <= f3InitialProject.x) && (f3InitialProject.x <= 1.0f) && (-1.0f <= f3InitialProject.y) && (f3InitialProject.y <= 1.0f);
		for (int i = 1; i < nVertices; i++)
		{
			XMFLOAT3 f3CurrentProject = CGraphicsPipeline::Project(pVertices[i].m_xmf3Position);
			bCurrentInside = (-1.0f <= f3CurrentProject.x) && (f3CurrentProject.x <= 1.0f) && (-1.0f <= f3CurrentProject.y) && (f3CurrentProject.y <= 1.0f);
			if (((0.0f <= f3CurrentProject.z) && (f3CurrentProject.z <= 1.0f)) && ((bCurrentInside || bPreviousInside))) ::Draw2DLine(hDCFrameBuffer, f3PreviousProject, f3CurrentProject);
			f3PreviousProject = f3CurrentProject;
			bPreviousInside = bCurrentInside;
		}
		if (((0.0f <= f3InitialProject.z) && (f3InitialProject.z <= 1.0f)) && ((bInitialInside || bPreviousInside))) ::Draw2DLine(hDCFrameBuffer, f3PreviousProject, f3InitialProject);
	}
}

BOOL CMesh::RayIntersectionByTriangle(XMVECTOR& xmRayOrigin, XMVECTOR& xmRayDirection, XMVECTOR v0, XMVECTOR v1, XMVECTOR v2, float* pfNearHitDistance)
{
	float fHitDistance;
	BOOL bIntersected = TriangleTests::Intersects(xmRayOrigin, xmRayDirection, v0, v1, v2, fHitDistance);
	if (bIntersected && (fHitDistance < *pfNearHitDistance)) *pfNearHitDistance = fHitDistance;

	return(bIntersected);
}

int CMesh::CheckRayIntersection(XMVECTOR& xmvPickRayOrigin, XMVECTOR& xmvPickRayDirection, float* pfNearHitDistance)
{
	int nIntersections = 0;
	bool bIntersected = m_xmOOBB.Intersects(xmvPickRayOrigin, xmvPickRayDirection, *pfNearHitDistance);
	if (bIntersected)
	{
		for (int i = 0; i < m_nPolygons; i++)
		{
			switch (m_ppPolygons[i]->m_nVertices)
			{
			case 3:
			{
				XMVECTOR v0 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[0].m_xmf3Position));
				XMVECTOR v1 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[1].m_xmf3Position));
				XMVECTOR v2 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[2].m_xmf3Position));
				BOOL bIntersected = RayIntersectionByTriangle(xmvPickRayOrigin, xmvPickRayDirection, v0, v1, v2, pfNearHitDistance);
				if (bIntersected) nIntersections++;
				break;
			}
			case 4:
			{
				XMVECTOR v0 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[0].m_xmf3Position));
				XMVECTOR v1 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[1].m_xmf3Position));
				XMVECTOR v2 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[2].m_xmf3Position));
				BOOL bIntersected = RayIntersectionByTriangle(xmvPickRayOrigin, xmvPickRayDirection, v0, v1, v2, pfNearHitDistance);
				if (bIntersected) nIntersections++;
				v0 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[0].m_xmf3Position));
				v1 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[2].m_xmf3Position));
				v2 = XMLoadFloat3(&(m_ppPolygons[i]->m_pVertices[3].m_xmf3Position));
				bIntersected = RayIntersectionByTriangle(xmvPickRayOrigin, xmvPickRayDirection, v0, v1, v2, pfNearHitDistance);
				if (bIntersected) nIntersections++;
				break;
			}
			}
		}
	}
	return(nIntersections);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CCubeMesh::CCubeMesh(float fWidth, float fHeight, float fDepth) : CMesh(6)
{
	float fHalfWidth = fWidth * 0.5f;
	float fHalfHeight = fHeight * 0.5f;
	float fHalfDepth = fDepth * 0.5f;

	CPolygon *pFrontFace = new CPolygon(4);
	pFrontFace->SetVertex(0, CVertex(-fHalfWidth, +fHalfHeight, -fHalfDepth));
	pFrontFace->SetVertex(1, CVertex(+fHalfWidth, +fHalfHeight, -fHalfDepth));
	pFrontFace->SetVertex(2, CVertex(+fHalfWidth, -fHalfHeight, -fHalfDepth));
	pFrontFace->SetVertex(3, CVertex(-fHalfWidth, -fHalfHeight, -fHalfDepth));
	SetPolygon(0, pFrontFace);

	CPolygon *pTopFace = new CPolygon(4);
	pTopFace->SetVertex(0, CVertex(-fHalfWidth, +fHalfHeight, +fHalfDepth));
	pTopFace->SetVertex(1, CVertex(+fHalfWidth, +fHalfHeight, +fHalfDepth));
	pTopFace->SetVertex(2, CVertex(+fHalfWidth, +fHalfHeight, -fHalfDepth));
	pTopFace->SetVertex(3, CVertex(-fHalfWidth, +fHalfHeight, -fHalfDepth));
	SetPolygon(1, pTopFace);

	CPolygon *pBackFace = new CPolygon(4);
	pBackFace->SetVertex(0, CVertex(-fHalfWidth, -fHalfHeight, +fHalfDepth));
	pBackFace->SetVertex(1, CVertex(+fHalfWidth, -fHalfHeight, +fHalfDepth));
	pBackFace->SetVertex(2, CVertex(+fHalfWidth, +fHalfHeight, +fHalfDepth));
	pBackFace->SetVertex(3, CVertex(-fHalfWidth, +fHalfHeight, +fHalfDepth));
	SetPolygon(2, pBackFace);

	CPolygon *pBottomFace = new CPolygon(4);
	pBottomFace->SetVertex(0, CVertex(-fHalfWidth, -fHalfHeight, -fHalfDepth));
	pBottomFace->SetVertex(1, CVertex(+fHalfWidth, -fHalfHeight, -fHalfDepth));
	pBottomFace->SetVertex(2, CVertex(+fHalfWidth, -fHalfHeight, +fHalfDepth));
	pBottomFace->SetVertex(3, CVertex(-fHalfWidth, -fHalfHeight, +fHalfDepth));
	SetPolygon(3, pBottomFace);

	CPolygon *pLeftFace = new CPolygon(4);
	pLeftFace->SetVertex(0, CVertex(-fHalfWidth, +fHalfHeight, +fHalfDepth));
	pLeftFace->SetVertex(1, CVertex(-fHalfWidth, +fHalfHeight, -fHalfDepth));
	pLeftFace->SetVertex(2, CVertex(-fHalfWidth, -fHalfHeight, -fHalfDepth));
	pLeftFace->SetVertex(3, CVertex(-fHalfWidth, -fHalfHeight, +fHalfDepth));
	SetPolygon(4, pLeftFace);

	CPolygon *pRightFace = new CPolygon(4);
	pRightFace->SetVertex(0, CVertex(+fHalfWidth, +fHalfHeight, -fHalfDepth));
	pRightFace->SetVertex(1, CVertex(+fHalfWidth, +fHalfHeight, +fHalfDepth));
	pRightFace->SetVertex(2, CVertex(+fHalfWidth, -fHalfHeight, +fHalfDepth));
	pRightFace->SetVertex(3, CVertex(+fHalfWidth, -fHalfHeight, -fHalfDepth));
	SetPolygon(5, pRightFace);

	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(fHalfWidth, fHalfHeight, fHalfDepth), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));
}

CHeartMesh::CHeartMesh(float fWidth , float fHeight , float fDepth) : CMesh(4)
{
	CPolygon* pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(fWidth,fHeight,0));
	pFace->SetVertex(1, CVertex(fWidth * 2, fHeight*(1/3),0));
	pFace->SetVertex(2, CVertex(0, fHeight * (1 / 3), 0));
	SetPolygon(0, pFace);

	CPolygon* pFace1 = new CPolygon(3);
	pFace1->SetVertex(0, CVertex(0, fHeight * (1 / 3), 0));
	pFace1->SetVertex(1, CVertex(fWidth * 2, fHeight * (1 / 3), 0));
	pFace1->SetVertex(2, CVertex(0, -fHeight, 0));
	SetPolygon(1, pFace1);

	CPolygon* pFace2 = new CPolygon(3);
	pFace2->SetVertex(0, CVertex(-fWidth * 2, fHeight * (1 / 3), 0));
	pFace2->SetVertex(1, CVertex(0, fHeight * (1 / 3), 0));
	pFace2->SetVertex(2, CVertex(0, -fHeight, 0));
	SetPolygon(2, pFace2);

	CPolygon* pFace3 = new CPolygon(3);
	pFace3->SetVertex(0, CVertex(-fWidth, fHeight, 0));
	pFace3->SetVertex(1, CVertex(0, fHeight * (1 / 3), 0));
	pFace3->SetVertex(2, CVertex(-fWidth * 2, fHeight * (1 / 3), 0));
	SetPolygon(3, pFace3);

	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(fWidth*2, fHeight, fDepth/2), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));

	/*CPolygon* pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(fWidth, fHeight, -fDepth));
	pFace->SetVertex(1, CVertex(fWidth * 2, fHeight * (1 / 3), -fDepth));
	pFace->SetVertex(2, CVertex(0, fHeight * (1 / 3), -fDepth));
	SetPolygon(4, pFace);

	CPolygon* pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0, fHeight * (1 / 3), -fDepth));
	pFace->SetVertex(1, CVertex(fWidth * 2, fHeight * (1 / 3), -fDepth));
	pFace->SetVertex(2, CVertex(0, -fHeight, -fDepth));
	SetPolygon(5, pFace);

	CPolygon* pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-fWidth * 2, fHeight * (1 / 3), -fDepth));
	pFace->SetVertex(1, CVertex(0, fHeight * (1 / 3), -fDepth));
	pFace->SetVertex(2, CVertex(0, -fHeight, -fDepth));
	SetPolygon(6, pFace);

	CPolygon* pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-fWidth, fHeight, -fDepth));
	pFace->SetVertex(1, CVertex(0, fHeight * (1 / 3), -fDepth));
	pFace->SetVertex(2, CVertex(-fWidth * 2, fHeight * (1 / 3), -fDepth));
	SetPolygon(7, pFace);*/
}

CStartMesh::CStartMesh(float fWidth, float fHeight, float fDepth) : CMesh(348) // 58개 큐브, 348개 폴리곤
{
	float fHalfWidth = fWidth * 0.5f;
	float fHalfHeight = fHeight * 0.5f;
	float fHalfDepth = fDepth * 0.5f;

	int i = 0;
	float s_x[14] = { 1.5f, 0.5f, -0.5f, -1.5f, -1.5f, -1.5f,-0.5f,0.5f,1.5f,1.5f,1.5f,0.5f,-0.5f,-1.5f}; 
	float s_y[14] = { 2.5f, 2.5f, 2.5f, 2.5f, 1.5f, 0.5f, 0.5f, 0.5f, 0.5f, -0.5f, -1.5f, -1.5f, -1.5f, -1.5f, };
	float t_x[8] = { -1.5f, -0.5f, 0.5f, 1.5f, 0,0,0,0 };
	float t_y[8] = {2.5f, 2.5f,  2.5f,  2.5f,  1.5f, 0.5f, -0.5f, -1.5f};
	float a_x[14] = { -1.5f, -0.5f, 0.5f, 1.5f, -1.5f, 1.5f, -1.5f, -0.5f, 0.5f, 1.5f, -1.5f, 1.5f, -1.5f, 1.5f };
	float a_y[14] = {2.5f, 2.5f,  2.5f,  2.5f, 1.5f, 1.5f, 0.5f, 0.5f,  0.5f,  0.5f, -0.5f, -0.5f, -1.5f, -1.5f};
	float r_x[14] = { -1.5f, -0.5f, 0.5f, 1.5f, -1.5f, 1.5f, -1.5f, -0.5f, 0.5f, 1.5f, -1.5f, 0.5f, -1.5f, 1.5f};
	float r_y[14] = { 2.5f, 2.5f,  2.5f,  2.5f, 1.5f, 1.5f, 0.5f, 0.5f,  0.5f,  0.5f, -0.5f, -0.5f, -1.5f, -1.5f };
	float x[58] = {};
	float y[58] = {};
	for (int j = 0; j < 58; j++)
	{
		if (j < 14)
		{
			x[j] = s_x[j] - 11.0f, y[j] = s_y[j];
		}
		else if (j < 22)
		{
			x[j] = t_x[j - 14] - 5.0f, y[j] = t_y[j - 14];
		}
		else if (j < 36)
		{
			x[j] = a_x[j - 22], y[j] = a_y[j - 22];
		}
		else if(j < 50)
		{
			x[j] = r_x[j - 36] +5.0f, y[j] = r_y[j - 36];
		}
		else
		{
			x[j] = t_x[j - 50] +11.0f, y[j] = t_y[j - 50];
		}
	}
		
	for (int j = 0; j < 58; j++)
	{
		CPolygon* pFrontFace = new CPolygon(4);
		pFrontFace->SetVertex(0, CVertex(-fHalfWidth+x[j], +fHalfHeight+y[j], -fHalfDepth));
		pFrontFace->SetVertex(1, CVertex(+fHalfWidth+x[j], +fHalfHeight + y[j], -fHalfDepth));
		pFrontFace->SetVertex(2, CVertex(+fHalfWidth+x[j], -fHalfHeight+y[j], -fHalfDepth));
		pFrontFace->SetVertex(3, CVertex(-fHalfWidth+x[j], -fHalfHeight+y[j], -fHalfDepth));
		SetPolygon(i++, pFrontFace);

		CPolygon* pTopFace = new CPolygon(4);
		pTopFace->SetVertex(0, CVertex(-fHalfWidth+ x[j], +fHalfHeight + y[j], +fHalfDepth));
		pTopFace->SetVertex(1, CVertex(+fHalfWidth + x[j], +fHalfHeight + y[j], +fHalfDepth));
		pTopFace->SetVertex(2, CVertex(+fHalfWidth + x[j], +fHalfHeight + y[j], -fHalfDepth));
		pTopFace->SetVertex(3, CVertex(-fHalfWidth + x[j], +fHalfHeight + y[j], -fHalfDepth));
		SetPolygon(i++, pTopFace);

		CPolygon* pBackFace = new CPolygon(4);
		pBackFace->SetVertex(0, CVertex(-fHalfWidth + x[j], -fHalfHeight + y[j], +fHalfDepth));
		pBackFace->SetVertex(1, CVertex(+fHalfWidth + x[j], -fHalfHeight + y[j], +fHalfDepth));
		pBackFace->SetVertex(2, CVertex(+fHalfWidth + x[j], +fHalfHeight + y[j], +fHalfDepth));
		pBackFace->SetVertex(3, CVertex(-fHalfWidth + x[j], +fHalfHeight + y[j], +fHalfDepth));
		SetPolygon(i++, pBackFace);

		CPolygon* pBottomFace = new CPolygon(4);
		pBottomFace->SetVertex(0, CVertex(-fHalfWidth + x[j], -fHalfHeight + y[j], -fHalfDepth));
		pBottomFace->SetVertex(1, CVertex(+fHalfWidth + x[j], -fHalfHeight + y[j], -fHalfDepth));
		pBottomFace->SetVertex(2, CVertex(+fHalfWidth + x[j], -fHalfHeight + y[j], +fHalfDepth));
		pBottomFace->SetVertex(3, CVertex(-fHalfWidth + x[j], -fHalfHeight + y[j], +fHalfDepth));
		SetPolygon(i++, pBottomFace);

		CPolygon* pLeftFace = new CPolygon(4);
		pLeftFace->SetVertex(0, CVertex(-fHalfWidth + x[j], +fHalfHeight + y[j], +fHalfDepth));
		pLeftFace->SetVertex(1, CVertex(-fHalfWidth + x[j], +fHalfHeight + y[j], -fHalfDepth));
		pLeftFace->SetVertex(2, CVertex(-fHalfWidth + x[j], -fHalfHeight + y[j], -fHalfDepth));
		pLeftFace->SetVertex(3, CVertex(-fHalfWidth + x[j], -fHalfHeight + y[j], +fHalfDepth));
		SetPolygon(i++, pLeftFace);

		CPolygon* pRightFace = new CPolygon(4);
		pRightFace->SetVertex(0, CVertex(+fHalfWidth + x[j], +fHalfHeight + y[j], -fHalfDepth));
		pRightFace->SetVertex(1, CVertex(+fHalfWidth + x[j], +fHalfHeight + y[j], +fHalfDepth));
		pRightFace->SetVertex(2, CVertex(+fHalfWidth + x[j], -fHalfHeight + y[j], +fHalfDepth));
		pRightFace->SetVertex(3, CVertex(+fHalfWidth + x[j], -fHalfHeight + y[j], -fHalfDepth));
		SetPolygon(i++, pRightFace);
	}
	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT3(22.0f, 5.0f, 3.0f), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CWallMesh::CWallMesh(float fWidth, float fHeight, float fDepth, int nSubRects) : CMesh((4 * nSubRects * nSubRects) + 2)
{
	float fHalfWidth = fWidth * 0.5f;
	float fHalfHeight = fHeight * 0.5f;
	float fHalfDepth = fDepth * 0.5f;
	float fCellWidth = fWidth * (1.0f / nSubRects);
	float fCellHeight = fHeight * (1.0f / nSubRects);
	float fCellDepth = fDepth * (1.0f / nSubRects);

	int k = 0;
	CPolygon* pLeftFace;
	for (int i = 0; i < nSubRects; i++)
	{
		for (int j = 0; j < nSubRects; j++)
		{
			pLeftFace = new CPolygon(4);
			pLeftFace->SetVertex(0, CVertex(-fHalfWidth, -fHalfHeight + (i * fCellHeight), -fHalfDepth + (j * fCellDepth)));
			pLeftFace->SetVertex(1, CVertex(-fHalfWidth, -fHalfHeight + ((i + 1) * fCellHeight), -fHalfDepth + (j * fCellDepth)));
			pLeftFace->SetVertex(2, CVertex(-fHalfWidth, -fHalfHeight + ((i + 1) * fCellHeight), -fHalfDepth + ((j + 1) * fCellDepth)));
			pLeftFace->SetVertex(3, CVertex(-fHalfWidth, -fHalfHeight + (i * fCellHeight), -fHalfDepth + ((j + 1) * fCellDepth)));
			SetPolygon(k++, pLeftFace);
		}
	}

	CPolygon* pRightFace;
	for (int i = 0; i < nSubRects; i++)
	{
		for (int j = 0; j < nSubRects; j++)
		{
			pRightFace = new CPolygon(4);
			pRightFace->SetVertex(0, CVertex(+fHalfWidth, -fHalfHeight + (i * fCellHeight), -fHalfDepth + (j * fCellDepth)));
			pRightFace->SetVertex(1, CVertex(+fHalfWidth, -fHalfHeight + ((i + 1) * fCellHeight), -fHalfDepth + (j * fCellDepth)));
			pRightFace->SetVertex(2, CVertex(+fHalfWidth, -fHalfHeight + ((i + 1) * fCellHeight), -fHalfDepth + ((j + 1) * fCellDepth)));
			pRightFace->SetVertex(3, CVertex(+fHalfWidth, -fHalfHeight + (i * fCellHeight), -fHalfDepth + ((j + 1) * fCellDepth)));
			SetPolygon(k++, pRightFace);
		}
	}

	CPolygon* pTopFace;
	for (int i = 0; i < nSubRects; i++)
	{
		for (int j = 0; j < nSubRects; j++)
		{
			pTopFace = new CPolygon(4);
			pTopFace->SetVertex(0, CVertex(-fHalfWidth + (i * fCellWidth), +fHalfHeight, -fHalfDepth + (j * fCellDepth)));
			pTopFace->SetVertex(1, CVertex(-fHalfWidth + ((i + 1) * fCellWidth), +fHalfHeight, -fHalfDepth + (j * fCellDepth)));
			pTopFace->SetVertex(2, CVertex(-fHalfWidth + ((i + 1) * fCellWidth), +fHalfHeight, -fHalfDepth + ((j + 1) * fCellDepth)));
			pTopFace->SetVertex(3, CVertex(-fHalfWidth + (i * fCellWidth), +fHalfHeight, -fHalfDepth + ((j + 1) * fCellDepth)));
			SetPolygon(k++, pTopFace);
		}
	}

	CPolygon* pBottomFace;
	for (int i = 0; i < nSubRects; i++)
	{
		for (int j = 0; j < nSubRects; j++)
		{
			pBottomFace = new CPolygon(4);
			pBottomFace->SetVertex(0, CVertex(-fHalfWidth + (i * fCellWidth), -fHalfHeight, -fHalfDepth + (j * fCellDepth)));
			pBottomFace->SetVertex(1, CVertex(-fHalfWidth + ((i + 1) * fCellWidth), -fHalfHeight, -fHalfDepth + (j * fCellDepth)));
			pBottomFace->SetVertex(2, CVertex(-fHalfWidth + ((i + 1) * fCellWidth), -fHalfHeight, -fHalfDepth + ((j + 1) * fCellDepth)));
			pBottomFace->SetVertex(3, CVertex(-fHalfWidth + (i * fCellWidth), -fHalfHeight, -fHalfDepth + ((j + 1) * fCellDepth)));
			SetPolygon(k++, pBottomFace);
		}
	}

	CPolygon* pFrontFace = new CPolygon(4);
	pFrontFace->SetVertex(0, CVertex(-fHalfWidth, +fHalfHeight, -fHalfDepth));
	pFrontFace->SetVertex(1, CVertex(+fHalfWidth, +fHalfHeight, -fHalfDepth));
	pFrontFace->SetVertex(2, CVertex(+fHalfWidth, -fHalfHeight, -fHalfDepth));
	pFrontFace->SetVertex(3, CVertex(-fHalfWidth, -fHalfHeight, -fHalfDepth));
	SetPolygon(k++, pFrontFace);

	CPolygon* pBackFace = new CPolygon(4);
	pBackFace->SetVertex(0, CVertex(-fHalfWidth, -fHalfHeight, +fHalfDepth));
	pBackFace->SetVertex(1, CVertex(+fHalfWidth, -fHalfHeight, +fHalfDepth));
	pBackFace->SetVertex(2, CVertex(+fHalfWidth, +fHalfHeight, +fHalfDepth));
	pBackFace->SetVertex(3, CVertex(-fHalfWidth, +fHalfHeight, +fHalfDepth));
	SetPolygon(k++, pBackFace);

	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(fHalfWidth, fHalfHeight, fHalfDepth), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
// 

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CAirplaneMesh::CAirplaneMesh(float fWidth, float fHeight, float fDepth) : CMesh(24)
{
	float fx = fWidth*0.5f, fy = fHeight*0.5f, fz = fDepth*0.5f;

	float x1 = fx * 0.2f, y1 = fy * 0.2f, x2 = fx * 0.1f, y3 = fy * 0.3f, y2 = ((y1 - (fy - y3)) / x1)*x2 + (fy - y3);
	int i = 0;

	//Upper Plane
	CPolygon *pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(2, CVertex(0.0f, 0.0f, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(1, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(+fx, -y3, -fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, -fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, -fz));
	SetPolygon(i++, pFace);

	//Lower Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(0.0f, 0.0f, +fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(0.0f, 0.0f, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(-fx, -y3, +fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, +fz));
	SetPolygon(i++, pFace);

	//Right Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(1, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(2, CVertex(+x2, +y2, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(2, CVertex(+x2, +y2, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(+x2, +y2, +fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+fx, -y3, -fz));
	pFace->SetVertex(1, CVertex(+x2, +y2, +fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, +fz));
	SetPolygon(i++, pFace);

	//Back/Right Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(+fx, -y3, -fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(+fx, -y3, +fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(0.0f, 0.0f, +fz));
	SetPolygon(i++, pFace);

	//Left Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(2, CVertex(-x2, +y2, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(-x2, +y2, -fz));
	pFace->SetVertex(2, CVertex(-x2, +y2, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(-x2, +y2, -fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(-fx, -y3, -fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, +fz));
	SetPolygon(i++, pFace);

	//Back/Left Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(0.0f, 0.0f, +fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(-fx, -y3, +fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, -fz));
	SetPolygon(i++, pFace);

	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(fx, fy, fz), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));
}

CAxisMesh::CAxisMesh(float fWidth, float fHeight, float fDepth) : CMesh(3)
{
	float fHalfWidth = fWidth * 0.5f;
	float fHalfHeight = fHeight * 0.5f;
	float fHalfDepth = fDepth * 0.5f;

	CPolygon* pxAxis = new CPolygon(2);
	pxAxis->SetVertex(0, CVertex(-fHalfWidth, 0.0f, 0.0f));
	pxAxis->SetVertex(1, CVertex(+fHalfWidth, 0.0f, 0.0f));
	SetPolygon(0, pxAxis);

	CPolygon* pyAxis = new CPolygon(2);
	pyAxis->SetVertex(0, CVertex(0.0f, -fHalfWidth, 0.0f));
	pyAxis->SetVertex(1, CVertex(0.0f, +fHalfWidth, 0.0f));
	SetPolygon(1, pyAxis);

	CPolygon* pzAxis = new CPolygon(2);
	pzAxis->SetVertex(0, CVertex(0.0f, 0.0f, -fHalfWidth));
	pzAxis->SetVertex(1, CVertex(0.0f, 0.0f, +fHalfWidth));
	SetPolygon(2, pzAxis);
}

CShieldMesh::CShieldMesh(float fWidth, float fHeight, float fDepth) : CMesh(32)
{
	int j = 0;
	for (int i = 0; i < 8; i++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(0, fHeight , 0));
		pFace->SetVertex(1, CVertex(fWidth* cos(2 * 3.14159265 * 1 / 8 )*cos(2 * 3.14159265 * i / 8),fHeight* sin(2 * 3.14159265 * 1 / 8), fDepth*cos(2 * 3.14159265 * 1 / 8)*sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * (i +1)/ 8), fHeight  * sin(2 * 3.14159265 * 1 / 8), fDepth * cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * (i+1) / 8)));
		SetPolygon(j++, pFace);
	}
	for (int i = 0; i < 8; i++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(fWidth * sin(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), fHeight  * cos(2 * 3.14159265 * 1 / 8), fDepth * sin(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * i / 8), 0, fDepth * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * (i + 1) / 8), 0, fDepth * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(j++, pFace);
	}
	for (int i = 0; i < 8; i++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(0, -fHeight, 0));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), -fHeight * sin(2 * 3.14159265 * 1 / 8), fDepth * cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * (i + 1) / 8), -fHeight * sin(2 * 3.14159265 * 1 / 8), fDepth * cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(j++, pFace);
	}
	for (int i = 0; i < 8; i++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(fWidth * sin(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), -fHeight * cos(2 * 3.14159265 * 1 / 8), fDepth * sin(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * i / 8), 0, fDepth * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * (i + 1) / 8), 0, fDepth * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(j++, pFace);
	}
	
	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(fWidth, fHeight, fDepth), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));
}



CPShieldMesh::CPShieldMesh(float fWidth, float fHeight, float fDepth) : CMesh(56)
{
	int i = 0;
	for (int j = 0; j < 8; j++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(0, fHeight, 0));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), fHeight * sin(2 * 3.14159265 * 1 / 8), fDepth *6* cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * (i + 1) / 8), fHeight * sin(2 * 3.14159265 * 1 / 8), fDepth * 6 * cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(i++, pFace);
	}
	for (int j = 0; j < 8; j++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(fWidth * sin(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), fHeight * cos(2 * 3.14159265 * 1 / 8), fDepth * 6 * sin(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * i / 8), 0, fDepth * 6 * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * (i + 1) / 8), 0, fDepth * 6 * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(i++, pFace);
	}
	for (int j = 0; j < 8; j++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(0, -fHeight, 0));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), -fHeight * sin(2 * 3.14159265 * 1 / 8), fDepth * 6 * cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * (i + 1) / 8), -fHeight * sin(2 * 3.14159265 * 1 / 8), fDepth * 6 * cos(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(i++, pFace);
	}
	for (int j = 0; j < 8; j++)
	{
		CPolygon* pFace = new CPolygon(3);
		pFace->SetVertex(0, CVertex(fWidth * sin(2 * 3.14159265 * 1 / 8) * cos(2 * 3.14159265 * i / 8), -fHeight * cos(2 * 3.14159265 * 1 / 8), fDepth * 6 * sin(2 * 3.14159265 * 1 / 8) * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(1, CVertex(fWidth * cos(2 * 3.14159265 * i / 8), 0, fDepth * 6 * sin(2 * 3.14159265 * i / 8)));
		pFace->SetVertex(2, CVertex(fWidth * cos(2 * 3.14159265 * (i + 1) / 8), 0, fDepth * 6 * sin(2 * 3.14159265 * (i + 1) / 8)));
		SetPolygon(i++, pFace);
	}
	float fx = fWidth * 0.5f, fy = fHeight * 0.5f, fz = fDepth * 0.5f;

	float x1 = fx * 0.2f, y1 = fy * 0.2f, x2 = fx * 0.1f, y3 = fy * 0.3f, y2 = ((y1 - (fy - y3)) / x1) * x2 + (fy - y3);

	//Upper Plane
	CPolygon* pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(2, CVertex(0.0f, 0.0f, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(1, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(+fx, -y3, -fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, -fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, -fz));
	SetPolygon(i++, pFace);

	//Lower Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(0.0f, 0.0f, +fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(0.0f, 0.0f, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(-fx, -y3, +fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, +fz));
	SetPolygon(i++, pFace);

	//Right Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(1, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(2, CVertex(+x2, +y2, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(2, CVertex(+x2, +y2, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x2, +y2, -fz));
	pFace->SetVertex(1, CVertex(+x2, +y2, +fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+fx, -y3, -fz));
	pFace->SetVertex(1, CVertex(+x2, +y2, +fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, +fz));
	SetPolygon(i++, pFace);

	//Back/Right Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(+fx, -y3, -fz));
	pFace->SetVertex(2, CVertex(+fx, -y3, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(+fx, -y3, +fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, -fz));
	pFace->SetVertex(2, CVertex(+x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(+x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(0.0f, 0.0f, +fz));
	SetPolygon(i++, pFace);

	//Left Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(0.0f, +(fy + y3), -fz));
	pFace->SetVertex(2, CVertex(-x2, +y2, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, +(fy + y3), +fz));
	pFace->SetVertex(1, CVertex(-x2, +y2, -fz));
	pFace->SetVertex(2, CVertex(-x2, +y2, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(-x2, +y2, -fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x2, +y2, +fz));
	pFace->SetVertex(1, CVertex(-fx, -y3, -fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, +fz));
	SetPolygon(i++, pFace);

	//Back/Left Plane
	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(0.0f, 0.0f, +fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(0.0f, 0.0f, -fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(-x1, -y1, -fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(-x1, -y1, +fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, +fz));
	SetPolygon(i++, pFace);

	pFace = new CPolygon(3);
	pFace->SetVertex(0, CVertex(-x1, -y1, -fz));
	pFace->SetVertex(1, CVertex(-fx, -y3, +fz));
	pFace->SetVertex(2, CVertex(-fx, -y3, -fz));
	SetPolygon(i++, pFace);

	m_xmOOBB = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(6, 6, 6), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));

}
void CAxisMesh::Render(HDC hDCFrameBuffer)
{
	XMFLOAT3 f3PreviousProject = CGraphicsPipeline::Project(m_ppPolygons[0]->m_pVertices[0].m_xmf3Position);
	XMFLOAT3 f3CurrentProject = CGraphicsPipeline::Project(m_ppPolygons[0]->m_pVertices[1].m_xmf3Position);
	HPEN hPen = ::CreatePen(PS_SOLID, 0, RGB(255, 0, 0));
	HPEN hOldPen = (HPEN)::SelectObject(hDCFrameBuffer, hPen);
	::Draw2DLine(hDCFrameBuffer, f3PreviousProject, f3CurrentProject);
	::SelectObject(hDCFrameBuffer, hOldPen);
	::DeleteObject(hPen);

	f3PreviousProject = CGraphicsPipeline::Project(m_ppPolygons[1]->m_pVertices[0].m_xmf3Position);
	f3CurrentProject = CGraphicsPipeline::Project(m_ppPolygons[1]->m_pVertices[1].m_xmf3Position);
	hPen = ::CreatePen(PS_SOLID, 0, RGB(0, 0, 255));
	hOldPen = (HPEN)::SelectObject(hDCFrameBuffer, hPen);
	::Draw2DLine(hDCFrameBuffer, f3PreviousProject, f3CurrentProject);
	::SelectObject(hDCFrameBuffer, hOldPen);
	::DeleteObject(hPen);

	f3PreviousProject = CGraphicsPipeline::Project(m_ppPolygons[2]->m_pVertices[0].m_xmf3Position);
	f3CurrentProject = CGraphicsPipeline::Project(m_ppPolygons[2]->m_pVertices[1].m_xmf3Position);
	hPen = ::CreatePen(PS_SOLID, 0, RGB(0, 255, 0));
	hOldPen = (HPEN)::SelectObject(hDCFrameBuffer, hPen);
	::Draw2DLine(hDCFrameBuffer, f3PreviousProject, f3CurrentProject);
	::SelectObject(hDCFrameBuffer, hOldPen);
	::DeleteObject(hPen);
}


