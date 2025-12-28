#include "Game.h"
#include <algorithm>

void Game::Init() {
    InitWindow(screenW, screenH, "Operacion: Furia Cinetica");
    SetTargetFPS(60);

    // Cargar texturas
    bgTex = LoadTexture("Assets/Background/Background.png");
    turretBaseTex = LoadTexture("Assets/Player/Base.png");
    turretBarrelTex = LoadTexture("Assets/Player/Barrel.png");
    bulletTex = LoadTexture("Assets/Player/Bullet.png");
    enemyCircleTex = LoadTexture("Assets/Enemy/Enemy C.png");
    enemyRectTex = LoadTexture("Assets/Enemy/Enemy R.png");

    // Inicializar jugador
    player.Init({ 80.0f, (float)screenH - 80.0f });
    player.SetTextures(&turretBaseTex, &turretBarrelTex, 1.0f);

    // Crear enemigos iniciales
    SpawnEnemies();
}
//spawneo de enemigos
void Game::SpawnEnemies() {
    enemies.clear();

    enemies.emplace_back(EnemyType::MRU_HORIZONTAL, Vector2{ 900, 100 }, Vector2{ -120, 0 }, false);
    enemies.back().SetTexture(&enemyRectTex, 1.0f);

    enemies.emplace_back(EnemyType::MRU_HORIZONTAL, Vector2{ 750, 200 }, Vector2{ -100, 0 }, false);
    enemies.back().SetTexture(&enemyRectTex, 1.0f);

    enemies.emplace_back(EnemyType::BOUNCING, Vector2{ 700, 50 }, Vector2{ -60, 0 }, true);
    enemies.back().SetTexture(&enemyCircleTex, 1.0f);
}
//llama inputs y lso disparos
void Game::ProcessEvents(float dt) {
    player.ProcessInput(dt);
    player.TryShoot(dt, projectiles, &bulletTex, 1.0f);
}
// aca se realizan todos los cambios 
void Game::Update(float dt) {
    // Actualizar proyectiles
    for (auto& p : projectiles)
        p.Update(dt);

    // Eliminar proyectiles inactivos
    projectiles.erase(
        std::remove_if(projectiles.begin(), projectiles.end(),
            [](const Projectile& p) { return !p.IsActive(); }),
        projectiles.end()
    );

    // Actualizar enemigos
    for (auto& e : enemies) {
        e.Update(dt);
        if (e.IsAlive() && e.EscapedLeft()) {
            e.Kill();
            lives--;
        }
    }

    // Colisiones proyectil enemigo
    for (auto& p : projectiles) {
        if (!p.IsActive()) continue;

        for (auto& e : enemies) {
            if (!e.IsAlive()) continue;

            if (e.CollidesWithCircle(p.GetPos(), p.GetRadius())) {
                e.Kill();
                p.Deactivate();
                score += 10;
                break;
            }
        }
    }
}
//es bastante descriptivo pero aca se dibuja todo despues del update
void Game::DrawG() {
    BeginDrawing();

    if (bgTex.id != 0)
        DrawTexture(bgTex, 0, 0, WHITE);
    else
        ClearBackground(BLACK);

    // Dibujar entidades
    player.Draw();

    for (auto& e : enemies)
        e.Draw();

    for (auto& p : projectiles)
        p.Draw();

    // HUD
    int enemiesLeft = 0;
    for (const auto& e : enemies)
        if (e.IsAlive()) enemiesLeft++;
    hud.Draw(
        player.GetAngle(),
        player.GetPower(),
        score,
        lives,
        enemiesLeft
    );
    if (enemiesLeft == 0 && lives > 0) {
        DrawText("VICTORIA: derribaste a todos!", screenW / 2 - 180, screenH / 2 - 20, 24, LIME);
    }
    if (lives <= 0) {
        DrawText("DERROTA: te quedaste sin vidas", screenW / 2 - 200, screenH / 2 - 20, 24, RED);
    }


    DrawText("SPACE: disparar | Flechas: angulo/potencia",
        10, screenH - 28, 18, RAYWHITE);

    EndDrawing();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        ProcessEvents(dt);
        Update(dt);
        DrawG();
    }

    // Liberar recursos
    if (bgTex.id) UnloadTexture(bgTex);
    if (turretBaseTex.id) UnloadTexture(turretBaseTex);
    if (turretBarrelTex.id) UnloadTexture(turretBarrelTex);
    if (bulletTex.id) UnloadTexture(bulletTex);
    if (enemyCircleTex.id) UnloadTexture(enemyCircleTex);
    if (enemyRectTex.id) UnloadTexture(enemyRectTex);

    CloseWindow();
}
