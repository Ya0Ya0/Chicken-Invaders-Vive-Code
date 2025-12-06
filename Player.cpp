#include "Player.h"

Player::Player(int screenWidth, int screenHeight) {
    radius = 20.0f;
    defaultSpeed = 300.0f; // Save this value
    Reset(screenWidth, screenHeight);
}

void Player::Reset(int screenWidth, int screenHeight) {
    position = {screenWidth / 2.0f, screenHeight - 100.0f};
    speed = defaultSpeed;
    lives = 3; // Start with 3 lives
}

void Player::Update(float dt, int screenWidth) {
    if (IsKeyDown(KEY_LEFT))  position.x -= speed * dt;
    if (IsKeyDown(KEY_RIGHT)) position.x += speed * dt;
    if (IsKeyDown(KEY_UP))    position.y -= speed * dt;
    if (IsKeyDown(KEY_DOWN))  position.y += speed * dt;

    if (position.x < 0) position.x = 0;
    if (position.x > screenWidth) position.x = screenWidth;
}

void Player::IncreaseSpeed(float amount) {
    speed += amount;
    if (speed > 600.0f) speed = 600.0f;
}

void Player::Draw(Texture2D texture) {
    float drawX = position.x - texture.width / 2.0f;
    float drawY = position.y - texture.height / 2.0f;
    DrawTexture(texture, (int)drawX, (int)drawY, WHITE);
}