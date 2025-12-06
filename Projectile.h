//
// Created by v4nde on 12/5/2025.
//
#include "raylib.h"
#ifndef PROJECTILE_H
#define PROJECTILE_H



class Projectile {
public:
    Vector2 position;
    float speed;
    bool active;
    float radius;

    // Constructor
    Projectile(float x, float y);

    void Update(float dt);

    void Draw();
};



#endif //PROJECTILE_H
