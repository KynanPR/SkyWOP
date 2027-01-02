#pragma once
#include "GameObject.h"
#include "Player.hpp"


class PlayerLimb :
    public GameObject
{
/// Public Methods ///
public:
    // No default constructor as we need the parent Player
    PlayerLimb() = delete;

    enum class LimbType;
    PlayerLimb(const Player& parentPlayer, const LimbType type);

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
/// Private Data ///
private:

};

