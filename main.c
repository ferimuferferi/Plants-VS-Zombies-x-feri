#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ui.h"
#include "sun.h"
#include "plants.h"
#include "zombie.h"
#include "lawnmower.h"
#include "shop.h"
#include "coins.h"
#include "music.h"

#define rows 5
#define cols 10
#define cell_width 150
#define cell_height 175

// --- SCREEN VARIABLES ---
GameScreen currentScreen = MENU;
GameState currentGameState = GAMESTART;

// --- GAME VARIABLES ---
int currentLevel;
int SelectedButton = 0;
int sunCount = 50;
float gameTime = 0.0f;
bool levelWon = false;
bool levelLost = false;
float levelEndTimer = 0.0f;
float bestSurvivalTime = 0.0f; // for level IV
bool shovelMode = false;
bool isLevelSelected = false;
bool exitGame = false;

bool battlePassBought = false;
bool battlePassEnabled = false;

// --- TEXTURES ---
Texture2D LoadingBackground;
Texture2D MenuBackground;
Texture2D LevelSelectBackground;
Texture2D shopBG;
Texture2D GameBackground;
Texture2D NightBackground;
Texture2D sun_img;
Texture2D SunFlower;
Texture2D PeaShooter;
Texture2D Chomper;
Texture2D Zombie_img;
Texture2D lawnmower_img;
Texture2D IntelligentZombie_img;
Texture2D HypnoZombie_img;
Texture2D rose_img;
Texture2D potato_mine_img;
Texture2D shovel;
Texture2D coin;
Texture2D hypno;
Texture2D storagebar_img;
Texture2D NormalZombieSkin;
Texture2D IntZombieSkin;
Texture2D jalapeno_img;


void LoadTextures() {
    NormalZombieSkin = LoadTexture("assets/battlepass/normm.png");
    IntZombieSkin = LoadTexture("assets/battlepass/intt.png");
    LoadingBackground = LoadTexture("assets/loading_page (1).png");
    MenuBackground = LoadTexture("assets/bg.png");
    LevelSelectBackground = LoadTexture("assets/levelselect.jpg");
    shopBG = LoadTexture("assets/shop.jpg");
    GameBackground = LoadTexture("assets/day_lawn.png");
    NightBackground = LoadTexture("assets/night.jpg");
    storagebar_img = LoadTexture("assets/storagebar.png");
    sun_img = LoadTexture("assets/Sun.png");
    SunFlower = LoadTexture("assets/Sunflower.png");
    PeaShooter = LoadTexture("assets/PeaShooter.png");
    Chomper = LoadTexture("assets/Chomper.png");
    Zombie_img = LoadTexture("assets/Zombie.png");
    IntelligentZombie_img = LoadTexture("assets/Flag_Zombie.png");
    lawnmower_img = LoadTexture("assets/Lawn_Mower.png");
    rose_img = LoadTexture("assets/rose1.png");
    potato_mine_img = LoadTexture("assets/Potato_Mine.png");
    shovel = LoadTexture("assets/shovel.png");
    coin = LoadTexture("assets/coin.png");
    hypno = LoadTexture("assets/hypno.png");
    HypnoZombie_img = LoadTexture("assets/grgr.png");
    jalapeno_img = LoadTexture("assets/Jalapeno.png");

}

void UnloadTextures() {
    UnloadTexture(NormalZombieSkin);
    UnloadTexture(IntZombieSkin);
    UnloadTexture(LoadingBackground);
    UnloadTexture(MenuBackground);
    UnloadTexture(LevelSelectBackground);
    UnloadTexture(GameBackground);
    UnloadTexture(NightBackground);
    UnloadTexture(sun_img);
    UnloadTexture(SunFlower);
    UnloadTexture(PeaShooter);
    UnloadTexture(Chomper);
    UnloadTexture(Zombie_img);
    UnloadTexture(lawnmower_img);
    UnloadTexture(IntelligentZombie_img);
    UnloadTexture(rose_img);
    UnloadTexture(potato_mine_img);
    UnloadTexture(shovel);
    UnloadTexture(coin);
    UnloadTexture(hypno);
    UnloadTexture(HypnoZombie_img);
    UnloadTexture(shopBG);
    UnloadTexture(storagebar_img);
    UnloadTexture(jalapeno_img);
}

