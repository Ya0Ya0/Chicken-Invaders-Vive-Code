#ifndef CHICKEN_H
#define CHICKEN_H
#include "raylib.h"

class Chicken {
public:
    Vector2 position;
    Vector2 velocity; // Changed: Controls 2D movement
    float radius;
    bool active;

public:
    // Constructor: Now takes velocity
    Chicken(float x, float y, Vector2 startVelocity);

    // Removed screenWidth (no longer needed for bouncing)
    void Update(float dt);

    void Draw(Texture2D texture); // New
};

#endif //CHICKEN_H