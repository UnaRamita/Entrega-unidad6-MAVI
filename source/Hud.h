#pragma once
#include "raylib.h"

class HUD {
public:
    void Draw(float angleDeg, float power, int score, int lives, int enemiesLeft) const;
};
