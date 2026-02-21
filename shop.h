#ifndef SHOP_H
#define SHOP_H

#include "raylib.h"
#include <stdio.h>

extern int playerCoins;
extern int shovelCount;
extern int hypnoCount;
extern int potatoMineCount;
extern bool battlePassEnabled;
extern bool battlePassBought;


extern Texture2D shopBG;
extern Texture2D coin;
extern Texture2D shovel;
extern Texture2D hypno;
extern Texture2D potato_mine_img;


void HandleShopScreen(Vector2 mouse);
void SaveGame();
void LoadGame();

#endif
