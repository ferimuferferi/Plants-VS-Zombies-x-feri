#include "ui.h"
#include "plants.h"
#include "music.h"
#include <stdio.h>

extern int sunCount;
extern int shovelCount;
extern int hypnoCount;
extern int potatoMineCount;
extern int playerCoins;
extern bool shovelMode;
extern bool battlePassBought;
extern bool battlePassEnabled;
extern int playerCoins;


extern Texture2D sun_img;
extern Texture2D shovel;
extern Texture2D coin;
extern Texture2D SunFlower;
extern Texture2D PeaShooter;
extern Texture2D Chomper;
extern Texture2D rose_img;
extern Texture2D potato_mine_img;
extern Texture2D hypno;
extern Texture2D jalapeno_img;
extern GameScreen currentScreen;
extern int currentLevel;
extern int SelectedButton;
extern bool exitGame;
extern float gameTime;
extern float bestSurvivalTime;

extern Texture2D storagebar_img;

extern Texture2D MenuBackground;
extern Texture2D LevelSelectBackground;


extern int* GetSunCount(void);

void DrawGameHUD(Vector2 mouse) {
    if (gameTime < 1.5f) {
        DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.5f));
        DrawRectangle(0, 400, 1920, 280, Fade(BLACK, 0.7f));
        float x = 1920.0f / 2.0f;
        float y = 1080.0f / 2.0f;
        Vector2 text_size = MeasureTextEx(GetFontDefault(), "READY?", 100, 0);
        DrawText("READY?", x - text_size.x / 2.0f, y - text_size.y / 2.0f, 100, RED);
    } else if (gameTime < 3.0f) {
        DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.5f));
        DrawRectangle(0, 400, 1920, 280, Fade(BLACK, 0.7f));
        float x = 1920.0f / 2.0f;
        float y = 1080.0f / 2.0f;
        Vector2 text_size = MeasureTextEx(GetFontDefault(), "BEGIN PLANTING!", 100, 0);
        DrawText("BEGIN PLANTING!", x - text_size.x / 2.0f, y - text_size.y / 2.0f, 100, RED);
    }
    // --- Storage bar layout based on the given line ---
    Vector2 barPos = { 280.0f, -230.0f };
    float  barScale = 0.7f;
    float  barW = storagebar_img.width * barScale;
    float  barH = storagebar_img.height * barScale;

    // 1. Storage bar background
    DrawTextureEx(storagebar_img, barPos, 0.0f, barScale, WHITE);

    // 2. Sun icon & sun count in the left area of the bar
    const char *sunText = TextFormat("%d", *GetSunCount());
    int sunTextWidth = MeasureText(sunText, 30);
    int sunTextX = (int)(barPos.x + barW * 0.10f) - sunTextWidth / 2 - 30;
    int sunTextY = (int)(-300 + barH * 0.70f);
    DrawText(sunText, sunTextX, sunTextY, 30, YELLOW);

    // 3. Plant slots: positions fixed by your layout
    float slotIconSize = 120.0f;
    float iconY = -150 + barH * 0.28f;

    // 4. Icons, Cooldowns, Prices
    int priceFontSize = 24;

    if (currentLevel != III) {
        // Icons (sunflower, peashooter, chomper, rose, potato, hypno)
        drawtexture(SunFlower,      slotIconSize, slotIconSize, 380, (int)iconY);
        drawtexture(PeaShooter,     slotIconSize, slotIconSize, 469, (int)iconY);
        drawtexture(Chomper,        slotIconSize, slotIconSize, 558, (int)iconY);
        drawtexture(rose_img,       slotIconSize, slotIconSize, 647, (int)iconY);
        drawtexture(potato_mine_img,slotIconSize, slotIconSize, 738, (int)iconY);
        drawtexture(hypno,          slotIconSize, slotIconSize, 826, (int)iconY + 10);
        drawtexture(jalapeno_img,          slotIconSize, slotIconSize, 930, (int)iconY + 10);

        // Prices under each slot (aligned with your x positions)
        const char *p0 = "50";
        const char *p1 = "100";
        const char *p2 = "150";
        const char *p3 = "150";
        const char *p4 = "25";
        const char *p5 = "125";
        const char *p6 = "125";
        const char *prices[7] = { p0, p1, p2, p3, p4, p5, p6 };

        int priceY = (int)iconY + 85;
        int iconXs[7] = { 380, 469, 558, 647, 738, 826, 914 };

        for (int i = 0; i < 7; i++) {
            int w = MeasureText(prices[i], priceFontSize);
            int x = iconXs[i] + (int)(slotIconSize / 2.0f) - w / 2;
            DrawText(prices[i], x, priceY, priceFontSize, WHITE);
        }

        // Cooldowns aligned with each slot (use same x as icons)
        cooldownBar(sunflower,   380, (int)iconY);
        cooldownBar(peashooter,  469, (int)iconY);
        cooldownBar(chomper,     558, (int)iconY);
        cooldownBar(rose,        647, (int)iconY);
        cooldownBar(potato_mine, 738, (int)iconY);
        cooldownBar(hypnoshroom, 829, (int)iconY);
        cooldownBar(jalapeno, 924, (int)iconY);
    } else {
        // Level 3: no sunflower slot, use first 5 slots for peashooter, chomper, rose, potato, hypno
        drawtexture(PeaShooter,     slotIconSize, slotIconSize, 380, (int)iconY);
        drawtexture(Chomper,        slotIconSize, slotIconSize, 469, (int)iconY);
        drawtexture(rose_img,       slotIconSize, slotIconSize, 558, (int)iconY);
        drawtexture(potato_mine_img,slotIconSize, slotIconSize, 647, (int)iconY);
        drawtexture(hypno,          slotIconSize, slotIconSize, 738, (int)iconY + 10);
        drawtexture(jalapeno_img,          slotIconSize, slotIconSize, 840, (int)iconY + 10);

        const char *p0 = "100";
        const char *p1 = "150";
        const char *p2 = "150";
        const char *p3 = "25";
        const char *p4 = "125";
        const char *p5 = "125";
        const char *prices[6] = { p0, p1, p2, p3, p4, p5 };

        int priceY = (int)iconY + 85;
        int iconXs[6] = { 380, 469, 558, 647, 738, 826 };
        for (int i = 0; i < 6; i++) {
            int w = MeasureText(prices[i], priceFontSize);
            int x = iconXs[i] + (int)(slotIconSize / 2.0f) - w / 2;
            DrawText(prices[i], x, priceY, priceFontSize, WHITE);
        }

        cooldownBar(peashooter,  380, (int)iconY);
        cooldownBar(chomper,     469, (int)iconY);
        cooldownBar(rose,        558, (int)iconY);
        cooldownBar(potato_mine, 647, (int)iconY);
        cooldownBar(hypnoshroom, 738, (int)iconY);
        cooldownBar(jalapeno, 826, (int)iconY);
    }

    // 5. Shop Items Count
    char buf[32];
    // Shovel
    snprintf(buf, sizeof(buf), "x%d", shovelCount);
    DrawText(buf, 1040, 20, 20, WHITE);
    if (shovelCount > 0) {
        Rectangle shovelIcon = { 1030.0f, 20.0f, 80.0f, 80.0f };
        DrawRectangleLinesEx(shovelIcon, 2.0f, shovelMode ? RED : BLACK);
    }

    if (currentLevel != III) {
        // Hypno Count
        snprintf(buf, sizeof(buf), "x%d", hypnoCount);
        DrawText(buf, 910, 20, 20, WHITE);

        // Potato Count
        snprintf(buf, sizeof(buf), "x%d", potatoMineCount);
        DrawText(buf, 810, 20, 20, WHITE);
    } else {
        // Hypno Count
        snprintf(buf, sizeof(buf), "x%d", hypnoCount);
        DrawText(buf, 810, 20, 20, WHITE);

        // Potato Count
        snprintf(buf, sizeof(buf), "x%d", potatoMineCount);
        DrawText(buf, 710, 20, 20, WHITE);
    }

    // 6. Player Coins (Top Right)
    const char *coinTextInGame = TextFormat("%d", playerCoins);
    int coinW = MeasureText(coinTextInGame, 30);
    DrawText(coinTextInGame, 1800 - coinW, 40, 30, YELLOW);
    DrawTextureEx(coin, (Vector2){ 1800.0f, 30.0f }, 0.0f, 0.4f, WHITE);

    //timer
    if (currentLevel == IV) {
        const char *timeText = TextFormat("Time: %.1f s", gameTime);
        int timeW = MeasureText(timeText, 30);
        DrawText(timeText, 1300 - timeW/2, 40, 30, WHITE);

        const char *bestText = TextFormat("Best: %.1f s", bestSurvivalTime);
        int bestW = MeasureText(bestText, 24);
        DrawText(bestText, 1300 - bestW/2, 75, 24, YELLOW);
    }
}

