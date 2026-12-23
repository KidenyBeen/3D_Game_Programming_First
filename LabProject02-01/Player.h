#pragma once

#include "GameObject.h"
#include "Camera.h"

class CPlayer : public CGameObject
{
public:
	CPlayer();
	virtual ~CPlayer();

public:
	XMFLOAT3					m_xmf3Position = XMFLOAT3(0.0f, 0.0f, 0.0f);		//플레이어의 위치는 행렬보다 직접 벡터값을 가지고 월드변환행렬로 바꿔서 계산해주는게 수월해서 이렇게 해뒀다.
	XMFLOAT3					m_xmf3Right = XMFLOAT3(1.0f, 0.0f, 0.0f);
	XMFLOAT3					m_xmf3Up = XMFLOAT3(0.0f, 1.0f, 0.0f);
	XMFLOAT3					m_xmf3Look = XMFLOAT3(0.0f, 0.0f, 1.0f);

	XMFLOAT3					m_xmf3CameraOffset = XMFLOAT3(0.0f, 0.0f, 0.0f);		//플레이어의 뒤로 얼마나 카메라가 떨어져있는지
	XMFLOAT3					m_xmf3Velocity = XMFLOAT3(0.0f, 0.0f, 0.0f);

	float						fElapsedTimes = 0;

	float						m_fFriction = 125.0f;
	int							m_playerHP = 5;					//플레이어 체력
	bool						m_playerHurtDelay = false;		//플레이어 체력 다는거 딜레이 값
	float           			m_fPitch = 0.0f;
	float           			m_fYaw = 0.0f;
	float           			m_fRoll = 0.0f;

	float						m_fElapsedTimes = 0.0f;		//쉴드 켜지는 시간 제어
	float						alivedelTime = 3.0f;			//쉴드 켜지는 시간
	bool						ShieldActive = false;			//쉴드 여부.

	CCamera*					m_pCamera = NULL;
private:
	CAirplaneMesh* pAirplaneMesh = new CAirplaneMesh(6.0f, 6.0f, 1.0f);
	//CShieldMesh* pAirplaneMesh = new CShieldMesh(6.0f, 6.0f, 1.0f);

public:
	void SetPosition(float x, float y, float z);
	void SetRotation(float x, float y, float z);

	void LookAt(XMFLOAT3& xmf3LookAt, XMFLOAT3& xmf3Up);

	void Move(DWORD dwDirection, float fDistance);
	void Move(XMFLOAT3& xmf3Shift, bool bUpdateVelocity);
	void Move(float x, float y, float z);

	void Rotate(float fPitch = 0.0f, float fYaw = 0.0f, float fRoll = 0.0f);

	void SetCameraOffset(XMFLOAT3& xmf3CameraOffset);

	void Update(float fTimeElapsed = 0.016f);

	virtual void OnUpdateTransform();
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);

	void SetCamera(CCamera* pCamera) { m_pCamera = pCamera; }
	CCamera* GetCamera() { return(m_pCamera); }
};

#define BULLETS					50

class CAirplanePlayer : public CPlayer
{
public:
	CAirplanePlayer();
	virtual ~CAirplanePlayer();

	float						m_fBulletEffectiveRange = 150.0f;	//==> 여기 값이 반영 된다.
	CBulletObject*				m_ppBullets[BULLETS];

	void FireBullet(CGameObject* pLockedObject);

	virtual void OnUpdateTransform();
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);
};

class ShieldObject : public CGameObject
{
public:
	ShieldObject();
	float m_fElapsedTimes = 0.0f;
	float alivedelTime = 3.0f;
	virtual void Animate(float fElapsedTime, CPlayer* cc);
	virtual ~ShieldObject();
	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);
};

