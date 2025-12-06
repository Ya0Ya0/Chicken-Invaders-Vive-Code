//
// Created by v4nde on 12/5/2025.
//
#include "Projectile.h"

Projectile :: Projectile(float x, float y){
    position = {x, y};
    speed = 500.0f;
    active = true;
    radius = 5.0f;
}
void Projectile :: Draw() {
    if (active) {
        DrawCircleV(position, radius, YELLOW);
    }
}
void Projectile :: Update(float dt) {
    if (active) {
        position.y -= speed * dt;
        // Deactivate if it goes off-screen
        if (position.y < 0) active = false;
    }
}