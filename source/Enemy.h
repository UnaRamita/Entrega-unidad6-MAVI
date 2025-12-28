#pragma once
#include "raylib.h"
//tipos de enemigos
enum class EnemyType {
    MRU_HORIZONTAL,
    //MRUV_FALLING,
    BOUNCING
};

class Enemy {
private:

    EnemyType type;

    Vector2 pos{};
    Vector2 vel{};
    bool alive = true;

    bool isCircle = true;
    float radius = 18.0f;
    Rectangle rect{};

    const Texture2D* tex = nullptr;
    float scale = 1.0f;

public:
    Enemy(EnemyType t, Vector2 startPos, Vector2 startVel, bool circleShape);

    void SetTexture(const Texture2D* texture, float drawScale = 1.0f);

    void Update(float dt);
    void Draw() const;

    bool IsAlive() const { return alive; }
    void Kill() { alive = false; }

    bool EscapedLeft() const;
    bool CollidesWithCircle(Vector2 cPos, float cRadius) const;
};
