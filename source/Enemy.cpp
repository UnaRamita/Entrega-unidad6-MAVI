#include "Enemy.h"
#include <cmath>

static constexpr float GRAVITY = 500.0f;
static constexpr float FLOOR_Y_OFFSET = 30.0f;

Enemy::Enemy(EnemyType t, Vector2 startPos, Vector2 startVel, bool circleShape) {
    type = t;
    pos = startPos;
    vel = startVel;
    isCircle = circleShape;
    alive = true;

    tex = nullptr;
    scale = 1.0f;

    if (isCircle) {
        radius = 18.0f;
    }
    else {
        rect = { pos.x, pos.y, 40.0f, 30.0f };
    }
}

void Enemy::SetTexture(const Texture2D* texture, float drawScale) {
    tex = texture;
    scale = drawScale;

    if (tex && tex->id != 0) {
        float w = tex->width * scale;
        float h = tex->height * scale;

        if (isCircle) {
            float d = (w > h) ? w : h;
            radius = d * 0.5f;
        }
        else {
            rect = { pos.x, pos.y, w, h };
        }
    }
}

void Enemy::Update(float dt) {
    if (!alive) return;

    float floorY = GetScreenHeight() - FLOOR_Y_OFFSET;

    switch (type) {
    case EnemyType::MRU_HORIZONTAL:
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;
        break;

        /*  //este no me gusto
    case EnemyType::MRUV_FALLING:
        vel.y += GRAVITY * dt;
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;
        break;
        */
    case EnemyType::BOUNCING:
        vel.y += GRAVITY * dt;
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;

        if (pos.y + radius >= floorY) {
            pos.y = floorY - radius;
            vel.y *= -0.25f; // rebote con pérdida, podria sacarlo no me termina de convencer o capaz lo bajo un poco
        }
        break;
    }
    if (!isCircle) {
        rect.x = pos.x - rect.width * 0.5f;
        rect.y = pos.y - rect.height * 0.5f;
    }
}

void Enemy::Draw() const {
    if (!alive) return;

    if (tex && tex->id != 0) {
        float w = tex->width * scale;
        float h = tex->height * scale;
        Vector2 drawPos = { pos.x - w * 0.5f, pos.y - h * 0.5f };
        DrawTextureEx(*tex, drawPos, 0.0f, scale, WHITE);
    }
}
//para saber si el enemigo ya se fue
bool Enemy::EscapedLeft() const {
    if (!alive) return false;
    return pos.x < -120.0f;
}
//chequea colicion de circulo (la bala) contra rectangulo, algunos enemigos
static bool CircleVsRect(Vector2 c, float r, Rectangle rec) {
    float closestX = (c.x < rec.x) ? rec.x : (c.x > rec.x + rec.width ? rec.x + rec.width : c.x);
    float closestY = (c.y < rec.y) ? rec.y : (c.y > rec.y + rec.height ? rec.y + rec.height : c.y);

    float dx = c.x - closestX;
    float dy = c.y - closestY;
    return (dx * dx + dy * dy) <= r * r;
}
//este lo hace con los circulos y sino manda a circlevsrect
bool Enemy::CollidesWithCircle(Vector2 cPos, float cRadius) const {
    if (!alive) return false;

    if (isCircle) {
        float dx = cPos.x - pos.x;
        float dy = cPos.y - pos.y;
        float rr = (cRadius + radius);
        return (dx * dx + dy * dy) <= rr * rr;
    }
    return CircleVsRect(cPos, cRadius, rect);
}
