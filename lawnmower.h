#ifndef LAWNMOWER_H
#define LAWNMOWER_H

#include "raylib.h"
#define rows 5

typedef struct {
    bool active;
    Rectangle rect;
    bool usedOnce;
    int row;
    float speed;
} Lawnmower;

extern Lawnmower lawnmowers[rows];

void InitLawnmower ();
void UpdateLawnmower (float dt, Texture2D img);


#endif