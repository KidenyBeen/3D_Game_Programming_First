#pragma once

#include "Mesh.h"
#include "Camera.h"

class CGameObject
{
public:
	CGameObject() { }
	virtual ~CGameObject();

public:
	bool						m_bActive = true;		//오브젝트 active 상태 
	bool						m_moveActive = true;	//오브젝트가 독자적으로 움직일 수있을때.
	bool						m_TargetActive = true;	//플레이어가 생존해 있다면 ture, 죽었다면 false

	CMesh*						m_pMesh = NULL;
	XMFLOAT4X4					m_xmf4x4World = Matrix4x4::Identity();	//월드변환행렬로 게임오브젝트가 갖고있는 월드 포지션, 회전값을 모두 포함한다. 월드 좌표 정점 = 모델 좌표 정점 * 월드 변환 행렬.

	BoundingOrientedBox			m_xmOOBB = BoundingOrientedBox();		//obb 박스 월드 좌표계 기준

	CGameObject*				m_pObjectCollided = NULL;								//충돌시에 다른 오브젝트를 포인터로 받아 들인다.
	DWORD						m_dwDefaultColor = RGB(255, 0, 0);
	DWORD						m_dwColor = RGB(255, 0, 0);

	XMFLOAT3					m_xmf3MovingDirection = XMFLOAT3(0.0f, 0.0f, 1.0f);
	XMFLOAT3					m_xmTargetDirection = XMFLOAT3(0.0f, 0.0f, 0.0f);						//적이 player를 향하는 방향. ==> 평행이동으로만 구현할 예정.
	XMFLOAT3					m_xmTargetPosition = XMFLOAT3(0.0f, 0.0f, 0.0f);			//플레이어의 위치 값을 받아오기 위해서


	float						m_fMovingSpeed = 0.0f;																//움직임
	float						m_fMovingRange = 0.0f;

public:
	void SetActive(bool bActive) { m_bActive = bActive; }
	void SetMesh(CMesh *pMesh) { m_pMesh = pMesh; if (pMesh) pMesh->AddRef(); }	//메쉬의 참조를 추가한다. 참조 레퍼런스가 0이면 메쉬가 사라진다.

	void SetDefaultColor(DWORD dwColor) { m_dwColor = m_dwDefaultColor = dwColor; }
	void SetColor(DWORD dwColor) { m_dwColor = dwColor; }

	void SetRotationTransform(XMFLOAT4X4 *pmxf4x4Transform);

	void SetPosition(float x, float y, float z);
	void SetPosition(XMFLOAT3& xmf3Position);

	void SetMovingDirection(XMFLOAT3& xmf3MovingDirection) { m_xmf3MovingDirection = Vector3::Normalize(xmf3MovingDirection); }
	void SetMovingSpeed(float fSpeed) { m_fMovingSpeed = fSpeed; }
	void SetMovingRange(float fRange) { m_fMovingRange = fRange; }

	void MoveStrafe(float fDistance = 1.0f);
	void MoveUp(float fDistance = 1.0f);
	void MoveForward(float fDistance = 1.0f);
	void Move(XMFLOAT3& vDirection, float fSpeed);

	void Rotate(float fPitch = 10.0f, float fYaw = 10.0f, float fRoll = 10.0f);
	void Rotate(XMFLOAT3& xmf3Axis, float fAngle);

	XMFLOAT3 GetPosition();
	XMFLOAT3 GetLook();
	XMFLOAT3 GetUp();
	XMFLOAT3 GetRight();

	void LookTo(XMFLOAT3& xmf3LookTo, XMFLOAT3& xmf3Up);
	void LookAt(XMFLOAT3& xmf3LookAt, XMFLOAT3& xmf3Up);

	void UpdateBoundingBox();

	void Render(HDC hDCFrameBuffer, XMFLOAT4X4* pxmf4x4World, CMesh* pMesh);

	virtual void OnUpdateTransform() { }
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);

	void GenerateRayForPicking(XMVECTOR& xmvPickPosition, XMMATRIX& xmmtxView, XMVECTOR& xmvPickRayOrigin, XMVECTOR& xmvPickRayDirection);
	int PickObjectByRayIntersection(XMVECTOR& xmPickPosition, XMMATRIX& xmmtxView, float* pfHitDistance);
};

