#ifndef SUN_H
#define SUN_H

#include "raylib.h"
#include "ui.h"
#define maxSun 1000

// sun
typedef struct {
    Vector2 pos;
    float speed;
    bool onScreen;
    bool ground;
    float endY;
} Sun;

void InitSuns();
void UpdateSuns(float dt, Vector2 mouse, int *currentSunCount);
void DrawSuns(Texture2D sun_img);
int* GetSunCount();
void DrawSunForSunFlower (int x, int y);
int* GetSunCount();


#endif
