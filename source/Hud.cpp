#include "HUD.h"

void HUD::Draw(float angleDeg, float power, int score, int lives, int enemiesLeft) const {
    DrawText(TextFormat("Angulo: %.1f", angleDeg), 10, 10, 20, RAYWHITE);
    DrawText(TextFormat("Potencia: %.0f", power), 10, 35, 20, RAYWHITE);
    DrawText(TextFormat("Puntaje: %d", score), 10, 60, 20, RAYWHITE);
    DrawText(TextFormat("Vidas: %d", lives), 10, 85, 20, RAYWHITE);

    DrawText(TextFormat("Enemigos: %d", enemiesLeft), 10, 110, 20, RAYWHITE);
}
