#ifndef COINS_H
#define COINS_H

#include "raylib.h"

// تعریف ساختار سکه
typedef struct {
    Vector2 pos;
    bool active;
} CoinEntity;

// توابع
void InitCoinsForLevel();
void SpawnCoinAtPosition(float x, float y);
void UpdateCoins(float dt, Vector2 mouse);
void DrawCoins();

#endif
