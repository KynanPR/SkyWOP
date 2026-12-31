#include "PlayerLimb.hpp"
#include "WindowUtils.h"
#include "D3D.h"
#include "GeometryBuilder.h"

PlayerLimb::PlayerLimb(const Player& parentPlayer) :
	GameObject()	
{
	GameObject::asht = "Limb";
	using namespace DirectX::SimpleMath;
	
	GameObject::SetParent(parentPlayer);

	MyD3D& d3d = WinUtil::Get().GetD3D();
	// Get or build the limb mesh
	Mesh& limbMesh = d3d.GetMeshMgr().GetMesh("box"); // Limb is box for the moment
	GameObject::Initialise(limbMesh);

	// Set default values
	constexpr Vector3 defaultPosition = { 0.f, -0.5f, 1.f };
	constexpr Vector3 defaultRotation = { 0.f, 0.f, 0.f };
	constexpr Vector3 defaultScale = { 0.5f, 0.5f, 0.5f };
	GameObject::SetPosition(defaultPosition);
	GameObject::SetScale(defaultScale);
	GameObject::SetRotation(defaultRotation);

	// Set up material
	constexpr char* defaultTextureFile = "test.dds";
	Material mat = GameObject::GetMesh().GetSubMesh(0).material;
	mat.gfxData.Set(Vector4(0.5, 0.5, 0.5, 1), Vector4(1, 1, 1, 0), Vector4(1, 1, 1, 1));
	mat.pTextureRV = d3d.GetCache().LoadTexture(&d3d.GetDevice(), std::string(defaultTextureFile));
	mat.texture = std::string(defaultTextureFile);
	GameObject::SetOverrideMat(mat);
}

void PlayerLimb::InitLimbs(std::vector<GameObject>& gameObjects, const Player& parentPlayer)
{
	// Just one for testing right now
	gameObjects.emplace_back(PlayerLimb(parentPlayer));
}