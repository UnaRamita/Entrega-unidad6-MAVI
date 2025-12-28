#pragma once
#include "raylib.h"

class Projectile {
private:
    Vector2 pos{};
    Vector2 vel{};
    float radius = 6.0f;
    bool active = false;

    const Texture2D* tex = nullptr;
    float scale = 1.0f;

public:
    Projectile() = default;

    void SetTexture(const Texture2D* texture, float drawScale = 1.0f);
    void Shoot(Vector2 start, float angleDeg, float power);
    void Update(float dt);

    void Draw() const;

    bool IsActive() const { return active; }
    void Deactivate() { active = false; }

    Vector2 GetPos() const { return pos; }
    float GetRadius() const { return radius; }
};
