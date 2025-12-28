#include "Player.h"
#include <cmath>

void Player::Init(Vector2 fixedPos) {
    basePos = fixedPos;
}

void Player::SetTextures(const Texture2D* baseTexture, const Texture2D* turretTexture, float scale) {
    baseTex = baseTexture;
    turretTex = turretTexture;
    turretScale = scale;
}

void Player::ProcessInput(float dt) {
    // Timer para cooldown
    shootTimer += dt;

    // ángulo
    if (IsKeyDown(KEY_UP)) angleDeg += 80.0f * dt;    // ajustá si querés
    if (IsKeyDown(KEY_DOWN)) angleDeg -= 80.0f * dt;

    // potencia
    if (IsKeyDown(KEY_RIGHT)) power += 350.0f * dt;   // ajustá si querés
    if (IsKeyDown(KEY_LEFT))  power -= 350.0f * dt;

    if (angleDeg < 5.0f) angleDeg = 5.0f;
    if (angleDeg > 85.0f) angleDeg = 85.0f;

    if (power < 50.0f) power = 50.0f;
    if (power > 900.0f) power = 900.0f;
}

Vector2 Player::GetMuzzlePos() const {
    float rad = angleDeg * DEG2RAD;
    Vector2 dir = { cosf(rad), -sinf(rad) };

    // largo del cañón
    float barrelLen = 50.0f;
    if (turretTex && turretTex->id != 0) {
        barrelLen = (turretTex->height * turretScale) * 0.95f;
        // OJO: tu textura apunta ARRIBA: el "largo" real suele ser el alto.
    }

    return { basePos.x + dir.x * barrelLen, basePos.y + dir.y * barrelLen };
}

void Player::TryShoot(float dt,
    std::vector<Projectile>& projectiles,
    const Texture2D* bulletTex,
    float bulletScale) {
    (void)dt;

    if (IsKeyPressed(KEY_SPACE) && shootTimer >= shootCooldown) {
        Projectile p;
        p.SetTexture(bulletTex, bulletScale);
        p.Shoot(GetMuzzlePos(), angleDeg, power);
        projectiles.push_back(p);

        shootTimer = 0.0f;
    }
}

void Player::Draw() const {
    // Base
    if (baseTex && baseTex->id != 0) {
        Vector2 baseDraw = {
            basePos.x - (baseTex->width * 0.5f),
            basePos.y - (baseTex->height * 0.5f)
        };
        DrawTextureV(*baseTex, baseDraw, WHITE);
    }
    else {
        DrawCircleV(basePos, 12.0f, DARKGREEN);
    }

    // Cañón
    if (turretTex && turretTex->id != 0) {
        Rectangle src = { 0, 0, (float)turretTex->width, (float)turretTex->height };

        float w = turretTex->width * turretScale;
        float h = turretTex->height * turretScale;

        // Si tu textura apunta ARRIBA, el “0° visual” es arriba.
        // Tu lógica de ángulo: 0° = derecha, 90° = arriba (por el -sinf).
        // Entonces el rot correcto para la textura "arriba" es: rot = angleDeg - 90
        float rot = angleDeg - 90.0f;

        Rectangle dst = { basePos.x, basePos.y, w, h };

        // Pivote: pediste (22,48) en textura 44x76 (y querés ese eje)
        // OJO: origin está en unidades "dst" (escaladas). Lo pasamos escalado:
        Vector2 origin = { 22.0f * turretScale, 48.0f * turretScale };

        DrawTexturePro(*turretTex, src, dst, origin, -rot, WHITE);
    }
    else {
        float rad = angleDeg * DEG2RAD;
        Vector2 dir = { cosf(rad), -sinf(rad) };
        Vector2 end = { basePos.x + dir.x * 50.0f, basePos.y + dir.y * 50.0f };
        DrawLineEx(basePos, end, 6.0f, GREEN);
    }
}
