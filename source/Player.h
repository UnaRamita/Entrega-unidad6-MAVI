#pragma once
#include "raylib.h"
#include "Projectile.h"
#include <vector>

class Player {
private:
    Vector2 basePos{ 80.0f, 520.0f };
    float angleDeg = 45.0f;
    float power = 320.0f;

    // Cooldown
    float shootCooldown = 0.5f;
    float shootTimer = 0.0f;

    // Texturas (inyectadas por Game)
    const Texture2D* baseTex = nullptr;
    const Texture2D* turretTex = nullptr;
    float turretScale = 1.0f;

public:
    Player() = default;

    void Init(Vector2 fixedPos);
    void SetTextures(const Texture2D* baseTexture, const Texture2D* turretTexture, float scale = 1.0f);

    void ProcessInput(float dt);
    void TryShoot(float dt,
        std::vector<Projectile>& projectiles,
        const Texture2D* bulletTex,
        float bulletScale);

    void Draw() const;

    float GetAngle() const { return angleDeg; }
    float GetPower() const { return power; }
    Vector2 GetMuzzlePos() const;
};