void DrawButton(Button b)
{
    DrawRectangleRec(b.rect, Fade(BLACK, 0.5f));

    int font_size = 40;
    Vector2 text_size = MeasureTextEx(GetFontDefault(), b.text, font_size, 0);

    float textX = b.rect.x + (b.rect.width - text_size.x) / 2;
    float textY = b.rect.y + (b.rect.height - text_size.y) / 2;

    DrawText(b.text, textX, textY, font_size, RED);
}

bool ButtonClicked(Button b, Vector2 mouse)
{
    if (CheckCollisionPointRec(mouse, b.rect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        PlayButtonClickSound();
        return true;
    }
    return false;
}

void drawtexture (Texture2D image, float cellwid, float cellheight, int x, int y) {
    Rectangle src = { 0.0f, 0.0f, (float)image.width, (float)image.height };
    Rectangle dest = { x + 20, y - 10, cellwid - 40, cellheight - 40};
    Vector2 org = {0.0f, 0.0f};
    DrawTexturePro(image, src, dest, org, 0.0f, WHITE);
}

void DrawTextureFullscreen(Texture2D texture) {
    Rectangle src = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle dest = { 0, 0, 1920.0f, 1080.0f };
    Vector2 origin = { 0, 0 };
    DrawTexturePro(texture, src, dest, origin, 0.0f, WHITE);
}

void HandleMenu() {
    DrawTextureFullscreen(MenuBackground);

    Button PLAYB = {{865, 470, 190, 84}, "PLAY", false };
    Button SHOPB = {{865, 590, 190, 80}, "SHOP", false };
    Button EXITB = {{868, 700, 190, 80}, "EXIT", false };
    Vector2 mouse = GetMousePosition();

    // keyboard logic
    // 0: play, 1: shop, 2: exit
    if (IsKeyPressed(KEY_DOWN)) SelectedButton = (SelectedButton + 1) % 3;
    if (IsKeyPressed(KEY_UP)) {
        SelectedButton--;
        if (SelectedButton < 0) SelectedButton = 2;
    }

    PLAYB.hovered = false;
    SHOPB.hovered = false;
    EXITB.hovered = false;

    if (CheckCollisionPointRec(mouse, PLAYB.rect)) {
        SelectedButton = 0;
        DrawRectangleRec(PLAYB.rect, Fade(WHITE, 0.06f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = LEVEL_SELECT;

    }
    else if (CheckCollisionPointRec(mouse, SHOPB.rect)) {
        SelectedButton = 1;
        DrawRectangleRec(SHOPB.rect, Fade(WHITE, 0.06f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = SHOP;
    }
    else if (CheckCollisionPointRec(mouse, EXITB.rect)) {
        SelectedButton = 2;
        DrawRectangleRec(EXITB.rect, Fade(WHITE, 0.06f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) exitGame = true;
    }
    else {
        // hover on keyboard
        if (SelectedButton == 0) {
            PLAYB.hovered = true;
            DrawRectangleRec(PLAYB.rect, Fade(WHITE, 0.06f));
        }
        if (SelectedButton == 1) {
            SHOPB.hovered = true;
            DrawRectangleRec(SHOPB.rect, Fade(WHITE, 0.06f));
        }
        if (SelectedButton == 2) {
            EXITB.hovered = true;
            DrawRectangleRec(EXITB.rect, Fade(WHITE, 0.06f));
        }
    }

    // ENTER logic
    if (IsKeyPressed(KEY_ENTER)) {
        if (SelectedButton == 0) currentScreen = LEVEL_SELECT;
        if (SelectedButton == 1) currentScreen = SHOP;
        if (SelectedButton == 2) exitGame = true;
    }
}

void HandleLevelSelect() {
    DrawTextureFullscreen(LevelSelectBackground);
    Vector2 mouse = GetMousePosition();

    // level buttons
    Button M1 = {{144, 285, 350, 450}, "I", false };
    Button M2 = {{578, 285, 350, 450}, "II", false };
    Button M3 = {{1012, 285, 350, 500}, "III", false };
    Button M4 = {{1446, 285, 350, 500}, "IV", false };
    Button back = { {50, 900, 300, 80}, "BACK", false };

    // keyboard (4 level buttons + BACK = 5 گزینه)
    if (IsKeyPressed(KEY_DOWN)) SelectedButton = (SelectedButton + 1) % 5;
    if (IsKeyPressed(KEY_UP)) {
        SelectedButton--;
        if (SelectedButton < 0) SelectedButton = 4;
    }

    // reset hover
    M1.hovered = false;
    M2.hovered = false;
    M3.hovered = false;
    M4.hovered = false;
    back.hovered = false;
    DrawButton(back);
    // mouse hover
    if (CheckCollisionPointRec(mouse, M1.rect)) {
        SelectedButton = 0;
        M1.hovered = true;
        DrawRectangleRec(M1.rect, Fade(BLACK, 0.3f));
    }
    else if (CheckCollisionPointRec(mouse, M2.rect)) {
        SelectedButton = 1;
        M2.hovered = true;
        DrawRectangleRec(M2.rect, Fade(BLACK, 0.3f));
    }
    else if (CheckCollisionPointRec(mouse, M3.rect)) {
        SelectedButton = 2;
        M3.hovered = true;
        DrawRectangleRec(M3.rect, Fade(BLACK, 0.3f));
    }
    else if (CheckCollisionPointRec(mouse, M4.rect)) {
        SelectedButton = 3;
        M4.hovered = true;
        DrawRectangleRec(M4.rect, Fade(BLACK, 0.3f));
    }
    else if (CheckCollisionPointRec(mouse, back.rect)) {
        back.hovered = true;
        DrawButton(back);
    }
    else {
        // hover on keyboard
        if (SelectedButton == 0) {
            M1.hovered = true;
            DrawRectangleRec(M1.rect, Fade(BLACK, 0.3f));
        }
        if (SelectedButton == 1) {
            M2.hovered = true;
            DrawRectangleRec(M2.rect, Fade(BLACK, 0.3f));
        }
        if (SelectedButton == 2) {
            M3.hovered = true;
            DrawRectangleRec(M3.rect, Fade(BLACK, 0.3f));
        }
        if (SelectedButton == 3) {
            M4.hovered = true;
            DrawRectangleRec(M4.rect, Fade(BLACK, 0.3f));
        }
        if (SelectedButton == 4) {
            back.hovered = true;
            DrawButton(back);
        }
    }

    // Action Logic
    bool levelChosen = false;
    if (IsKeyPressed(KEY_ENTER)) levelChosen = true;

    if (levelChosen || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        // چک کردن کلیک موس یا اینتر روی دکمه‌های خاص
        if ((levelChosen && SelectedButton == 0) || ButtonClicked(M1, mouse)) {
            currentLevel = I;
            currentScreen = GAME;
        }
        else if ((levelChosen && SelectedButton == 1) || ButtonClicked(M2, mouse)) {
            currentLevel = II;
            currentScreen = GAME;
        }
        else if ((levelChosen && SelectedButton == 2) || ButtonClicked(M3, mouse)) {
            currentLevel = III;
            currentScreen = GAME;
        }
        else if ((levelChosen && SelectedButton == 3) || ButtonClicked(M4, mouse)) {
            currentLevel = IV;
            currentScreen = GAME;
        }
        if ((levelChosen && SelectedButton == 4) || ButtonClicked(back, mouse)) {
            currentScreen = MENU;
        }
    }

    // ENTER
    if (IsKeyPressed(KEY_ENTER)) {
        if (SelectedButton == 0) {
            currentLevel = I;
            currentScreen = GAME;
        }
        else if (SelectedButton == 1) {
            currentLevel = II;
            currentScreen = GAME;
        }
        else if (SelectedButton == 2) {
            currentLevel = III;
            currentScreen = GAME;
        }
        else if (SelectedButton == 3) {
            currentLevel = IV;
            currentScreen = GAME;
        }
        else if (SelectedButton == 4) {
            currentScreen = MENU;
        }
    }

    // mouse click
    if (ButtonClicked(M1, mouse)) {
        currentLevel = I;
        currentScreen = GAME;

    }
    if (ButtonClicked(M2, mouse)) {
        currentLevel = II;
        currentScreen = GAME;
    }
    if (ButtonClicked(M3, mouse)) {
        currentLevel = III;
        currentScreen = GAME;
    }
    if (ButtonClicked(M4, mouse)) {
        currentLevel = IV;
        currentScreen = GAME;
    }
    if (ButtonClicked(back, mouse)) {
        currentScreen = MENU;
    }
}

