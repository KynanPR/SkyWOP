#pragma once
#include "GameObject.h"
#include <vector>

// Number of limbs the player has
constexpr size_t LIMB_COUNT = 4;

// Forward declarations
class PlayerLimb;

/// <summary>
/// Player class that handles the in game player
/// </summary>
class Player :
    public GameObject
{
/// Public Methods ///
public:
    Player();

    // Should only ever have one player so delete copy constructors
    Player (const Player&) = delete;
    Player& operator=(const Player&) = delete;

    void Render() override;

    void HandleKeyboardInput(const char key);


/// Private Methods ///
private:
    void InitLimbs();

/// Public Data ///
public:


/// Private Data ///
private:
    // Player limbs will be reserved to LIMB_COUNT on player instatiation
    std::vector<PlayerLimb> mLimbs;

};

