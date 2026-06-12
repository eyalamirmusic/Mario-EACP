#pragma once

// ----- Jump-arc and fall math shared by Player and Minion

namespace JumpPhysics
{
// ----- Tuning constants for the rising arc.
constexpr float ApexThreshold = 0.75f;  // fraction of the arc past which speed decays faster
constexpr float RiseDecayFast = 0.972f; // per-frame speed multiplier past the apex
constexpr float RiseDecaySlow = 0.986f; // per-frame speed multiplier before the apex
constexpr float MinRiseSpeed = 2.5f;    // rising speed is never allowed below this

// ----- One frame of the rising arc: decays the speed (faster near the apex)
//       and advances the travelled distance. Returns the pixels to move up.
inline int
    riseStep(float& currentJumpSpeed, float& currentJumpDistance, float jumpDistance)
{
    int step = (int) currentJumpSpeed;
    currentJumpDistance += (float) step;

    currentJumpSpeed *=
        (currentJumpDistance / jumpDistance > ApexThreshold ? RiseDecayFast
                                                            : RiseDecaySlow);

    if (currentJumpSpeed < MinRiseSpeed)
    {
        currentJumpSpeed = MinRiseSpeed;
    }

    return step;
}

// ----- One frame of fall acceleration, clamped to maxFallSpeed.
//       Returns the updated speed.
inline float
    fallStep(float& currentFallingSpeed, float maxFallSpeed, float acceleration)
{
    currentFallingSpeed *= acceleration;

    if (currentFallingSpeed > maxFallSpeed)
    {
        currentFallingSpeed = maxFallSpeed;
    }

    return currentFallingSpeed;
}
} // namespace JumpPhysics
