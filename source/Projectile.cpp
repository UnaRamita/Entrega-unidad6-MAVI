#include "Projectile.h"
#include <cmath>

static constexpr float GRAVITY = 500.0f;

void Projectile::SetTexture(const Texture2D* texture, float drawScale) {
    tex = texture;
    scale = drawScale;

    // Si hay textura, ajusto radio al tamaño visual el si hay textura es por que primero lo probe con bolas y lo use para debug con la textura cuando no me la toma (la escribi mal xD)
    if (tex && tex->id != 0) {
        float w = tex->width * scale;
        float h = tex->height * scale;
        float d = (w > h) ? w : h;
        radius = d * 0.5f;
    }
}
//disparo
void Projectile::Shoot(Vector2 start, float angleDeg, float power) {
    active = true;
    pos = start;

    float rad = angleDeg * DEG2RAD;
    vel.x = cosf(rad) * power;
    vel.y = -sinf(rad) * power;
}
//aca se actualiza todo
void Projectile::Update(float dt) {
    if (!active) return;

    // gravedad en Y
    vel.y += GRAVITY * dt;

    pos.x += vel.x * dt;
    pos.y += vel.y * dt;

    // Si sale de pantalla se borra
    if (pos.x < -100 || pos.x > GetScreenWidth() + 100 ||
        pos.y < -200 || pos.y > GetScreenHeight() + 200) {
        active = false;
    }
}
//aca se dibuja despes del update
void Projectile::Draw() const {
    if (!active) return;

    if (tex && tex->id != 0) {
        float w = tex->width * scale;
        float h = tex->height * scale;
        Vector2 drawPos = { pos.x - w * 0.5f, pos.y - h * 0.5f };
        DrawTextureEx(*tex, drawPos, 0.0f, scale, WHITE);
    }
}
