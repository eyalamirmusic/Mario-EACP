#pragma once

// ----- Jump-arc and fall math shared by Player and Minion

namespace JumpPhysics
{
// ----- One frame of the rising arc: decays the speed (faster near the apex)
//       and advances the travelled distance. Returns the pixels to move up.
inline int
    riseStep(float& currentJumpSpeed, float& currentJumpDistance, float jumpDistance)
{
    int step = (int) currentJumpSpeed;
    currentJumpDistance += (float) step;

    currentJumpSpeed *=
        (currentJumpDistance / jumpDistance > 0.75f ? 0.972f : 0.986f);

    if (currentJumpSpeed < 2.5f)
    {
        currentJumpSpeed = 2.5f;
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
