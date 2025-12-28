#pragma once
#include "raylib.h"
#include "Player.h"
#include "HUD.h"
#include "Projectile.h"
#include "Enemy.h"
#include <vector>

class Game {
private:
    //tamaño de ventana
    int screenW = 800;
    int screenH = 600;
    //jugador
    Player player;
    HUD hud;
    //enemigos
    std::vector<Enemy> enemies;
    std::vector<Projectile> projectiles;
    //esto es para el hud
    int score = 0;
    int lives = 3;

    // Texturas
    Texture2D bgTex{};
    Texture2D turretBaseTex{};
    Texture2D turretBarrelTex{};
    Texture2D bulletTex{};
    Texture2D enemyCircleTex{};
    Texture2D enemyRectTex{};
    
    void SpawnEnemies();
    void ProcessEvents(float dt);
    void Update(float dt);
    void DrawG();

public:
    Game() = default;
    void Init();
    void Run();
};

