#include "sun.h"
#include "music.h"
#include <stdio.h>
#include <stdlib.h>

extern int currentLevel;
extern int sunCount;
static Sun suns[maxSun];
static float sunSpawnTimer = 0.0f;
static float sunStillTime[maxSun];
//#define endHeight GetRandomValue((165 + 3 * 175), (165 + 5 * 175 - 10))
#define endHeight ((165 + 3 * 175) + rand() % (( 2 * 175 - 10) + 1))

void InitSuns(void)
{
    for (int i = 0; i < maxSun; i++) {
        suns[i].onScreen = false;
        suns[i].ground = false;
        suns[i].speed = 0.0f;
        suns[i].pos = (Vector2){0,0};
        suns[i].endY = 0;
        sunStillTime[i] = 0.0f;
    }
    sunSpawnTimer = 0.0f;
}

void UpdateSuns(float dt, Vector2 mouse, int *currentSunCount)
{
    // In level 3, no sky suns should spawn
    if (currentLevel != III) {
        sunSpawnTimer += dt;
        if (sunSpawnTimer >= 9.0f) {
            sunSpawnTimer = 0.0f;
            for (int i = 0; i < maxSun; i++) {
                if (!suns[i].onScreen) {
                    suns[i].onScreen = true;
                    suns[i].ground = false;
                    suns[i].speed = 100.0f;
                    //suns[i].pos = (Vector2){ (float)GetRandomValue(300, 1000), 0.0f };
                    suns[i].pos = (Vector2){ (float) (300 + rand() % 701), 0.0f };
                    sunStillTime[i] = 0.0f;
                    suns[i].endY = endHeight;

                    sunStillTime[i] = 0.0f;
                    break;
                }
            }
        }
    }

    for (int i = 0; i < maxSun; i++) {
        if (!suns[i].onScreen) continue;

        if (!suns[i].ground) {
            suns[i].pos.y += suns[i].speed * dt;
            if (suns[i].pos.y >= suns[i].endY) {
                suns[i].pos.y = suns[i].endY;
                suns[i].ground = true;
                suns[i].speed = 0.0f;
                sunStillTime[i] = 0.0f;
            }
        } else {
            sunStillTime[i] += dt;
            if (sunStillTime[i] >= 9.0f) {
                suns[i].onScreen = false;
            }
        }

        Rectangle sunRect = {
                suns[i].pos.x - (50.0f * 0.5f),
                suns[i].pos.y - (50.0f * 0.5f),
                50.0f,
                50.0f
        };

        if (CheckCollisionPointRec(mouse, sunRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (currentSunCount != NULL) {
                *currentSunCount += 25;
            }
            suns[i].onScreen = false;
            PlayPointSound();
        }
    }
}

void DrawSuns(Texture2D sun_img)
{
    for (int i = 0; i < maxSun; i++) {
        if (!suns[i].onScreen) continue;
        DrawTextureEx(sun_img,
                      (Vector2){ suns[i].pos.x - (sun_img.width * 0.5f) / 2.0f,
                                 suns[i].pos.y - (sun_img.height * 0.5f) / 2.0f },
                      0.0f,
                      0.5f,
                      WHITE);
    }
}

void DrawSunForSunFlower (int x, int y) {
    for (int i = 0; i < maxSun; i++) {
        if (!suns[i].onScreen) {
            suns[i].onScreen = true;
            suns[i].pos = (Vector2){ (float)x, (float)y };
            suns[i].endY = (float)y;
            suns[i].speed = 0;

            sunStillTime[i] = 0.0f;

            break;
        }
    }
}

int* GetSunCount(void)
{
    return &sunCount;
}