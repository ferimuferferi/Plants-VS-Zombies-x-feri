#ifndef UI_H
#define UI_H

#include "raylib.h"

// --- ENUMS ---
typedef enum GameScreen { MENU, LEVEL_SELECT, SHOP, GAME } GameScreen;
typedef enum GameLevel { I, II, III, IV} GameLevel;
typedef enum GameState { GAMESTART, GAMEPAUSE, GAMEEND } GameState;

// button
typedef struct {
    Rectangle rect;
    const char *text;
    bool hovered;
} Button;

void DrawButton(Button b);
bool ButtonClicked(Button b, Vector2 mouse);
void HandleMenu(void);
void HandleLevelSelect(void);
void DrawTextureFullscreen(Texture2D texture);
void drawtexture (Texture2D image, float cellwid, float cellheight, int x, int y);
void DrawGameHUD(Vector2 mouse);

#endif
