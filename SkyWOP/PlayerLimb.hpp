#pragma once
#include "GameObject.h"
#include "Player.hpp"

// Number of limbs the player has
constexpr size_t LIMB_COUNT = 4;

class PlayerLimb :
    public GameObject
{
/// Public Methods ///
public:
    // No default constructor as we need the parent Player
    PlayerLimb() = delete;

    enum class LimbType;
    PlayerLimb(const Player& parentPlayer, const LimbType type);

    static void InitLimbs(std::vector<GameObject>& gameObjects, const Player& parentPlayer);

/// Private Methods ///
private:
/// Public Data ///
public:
    // Types of limb
    enum class LimbType {
        ArmLeft,
        ArmRight,
        LegLeft,
        LegRight
    };

    std::string asht = "PlayerLimb";
/// Private Data ///
private:

};