void SetupLevel() {
    gameTime = 0.0f;
    zombieSpawnTimer = 0.0f;
    spawnedZombies = 0;
    spawnedIntelligentZombies = 0;
    levelWon = false;
    levelLost = false;
    levelEndTimer = 0.0f;
    shovelMode = false;
    currentGameState = GAMESTART;

    InitGrid();
    InitPeas();
    InitZombie();
    ResetZombieKillCounter();

    if (currentLevel == I) {
        totalZombiesToSpawn = 30;
        targetIntelligentZombies = 0;
        InitSuns();
        InitLawnmower();
        sunCount = 50;
    }
    else if (currentLevel == II) {
        totalZombiesToSpawn = 30;
        targetIntelligentZombies = 30;
        InitSuns();
        sunCount = 50;
    }
    else if (currentLevel == III) {
        totalZombiesToSpawn = 30;
        targetIntelligentZombies = 15;
        InitLawnmower();
        sunCount = 1800;
    }
    else if (currentLevel == IV) {
        totalZombiesToSpawn = 0;
        targetIntelligentZombies = 0;
        InitSuns();
        InitLawnmower();
        sunCount = 500;
    }

    InitCoinsForLevel();
}

// --- MAIN FUNCTION ---
int main()
{
    ChangeDirectory(GetApplicationDirectory());

    InitWindow(1920, 1080, "Plants vs Zombies");
    InitAudioDevice();
    ToggleFullscreen();
    SetTargetFPS(60);

    LoadTextures();
    LoadGame();  // Load save data (coins, items)
    LoadMusic();

    srand(time(NULL));

    while (!WindowShouldClose() && !exitGame)
    {
        Vector2 mouse = GetMousePosition();
        float dt = GetFrameTime();

        ManageMusic(); // Handle background music based on screen

        BeginDrawing();

        if (currentScreen == MENU) {
            HandleMenu();
            isLevelSelected = false;
        }
        else if (currentScreen == LEVEL_SELECT) {
            HandleLevelSelect();
            isLevelSelected = false;
        }
        else if (currentScreen == SHOP) {
            HandleShopScreen(mouse);
        }
        else if (currentScreen == GAME) {

            // 1. Initialize Level if just entered
            if (!isLevelSelected) {
                SetupLevel();
                isLevelSelected = true;
            }

            // 2. Handle Pause Input
            if (IsKeyPressed(KEY_P)) {
                if (currentGameState == GAMESTART) { currentGameState = GAMEPAUSE; PlayPauseSound(); }
                else if (currentGameState == GAMEPAUSE) currentGameState = GAMESTART;
            }

            if (currentGameState == GAMESTART) {
                gameTime += dt;
            }

            // 3. Draw Background
            if (currentLevel == III) {
                DrawTextureFullscreen(NightBackground);
            } else {
                DrawTextureFullscreen(GameBackground);
            }

            // 4. Draw HUD (Sun bar, Plants, Shovel icon, Coins text)
            // This function is in ui.c and handles all UI drawing
            DrawGameHUD(mouse);

            // 5. Game Logic & Updates (Only if Game is Running)
            if (currentGameState == GAMESTART) {

                // Sun Logic
                if (currentLevel != III) {
                    UpdateSuns(dt, mouse, &sunCount);
                }

                // Coin Logic
                UpdateCoins(dt, mouse);

                // Plant & Zombie Logic
                SelectPlant(); // Handle plant selection clicks
                Planting(mouse, GetSunCount()); // Handle planting on grid
                UpdatePlants(&sunCount, dt, sun_img);

                zombieSpawnLogicForEachLevel(dt);
                UpdateZombies(dt);

                if (currentLevel != II) UpdateLawnmower(dt, lawnmower_img);

                // Shovel Interaction Logic
                // (Note: The Shovel Icon is drawn in DrawGameHUD inside ui.c)
                if (shovelCount > 0) {
                    // Coordinate must match where DrawGameHUD draws the shovel icon
                    Rectangle shovelIconRect = { 1030.0f, 20.0f, 80.0f, 80.0f };

                    // Toggle shovel mode on click
                    if (CheckCollisionPointRec(mouse, shovelIconRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        shovelMode = !shovelMode;
                    }

                    // Use shovel to remove plant
                    if (shovelMode && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        for (int i = 0; i < rows; i++) {
                            for (int j = 1; j < cols; j++) {
                                if (grid[i][j].hasPlant && CheckCollisionPointRec(mouse, grid[i][j].rect)) {
                                    grid[i][j].hasPlant = false;
                                    shovelCount--;
                                    // Optional: shovelMode = false; // Uncomment to deselect after use
                                }
                            }
                        }
                    }
                }
            }

            // 6. Draw Game Objects (Layering: Plants -> Peas -> Zombies -> Suns -> Coins)
            DrawPlants(SunFlower, PeaShooter, Chomper, rose_img, potato_mine_img, hypno, jalapeno_img);
            DrawPeas();

            Texture2D currentZombieNode;
            Texture2D currentSmartNode;
            if (battlePassBought && battlePassEnabled) {
                currentZombieNode = NormalZombieSkin;
                currentSmartNode = IntZombieSkin;
            } else {
                currentZombieNode = Zombie_img;
                currentSmartNode = IntelligentZombie_img;
            }
            DrawZombies(currentZombieNode, currentSmartNode, HypnoZombie_img);
            DrawCoins(); // Draw physical coins on the ground

            if (currentLevel != III) {
                DrawSuns(sun_img);
            }

            // 8. Check Win/Lose Conditions
            if (levelLost && currentGameState != GAMEEND) {
                currentGameState = GAMEEND;
                levelEndTimer = 0.0f;
                if (currentLevel == IV && gameTime > bestSurvivalTime) {
                    bestSurvivalTime = gameTime;
                    SaveGame();
                }
                PlayLoseSound();
            }

            if (!levelWon && !levelLost && currentLevel != IV) {
                bool anyActiveZombie = false;
                for (int i = 0; i < max_zombies; i++) {
                    if (zombies[i].active) {
                        anyActiveZombie = true;
                        break;
                    }
                }

                if (!anyActiveZombie && spawnedZombies >= totalZombiesToSpawn) {
                    levelWon = true;
                    currentGameState = GAMEEND;
                    levelEndTimer = 0.0f;
                    PlayWinSound();
                }
            }

            // 9. Pause Menu Overlay
            if (currentGameState == GAMEPAUSE) {
                DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.5f));
                DrawText("PAUSED", 1920/2 - MeasureText("PAUSED", 60)/2, 200, 60, WHITE);

                Button resume = { {760, 420, 400, 80}, "RESUME", false };
                Button toLevelSelect = { {760, 520, 400, 80}, "LEVEL SELECT", false };
                Button toMenu = { {760, 620, 400, 80}, "MAIN MENU", false };

                // Handle Pause Menu Buttons
                DrawButton(resume);
                DrawButton(toLevelSelect);
                DrawButton(toMenu);

                if (ButtonClicked(resume, mouse)) currentGameState = GAMESTART;
                if (ButtonClicked(toLevelSelect, mouse)) { currentScreen = LEVEL_SELECT; isLevelSelected = false; }
                if (ButtonClicked(toMenu, mouse)) { currentScreen = MENU; isLevelSelected = false; }
            }

            // 10. End of Level Screen
            if (currentGameState == GAMEEND) {
                levelEndTimer += dt;
                DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.6f));

                const char *msg;
                if (currentLevel == IV) msg = "SURVIVAL TIME";
                else msg = levelWon ? "GOOD JOB YOU WON" : "GAMEOVER";

                int fontSize = 70;
                DrawText(msg, 1920/2 - MeasureText(msg, fontSize)/2, 540, fontSize, RED);

                if (currentLevel == IV) {
                    const char *cur = TextFormat("This run: %.1f s", gameTime);
                    const char *best = TextFormat("Best: %.1f s", bestSurvivalTime);
                    DrawText(cur, 1920/2 - MeasureText(cur, 30)/2, 620, 30, YELLOW);
                    DrawText(best, 1920/2 - MeasureText(best, 30)/2, 660, 30, YELLOW);
                }

                float requiredEndTime = 3.0f;
                if (levelLost) {
                    requiredEndTime = 5.2f;
                } else if (levelWon) {
                    requiredEndTime = 4.2f;
                }

                if (levelEndTimer >= requiredEndTime) {
                    currentScreen = LEVEL_SELECT;
                    isLevelSelected = false;
                    currentGameState = GAMESTART;
                }
            }
        }

        EndDrawing();
    } // End of Game Loop

    SaveGame();
    UnloadTextures();
    UnloadMusic();
    CloseWindow();
    return 0;
}
