#include "PlayerLimb.hpp"
#include "WindowUtils.h"
#include "D3D.h"
#include "GeometryBuilder.h"

constexpr WorldValues kDefaultLimbValues[LIMB_COUNT] = {
    // ArmLeft defaults
    WorldValues{
        Position(0.5f, 0.25f, 0.5f),
        Rotation(0.f, -0.3f, 0.f),
        Scale(-0.25f)
    },
    // ArmRight defaults
    WorldValues{
        Position(0.5f, 0.25f,  -0.5f),
		Rotation(0.f, 0.3f, 0.f),
		Scale(-0.25f)
	},
	// LegLeft defaults
	WorldValues{
		Position(-0.5f,  0.25f, 0.5f),
		Rotation(0.f, 0.3f, 0.f),
		Scale(-0.25f)
	},
	// LegRight defaults
	WorldValues{
		Position(-0.5f, 0.25f,  -0.5f),
        Rotation(0.f, -0.3f, 0.f),
        Scale(-0.25f)
    },
};

PlayerLimb::PlayerLimb(const Player& parentPlayer, const LimbType type) :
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

	//constexpr Vector3 defaultPosition = { 0.f, -0.5f, 1.f };
	//constexpr Vector3 defaultRotation = { 0.f, 0.f, 0.f };
	//constexpr Vector3 defaultScale = { 0.5f, 0.5f, 0.5f };
	const unsigned typeAsInt = static_cast<unsigned>(type);
	GameObject::SetPosition(kDefaultLimbValues[typeAsInt].position);
	GameObject::SetRotation(kDefaultLimbValues[typeAsInt].rotation); 
	GameObject::SetScale(kDefaultLimbValues[typeAsInt].scale); 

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
	// Create limbs, on of each type
	for (size_t i = 0; i < LIMB_COUNT; ++i) {
		gameObjects.emplace_back(PlayerLimb(parentPlayer, static_cast<LimbType>(i)));
	}
}