class CRotatingObject : public CGameObject
{
public:
	CRotatingObject();
	virtual ~CRotatingObject();

	XMFLOAT3					m_xmf3RotationAxis = XMFLOAT3(0.0f, 1.0f, 0.0f);
	float						m_fRotationSpeed = 0.0f;

	void SetRotationAxis(XMFLOAT3& xmf3RotationAxis) { m_xmf3RotationAxis = Vector3::Normalize(xmf3RotationAxis); }
	void SetRotationSpeed(float fSpeed) { m_fRotationSpeed = fSpeed; }

	virtual void Animate(float fElapsedTime);
};

class CBulletObject : public CRotatingObject
{
public:
	CBulletObject(float fEffectiveRange);
	virtual ~CBulletObject();

public:
	virtual void Animate(float fElapsedTime);

	float						m_fBulletEffectiveRange = 50.0f;			//움직일 수 있는 거리 ==> 여기 값은 안쓰이는데?
	float						m_fMovingDistance = 0.0f;					//여기다가 현재 움직인 거리를 fDistans를 프레임단위로 늘려서 집어넣어서 늘려줄꺼임.
	float						m_fRotationAngle = 0.0f;
	XMFLOAT3					m_xmf3FirePosition = XMFLOAT3(0.0f, 0.0f, 1.0f);

	float						m_fElapsedTimeAfterFire = 0.0f;
	float						m_fLockingDelayTime = 0.3f;
	float						m_fLockingTime = 10.0f;

	bool						playerorAnime = true;
	CGameObject* m_pLockedObject = NULL;

	void SetFirePosition(XMFLOAT3 xmf3FirePosition);
	void Reset();
};
class CExplosiveObject : public CRotatingObject
{
public:
	CExplosiveObject();
	virtual ~CExplosiveObject();

	float						m_fBulletEffectiveRange = 150.0f;	//==> 여기 값이 반영 된다.
	CBulletObject*			m_ppBullets[10];
	
	BoundingBox			m_bbox = BoundingBox(center,extents);
	bool						m_bBlowingUp = false;

	XMFLOAT4X4					m_pxmf4x4Transforms[EXPLOSION_DEBRISES];

	float						m_fElapsedTimesB = 0.0f;											//발사 관련해서 작동하는 시간 타이머.
	float						m_fireDelay = 4.0f;													//4초 간격으로 발사.

	float						m_fElapsedTimes = 0.0f;					//시작 시간을 만들어서 비교해서
	float						m_fDuration = 2.0f;						//2 초동안 효과가 나오겠금.
	float						m_fExplosionSpeed = 10.0f;
	float						m_fExplosionRotation = 720.0f;


	
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);

public:
	static CMesh*				m_pExplosionMesh;												//
	static XMFLOAT3				m_pxmf3SphereVectors[EXPLOSION_DEBRISES];		//움직이는 방향을 랜덤으로 만들어서 여기다가 저장.
	XMFLOAT3 center = XMFLOAT3(0.0f, 0.0f,0.0f);
	//XMFLOAT3 extents = XMFLOAT3(150.0f, 150.0f, 150.0f);
	XMFLOAT3 extents = XMFLOAT3(0.0f, 0.0f, 0.0f);

	static void PrepareExplosion();
};

class CWallsObject : public CGameObject
{
public:
	CWallsObject();
	virtual ~CWallsObject();

public:
	BoundingOrientedBox			m_xmOOBBPlayerMoveCheck = BoundingOrientedBox();
	XMFLOAT4					m_pxmf4WallPlanes[6];

	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);
};


class CAxisObject : public CGameObject
{
public:
	CAxisObject() { }
	virtual ~CAxisObject() { }

	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);
};

class StartObject :public CRotatingObject	//Start 문구 찍어낼 오브젝트.
{
public:
	StartObject();
	virtual ~StartObject();


};

class CHeartObject : public CRotatingObject	//HP 관련 회복 아이템
{
public:
	CHeartObject();
	virtual ~CHeartObject();
};
//class ShieldObject : public CGameObject
//{
//public:
//	ShieldObject();
//	virtual void Animate(float fElapsedTime);
//	virtual ~ShieldObject();
//	
//};