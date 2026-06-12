#pragma once

#include <string>

class Renderer;

// ----- Vertical movement phase shared by the player and the minions
enum class JumpState
{
    Grounded = 0,
    Rising = 1,
    Falling = 2,
};
