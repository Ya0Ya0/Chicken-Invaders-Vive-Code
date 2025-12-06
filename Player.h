#ifndef PLAYER_H
#define PLAYER_H
#include "raylib.h"

class Player {
public:
    Vector2 position;
    float radius;
    int lives; // NEW: Track lives

private:
    float speed;
    float defaultSpeed; // NEW: Remember starting speed for resets

public:
    Player(int screenWidth, int screenHeight);

    void Update(float dt, int screenWidth);
    void Draw(Texture2D texture);
    void IncreaseSpeed(float amount);
    
    // NEW: Helper to reset player for a new game
    void Reset(int screenWidth, int screenHeight);
};

#endif //PLAYER_H