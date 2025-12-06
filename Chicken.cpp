//
// Created by v4nde on 12/5/2025.
//

#include "Chicken.h"

// Constructor
Chicken::Chicken(float x, float y, Vector2 startVelocity) {
    position = {x, y};
    velocity = startVelocity; // Apply the random trajectory
    radius = 25.0f;
    active = true;
}

void Chicken::Update(float dt) {
    if (!active) return;

    // Move based on velocity vector
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    // Optional Cleanup: If it falls way below screen (e.g., > 1000px), deactivate
    if (position.y > 1000) {
        active = false;
    }
}

void Chicken::Draw(Texture2D texture) {
    if (!active) return;

    // Raylib draws textures from the top-left corner.
    // We want to draw it centered on our position.
    float drawX = position.x - texture.width / 2.0f;
    float drawY = position.y - texture.height / 2.0f;

    DrawTexture(texture, (int)drawX, (int)drawY, WHITE);

    // Optional: Draw a red circle outline for debugging hitboxes
    // DrawCircleLines(position.x, position.y, radius, RED);
}