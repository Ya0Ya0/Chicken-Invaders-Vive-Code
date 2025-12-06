#include "raylib.h"
#include <vector>
#include <algorithm>
#include <cstdio>
#include "Player.h"
#include "Projectile.h"
#include "Chicken.h"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Chicken Invaders: Final Version");
    SetTargetFPS(60);

    Player player(screenWidth, screenHeight);

    std::vector<Projectile> bullets;
    std::vector<Chicken> chickens;

    // --- GAME STATE VARIABLES ---
    bool gameOver = false;
    int score = 0;
    int wave = 1;
    float difficultyMultiplier = 1.0f;

    // --- SPAWN TIMER ---
    float spawnTimer = 0.0f;
    float spawnInterval = 15.0f;
    bool initialSpawnDone = false;

    // --- TEXTURES (With Resize/Fixes) ---
    Image shipImg = LoadImage("Pl.png");
    Image chickenImg = LoadImage("Ck.png");
    ImageResize(&shipImg, 60, 60);
    ImageResize(&chickenImg, 60, 60);
    ImageColorReplace(&shipImg, WHITE, BLANK);
    ImageColorReplace(&chickenImg, WHITE, BLANK);
    Texture2D shipSprite = LoadTextureFromImage(shipImg);
    Texture2D chickenSprite = LoadTextureFromImage(chickenImg);
    UnloadImage(shipImg);
    UnloadImage(chickenImg);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // ==========================================================
        // GAMEPLAY STATE
        // ==========================================================
        if (!gameOver) {

            // --- 1. SPAWNING LOGIC ---
            spawnTimer += dt;
            if (spawnTimer >= spawnInterval || !initialSpawnDone) {
                spawnTimer = 0.0f;

                if (initialSpawnDone) {
                    wave++;
                    difficultyMultiplier += 0.1f;
                    player.IncreaseSpeed(20.0f);
                }
                initialSpawnDone = true;

                // FORMULA: Increase spawns by 1 every wave (5, 6, 7...)
                int amountToSpawn = 5 + (wave - 1);

                for(int i = 0; i < amountToSpawn; i++) {
                    float startX = (float)GetRandomValue(50, screenWidth - 50);
                    float startY = (float)GetRandomValue(-200, -50);

                    Vector2 vel;
                    vel.x = (float)GetRandomValue(-100, 100);
                    vel.y = (float)GetRandomValue(50, 150);
                    vel.x *= difficultyMultiplier;
                    vel.y *= difficultyMultiplier;

                    chickens.emplace_back(startX, startY, vel);
                }
            }

            // --- 2. UPDATE ENTITIES ---
            player.Update(dt, screenWidth);

            if (IsKeyPressed(KEY_SPACE)) {
                bullets.emplace_back(player.position.x, player.position.y - 20);
            }

            // Update Bullets
            for (size_t i = 0; i < bullets.size(); i++) {
                bullets[i].Update(dt);
                if (!bullets[i].active) {
                    bullets[i] = bullets.back();
                    bullets.pop_back();
                    i--;
                }
            }

            // Update Chickens
            for (size_t i = 0; i < chickens.size(); i++) {
                chickens[i].Update(dt);
                if (!chickens[i].active) {
                    chickens[i] = chickens.back();
                    chickens.pop_back();
                    i--;
                }
            }

            // --- 3. COLLISIONS ---

            // A. Bullet vs Chicken
            for (auto &bullet : bullets) {
                for (auto &chicken : chickens) {
                    if (CheckCollisionCircles(bullet.position, bullet.radius, chicken.position, chicken.radius)) {
                        bullet.active = false;
                        chicken.active = false;
                        score += 100 * wave;
                    }
                }
            }

            // B. Player vs Chicken (NEW)
            for (auto &chicken : chickens) {
                if (CheckCollisionCircles(player.position, player.radius, chicken.position, chicken.radius)) {
                    chicken.active = false; // Destroy the chicken that hit us
                    player.lives--;         // Lose a life

                    if (player.lives <= 0) {
                        gameOver = true;
                    }
                }
            }
        }
        // ==========================================================
        // GAME OVER STATE
        // ==========================================================
        else {
            if (IsKeyPressed(KEY_R)) {
                // RESTART LOGIC
                gameOver = false;
                score = 0;
                wave = 1;
                difficultyMultiplier = 1.0f;
                spawnTimer = 0.0f;
                initialSpawnDone = false;

                // Clear all entities
                chickens.clear();
                bullets.clear();

                // Reset Player
                player.Reset(screenWidth, screenHeight);
            }
        }

        // ==========================================================
        // DRAW PHASE
        // ==========================================================
        BeginDrawing();
        ClearBackground(BLACK);

        if (!gameOver) {
            // Draw Game
            player.Draw(shipSprite);
            for (auto &chicken : chickens) chicken.Draw(chickenSprite);
            for (auto &bullet : bullets) bullet.Draw();

            // UI
            DrawText(TextFormat("SCORE: %05i", score), 10, 10, 20, YELLOW);
            DrawText(TextFormat("LIVES: %i", player.lives), 10, 35, 20, RED);
            DrawText(TextFormat("WAVE: %i", wave), screenWidth/2 - 40, 10, 20, GREEN);
        }
        else {
            // Draw Game Over Screen
            DrawText("GAME OVER", screenWidth/2 - 100, screenHeight/2 - 50, 40, RED);
            DrawText(TextFormat("Final Score: %i", score), screenWidth/2 - 80, screenHeight/2, 20, WHITE);
            DrawText("Press 'R' to Restart", screenWidth/2 - 110, screenHeight/2 + 40, 20, LIGHTGRAY);
        }

        EndDrawing();
    }

    UnloadTexture(chickenSprite);
    UnloadTexture(shipSprite);
    CloseWindow();
    return 0;
}