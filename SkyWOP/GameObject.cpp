#include "FX.h"
#include "Gameobject.h"
#include "WindowUtils.h"
#include "Mesh.h"

void GameObject::Initialise(const std::string& meshFileName)
{
	MyD3D& d3d = WinUtil::Get().GetD3D();

}



void GameObject::SetUp(const std::string& meshFileName, const DirectX::SimpleMath::Vector3& position, const DirectX::SimpleMath::Vector3& scale, const DirectX::SimpleMath::Vector3& rotation)
{
	Initialise(meshFileName);
	SetPosition(position);
	SetScale(scale);
	SetRotation(rotation);
}

void GameObject::SetUp(const std::string& meshFileName, const DirectX::SimpleMath::Vector3 position, const float scale, const DirectX::SimpleMath::Vector3& rotation)
{
	SetUp(meshFileName, position, DirectX::SimpleMath::Vector3(scale, scale, scale), rotation);
}

void GameObject::Initialise(const Mesh& mesh)
{
	using namespace DirectX::SimpleMath;
	mpMesh = &mesh;
	mPosition = Vector3(0, 0, 0);
	mScale = Vector3(1, 1, 1);
	mRotation = Vector3(0, 0, 0);
}

void GameObject::SetUp(const Mesh& mesh, const DirectX::SimpleMath::Vector3& position, const DirectX::SimpleMath::Vector3& scale, const DirectX::SimpleMath::Vector3& rotation)
{
	Initialise(mesh);
	SetPosition(position);
	SetScale(scale);
	SetRotation(rotation);
}

void GameObject::SetUp(const Mesh& mesh, const DirectX::SimpleMath::Vector3& position, const float scale, const DirectX::SimpleMath::Vector3& rotation)
{
	SetUp(mesh, position, DirectX::SimpleMath::Vector3(scale, scale, scale), rotation);
}

void GameObject::Render()
{
	WinUtil::Get().GetD3D().GetFX().Render(*this);
}

const DirectX::SimpleMath::Vector3 GameObject::GetPositionGlobal() const
{
	if (mHasParent) {
		// mPosition is relative to parent
		return mpParent->GetPositionGlobal() + mPosition;
	}
	else
	{
		// No parent, so mPosition is global position
		return mPosition;
	}
}

const DirectX::SimpleMath::Vector3& GameObject::GetPosition() const
{
	return mPosition;
}

const DirectX::SimpleMath::Vector3 GameObject::GetScaleGlobal() const
{
	if (mHasParent) {
		// mScale is relative to parent
		return mpParent->GetScaleGlobal() + mScale;
	}
	else
	{
		// No parent, so mScale is global scale
		return mScale;
	}
}

const DirectX::SimpleMath::Vector3& GameObject::GetScale() const
{
	return mScale;
}

const DirectX::SimpleMath::Vector3 GameObject::GetRotationGlobal() const
{
	if (mHasParent) {
		// mRotation is relative to parent
		return mpParent->GetRotationGlobal() + mRotation;
	}
	else
	{
		// No parent, so mRotation is global rotation
		return mRotation;
	}
}

const DirectX::SimpleMath::Vector3& GameObject::GetRotation() const
{
	return mRotation;
}

const Mesh& GameObject::GetMesh() const
{
	assert(mpMesh);
	return *mpMesh;
}

DirectX::SimpleMath::Matrix GameObject::GetWorldMatrix() const
{
	using namespace DirectX::SimpleMath;
	const Vector3& globalRotation = GetRotationGlobal();
	Matrix worldMatrix = 
		Matrix::CreateScale(GetScaleGlobal())
		* Matrix::CreateRotationX	(globalRotation.x	)
		* Matrix::CreateRotationY	(globalRotation.y	)
		* Matrix::CreateRotationZ	(globalRotation.z	)
		* Matrix::CreateTranslation(GetPositionGlobal());
	return worldMatrix;
}



const Material& GameObject::GetOverrideMat() const
{
	return mOverrideMaterial;
}

void GameObject::SetUseOverrideMat(bool newUseState)
{
	assert(mhasOverrideMaterial);
	mUseOverrideMat = newUseState;
	
}

void GameObject::SetOverrideMat(const Material& newOverrideMat, const bool useOverrideMat)
{
	mOverrideMaterial = newOverrideMat;
	mhasOverrideMaterial = true;
	mUseOverrideMat = useOverrideMat;
}

void GameObject::SetParent(const GameObject& newParent)
{
	mpParent = &newParent;
	mHasParent = true;
}

void GameObject::ClearParent()
{
	mpParent = nullptr;
	mHasParent = false;
}

