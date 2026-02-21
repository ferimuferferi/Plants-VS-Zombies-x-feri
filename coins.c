#include "coins.h"
#include "ui.h" // برای دسترسی به متغیرهای مراحل (I, II, III)
#include "music.h"

#define MAX_COINS 6

static CoinEntity coins[MAX_COINS];

extern int playerCoins;
extern int currentLevel;
extern Texture2D coin;

void InitCoinsForLevel() {
    for (int i = 0; i < MAX_COINS; i++) {
        coins[i].active = false;
        coins[i].pos = (Vector2){0.0f, 0.0f};
    }
}

void SpawnCoinAtPosition(float x, float y) {
    for (int i = 0; i < MAX_COINS; i++) {
        if (!coins[i].active) {
            coins[i].pos = (Vector2){x, y};
            coins[i].active = true;
            break;
        }
    }
}

void UpdateCoins(float dt, Vector2 mouse) {
    (void)dt;
    for (int i = 0; i < MAX_COINS; i++) {
        if (!coins[i].active) continue;

        Rectangle r = { coins[i].pos.x, coins[i].pos.y, coin.width * 0.5f, coin.height * 0.5f };

        if (CheckCollisionPointRec(mouse, r) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            coins[i].active = false;
            playerCoins++;
            PlayPointSound();
        }
    }
}

void DrawCoins() {
    for (int i = 0; i < MAX_COINS; i++) {
        if (!coins[i].active) continue;
        DrawTextureEx(coin, coins[i].pos, 0.0f, 0.5f, WHITE);
    }
}
