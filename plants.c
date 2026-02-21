#include "plants.h"
#include "sun.h"
#include "zombie.h"
#include "ui.h"
#include "music.h"


Cell grid[rows][cols];
plantType selectedPlantType = -1;
Pea peas[max_peas];

float cooldown[] = {7.0f, 7.0f, 20.0f, 5.0f, 30.0f, 25.0f, 25.0f};
float currentCooldown[] = {7.0f, 7.0f, 20.0f, 5.0f, 30.0f, 25.0f, 25.0f};
extern int currentLevel;
extern Texture2D storagebar_img;

// shop-limited items
extern int potatoMineCount;
extern int hypnoCount;

void InitGrid(void) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int x = 315 + j * cell_width;
            int y = 165 + i * cell_height;

            grid[i][j].rect.x = (float)x;
            grid[i][j].rect.y = (float)y;
            grid[i][j].rect.width = (float)cell_width;
            grid[i][j].rect.height = (float)cell_height;
            grid[i][j].hasPlant = false;
        }
    }
    for (int k = 0; k < plantCountInGame; k++) {
        currentCooldown[k] = cooldown[k];
    }
}

void SelectPlant () {
    Vector2 mouse = GetMousePosition();

    // هماهنگ با ui.c: جای‌گذاری اسلات‌ها روی استوریج‌بار
    Vector2 barPos = (Vector2){ 280.0f, -230.0f };
    float  barScale = 0.7f;
    float  barH = storagebar_img.height * barScale;

    float slotIconSize = 120.0f;
    float iconY = -150 + barH * 0.28f;

    // آیکون‌ها با این X ها در ui.c رسم می‌شوند
    // drawtexture داخل خودش 20 پیکسل به راست شیفت می‌دهد و آیکون 80x80 رسم می‌کند
    const float hitOffsetX = 20.0f;
    const float hitSize    = 80.0f;

    if (currentLevel != III) {
        Rectangle sunflowerButton   = { 380 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle peashooterButton  = { 469 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle chomperButton     = { 558 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle roseButton        = { 647 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle potato_mineButton = { 738 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle hypnoButton       = { 826 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle jalapenoButton       = { 914 + hitOffsetX, iconY, hitSize, hitSize };
        if (CheckCollisionPointRec(mouse, sunflowerButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == sunflower) selectedPlantType = -1;
            else selectedPlantType = sunflower;
        }
        if (CheckCollisionPointRec(mouse, peashooterButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == peashooter) selectedPlantType = -1;
            else selectedPlantType = peashooter;
        }
        if (CheckCollisionPointRec(mouse, chomperButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == chomper) selectedPlantType = -1;
            else selectedPlantType = chomper;
        }
        if (CheckCollisionPointRec(mouse, roseButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == rose) selectedPlantType = -1;
            else selectedPlantType = rose;
        }
        if (CheckCollisionPointRec(mouse, potato_mineButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == potato_mine) selectedPlantType = -1;
            else selectedPlantType = potato_mine;
        }
        if (CheckCollisionPointRec(mouse, hypnoButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == hypnoshroom) selectedPlantType = -1;
            else selectedPlantType = hypnoshroom;
        }
        if (CheckCollisionPointRec(mouse, jalapenoButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == jalapeno) selectedPlantType = -1;
            else selectedPlantType = jalapeno;
        }
    } else {
        Rectangle peashooterButton  = { 380 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle chomperButton     = { 469 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle roseButton        = { 558 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle potato_mineButton = { 647 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle hypnoButton       = { 738 + hitOffsetX, iconY, hitSize, hitSize };
        Rectangle jalapenoButton       = { 826 + hitOffsetX, iconY, hitSize, hitSize };
        // Level 3: بدون اسلات سان‌فلاور
        if (CheckCollisionPointRec(mouse, peashooterButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == peashooter) selectedPlantType = -1;
            else selectedPlantType = peashooter;
        }
        if (CheckCollisionPointRec(mouse, chomperButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == chomper) selectedPlantType = -1;
            else selectedPlantType = chomper;
        }
        if (CheckCollisionPointRec(mouse, roseButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == rose) selectedPlantType = -1;
            else selectedPlantType = rose;
        }
        if (CheckCollisionPointRec(mouse, potato_mineButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == potato_mine) selectedPlantType = -1;
            else selectedPlantType = potato_mine;
        }
        if (CheckCollisionPointRec(mouse, hypnoButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == hypnoshroom) selectedPlantType = -1;
            else selectedPlantType = hypnoshroom;
        }
        if (CheckCollisionPointRec(mouse, jalapenoButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (selectedPlantType == jalapeno) selectedPlantType = -1;
            else selectedPlantType = jalapeno;
        }
    }
}

void Planting (Vector2 mousePosition, int* sunCount) {
    if (selectedPlantType == -1)
        return;

    if (currentCooldown[selectedPlantType] < cooldown[selectedPlantType])
        return;

    for (int i = 0; i < rows; i++) {
        for (int j = 1; j < cols; j++) {

            if (CheckCollisionPointRec(mousePosition, grid[i][j].rect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                int cost = plantCost(selectedPlantType);
                // shop-limited items: require available count
                if (selectedPlantType == potato_mine && potatoMineCount <= 0) continue;
                if (selectedPlantType == hypnoshroom && hypnoCount <= 0) continue;

                if (!grid[i][j].hasPlant && *sunCount >= cost) {
                    grid[i][j].hasPlant = true;
                    grid[i][j].plant.type = selectedPlantType;
                    grid[i][j].plant.hp = 300;
                    grid[i][j].plant.time = 0.0f;
                    grid[i][j].plant.cost = cost;
                    grid[i][j].plant.selected = false;

                    *sunCount -= cost;
                    currentCooldown[selectedPlantType] = 0.0f;
                    PlayPlantingSound();
                    selectedPlantType = -1;

                    // consume from shop inventory
                    if (grid[i][j].plant.type == potato_mine && potatoMineCount > 0) {
                        potatoMineCount--;
                    }
                    if (grid[i][j].plant.type == hypnoshroom && hypnoCount > 0) {
                        hypnoCount--;
                    }
                }

            }
        }
    }
}

void DrawPlants (Texture2D sunflowerIMG, Texture2D peashooterIMG, Texture2D chomperIMG, Texture2D rose_img, Texture2D potato_mine_img, Texture2D hypno_img, Texture2D jalapeno_img) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j].hasPlant) {
                int x = 315 + j * cell_width;
                int y = 165 + i * cell_height;

                if (grid[i][j].plant.type == sunflower)       drawtexture(sunflowerIMG, cell_width, cell_height, x, y);
                else if (grid[i][j].plant.type == peashooter) drawtexture(peashooterIMG, cell_width, cell_height, x, y);
                else if (grid[i][j].plant.type == chomper)    drawtexture(chomperIMG, cell_width, cell_height, x, y);
                else if (grid[i][j].plant.type == rose)       drawtexture(rose_img, cell_width, cell_height, x, y);
                else if (grid[i][j].plant.type == potato_mine) drawtexture(potato_mine_img, cell_width - 20, cell_height - 30, x + 10, y + 15);
                else if (grid[i][j].plant.type == hypnoshroom) drawtexture(hypno_img, cell_width, cell_height, x, y);
                else if (grid[i][j].plant.type == jalapeno) drawtexture(jalapeno_img, cell_width, cell_height, x, y);
            }

        }
    }
    if (selectedPlantType != -1) {
        Vector2 mouse = GetMousePosition();

        for (int i = 0; i < rows; i++) {
            for (int j = 1; j < cols; j++) {
                // 1. بررسی اینکه موس روی این سلول است
                // 2. بررسی اینکه سلول خالی است (روی گیاه دیگر پیش‌نمایش ندهد)
                if (CheckCollisionPointRec(mouse, grid[i][j].rect) && !grid[i][j].hasPlant) {

                    int x = 315 + j * cell_width;
                    int y = 165 + i * cell_height;

                    // انتخاب تکسچر مناسب بر اساس گیاه انتخاب شده
                    Texture2D previewTex;
                    bool isPotato = false;

                    switch (selectedPlantType) {
                        case sunflower: previewTex = sunflowerIMG; break;
                        case peashooter: previewTex = peashooterIMG; break;
                        case chomper: previewTex = chomperIMG; break;
                        case rose: previewTex = rose_img; break;
                        case potato_mine: previewTex = potato_mine_img; isPotato = true; break;
                        case hypnoshroom: previewTex = hypno_img; break;
                        case jalapeno: previewTex = jalapeno_img; break;
                        default: return;
                    }

                    // تنظیم شفافیت (0.5f یعنی ۵۰ درصد شفاف)
                    Color ghostColor = Fade(WHITE, 0.5f);

                    // محاسبات رسم (دقیقاً مشابه تابع drawtexture شما)
                    Rectangle src = { 0.0f, 0.0f, (float)previewTex.width, (float)previewTex.height };
                    Rectangle dest;

                    if (isPotato) {
                        // تنظیم خاص برای مین سیب‌زمینی که در کد اصلی هم متفاوت بود
                        dest = (Rectangle){ (float)(x + 10 + 20), (float)(y + 15), (float)(cell_width - 20 - 40), (float)(cell_height - 30 - 40) };
                    } else {
                        // تنظیم استاندارد برای بقیه گیاهان
                        dest = (Rectangle){ (float)(x + 20), (float)y, (float)(cell_width - 40), (float)(cell_height - 40) };
                    }

                    Vector2 origin = { 0.0f, 0.0f };

                    // رسم نهایی
                    DrawTexturePro(previewTex, src, dest, origin, 0.0f, ghostColor);
                }
            }
        }
    }
}

void cooldownBar (plantType type, int x, int y) {
    // اگر کول‌داون این گیاه تمام شده است، چیزی رسم نکن
    if (currentCooldown[type] >= cooldown[type]) return;

    // ابعاد واقعی آیکون روی استوریج‌بار:
    // در ui.c از drawtexture با cellwid=slotIconSize=120 استفاده می‌شود
    // که در نهایت dest = { x + 20, y, 80, 80 } است.
    const float iconOffsetX = 20.0f;
    const float iconSize    = 80.0f;

    // نسبت پر شدن کول‌داون (۰ تا ۱)
    float ratio = currentCooldown[type] / cooldown[type];

    // ارتفاع پوشش از پایین به بالا، دقیقاً هم‌اندازه آیکون
    float coverHeight = iconSize * (1.0f - ratio);
    Rectangle cover = {
        (float)(x + iconOffsetX),
        (float)(y + iconSize - coverHeight),
        iconSize,
        coverHeight
    };

    // پوشش قرمز نیمه‌شفاف روی آیکون
    DrawRectangleRec(cover, Fade(RED, 0.55f));

    // عدد ثانیه‌های باقی‌مانده، در مرکز آیکون
    int secondsLeft = (int)(cooldown[type] - currentCooldown[type]) + 1;
    if (secondsLeft < 0) secondsLeft = 0;

    const char *text = TextFormat("%d", secondsLeft);
    int fontSize = 22;
    int textWidth = MeasureText(text, fontSize);
    int textX = (int)(x + iconOffsetX + iconSize / 2.0f) - textWidth / 2;
    int textY = (int)(y + iconSize / 2.0f) - fontSize / 2;
    DrawText(text, textX, textY, fontSize, WHITE);
}


void UpdatePlants (int * sunCount, float dt, Texture2D sun_img) {
    for (int i = 0; i < rows; i++) {
        for (int j = 1; j < cols; j++) {
            if (grid[i][j].hasPlant) {
                if (grid[i][j].plant.type == sunflower) {
                    grid[i][j].plant.time += dt;

                    float time = grid[i][j].plant.firstSun ? 24.0f : 7.0f;

                    if (grid[i][j].plant.time >= time) {
                        grid[i][j].plant.time = 0.0f;
                        grid[i][j].plant.firstSun = true;

                        int sunX = (int)grid[i][j].rect.x + 75;
                        int sunY = (int)grid[i][j].rect.y + 87.5;

                        DrawSunForSunFlower(sunX, sunY);
                    }
                }
                else if (grid[i][j].plant.type == peashooter) {
                    // Check if there's a zombie in this row that has ENTERED the grid
                    bool zombieInRow = false;
                    int gridRightSide = 245 + cols * cell_width; // right boundary of the grid
                    bool intelligentMoving = false;
                    for (int z = 0; z < max_zombies; z++) {
                        if (zombies[z].active && zombies[z].row == i && !zombies[z].hypnotized) {
                            // Zombie must be to the right of the peashooter AND inside the grid area
                            if (zombies[z].rect.x > grid[i][j].rect.x && zombies[z].rect.x <= gridRightSide) {
                                zombieInRow = true;
                                if (zombies[z].intelligent && zombies[z].changingRow) {
                                    intelligentMoving = true;
                                }
                                break;
                            }
                        }
                    }

                    // rose existance
                    bool hasRose = false;
                    int roseCount = 0;
                    for (int c = 1; c < cols; c++) {
                        if (grid[i][c].hasPlant && grid[i][c].plant.type == rose) {
                            roseCount++;
                            hasRose = true;
                        }
                    }
                    float base = 2.0f;
                    // Each rose in the row makes peashooters fire 20% faster
                    // by reducing the base fire interval linearly.
                    float fireInterval = base * (1.0f - 0.2f * (float)roseCount);
                    // Clamp to 20% of the base interval so it never becomes zero/negative.
                    float minInterval = base * 0.2f;
                    if (fireInterval < minInterval) fireInterval = minInterval;

                    grid[i][j].plant.time += dt;
                    if (grid[i][j].plant.time >= fireInterval && zombieInRow && !intelligentMoving) {
                        grid[i][j].plant.time = 0.0f;

                        for (int k = 0; k < max_peas; k++) {
                            if (!peas[k].active) {
                                peas[k].active = true;
                                peas[k].rect.x = grid[i][j].rect.x + 60;
                                peas[k].rect.y = grid[i][j].rect.y + 40;
                                peas[k].rect.width = 20;
                                peas[k].rect.height = 20;
                                peas[k].speed = 500.0f;
                                peas[k].damage = 20;
                                peas[k].row = i;
                                break;
                            }
                        }
                    }
                }
                else if (grid[i][j].plant.type == chomper) {
                    grid[i][j].plant.time += dt;
                    // Remove chomper after 20 seconds
                    if (grid[i][j].plant.time >= 20.0f) {
                        grid[i][j].hasPlant = false;
                    }
                    // chomper logic is in UpdateZombies function
                }
                else if (grid[i][j].plant.type == rose) {
                    grid[i][j].plant.time += dt;

                    int roseCountInRow = 0;
                    for (int c = 1; c < cols; c++) {
                        if (grid[i][c].hasPlant && grid[i][c].plant.type == rose) roseCountInRow++;
                    }

                    if (roseCountInRow > 0) {
                        // Heal plants in this row so that each rose provides
                        // a total of +10% max HP over its 10 second lifespan.
                        const float maxHp = 300.0f;
                        const float totalHealPerRose = maxHp * 0.10f;      // 10% of max HP
                        const float roseLifetime = 10.0f;
                        float healPerSecondPerRose = totalHealPerRose / roseLifetime;
                        float healThisFrame = healPerSecondPerRose * (float)roseCountInRow * dt;

                        for (int c = 1; c < cols; c++) {
                            if (grid[i][c].hasPlant) {
                                grid[i][c].plant.hp += (int)healThisFrame;
                                if (grid[i][c].plant.hp > (int)maxHp) {
                                    grid[i][c].plant.hp = (int)maxHp;
                                }
                            }
                        }
                    }
                    if (grid[i][j].plant.time >= 10.0f) {
                        grid[i][j].hasPlant = false;
                    }
                }
                else if (grid[i][j].plant.type == potato_mine) {
                    grid[i][j].plant.time += dt;
                    const float armTime = 3.0f;
                    bool armed = grid[i][j].plant.time >= armTime;

                    if (!armed) continue;

                    bool explode = false;

                    // 1. Check if ANY zombie touches the mine (trigger)
                    for (int z = 0; z < max_zombies; z++) {
                        if (!zombies[z].active) continue;
                        if (CheckCollisionRecs(grid[i][j].rect, zombies[z].rect)) {
                            explode = true;
                            break;
                        }
                    }

                    if (explode) {
                        // 2. Kill zombies in center + 4 directions
                        for (int z = 0; z < max_zombies; z++) {
                            if (!zombies[z].active) continue;

                            int zr = zombies[z].row;
                            float zx = zombies[z].rect.x + zombies[z].rect.width / 2;
                            float zy = zombies[z].rect.y + zombies[z].rect.height / 2;

                            int zc = (zx - 315) / cell_width;

                            bool sameCell   = (zr == i && zc == j);
                            bool leftCell   = (zr == i && zc == j - 1);
                            bool rightCell  = (zr == i && zc == j + 1);
                            bool upCell     = (zr == i - 1 && zc == j);
                            bool downCell   = (zr == i + 1 && zc == j);

                            if (sameCell || leftCell || rightCell || upCell || downCell) {
                                zombies[z].hp = 0;  // UpdateZombies handles removal + coins
                            }
                        }

                        grid[i][j].hasPlant = false; // mine disappears
                        PlayPotatoExplosionSound();
                    }
                }
                else if (grid[i][j].plant.type == hypnoshroom) {
                    // Hypnoshroom: if a zombie touches it, the zombie becomes hypnotized,
                    // walks backwards (to the right) and will attack other zombies.
                    for (int z = 0; z < max_zombies; z++) {
                        if (zombies[z].active && zombies[z].row == i) {
                            if (CheckCollisionRecs(grid[i][j].rect, zombies[z].rect)) {
                                zombies[z].hypnotized = true;
                                // keep hp as-is; UpdateZombies handles movement/attacks
                                grid[i][j].hasPlant = false;
                                break;
                            }
                        }
                    }
                }
                else if (grid[i][j].plant.type == jalapeno) {
                    // until we reach 3
                    grid[i][j].plant.time += dt;
                    grid[i][j].plant.hp = 3000; //?

                    if (grid[i][j].plant.time >= 3.0f) {
                        for (int z = 0; z < max_zombies; z++) {
                            if (zombies[z].active && zombies[z].row == i) {
                                zombies[z].hp = 0;
                            }
                        }
                        grid[i][j].hasPlant = false;

                        PlayJalapenoSound();
                    }
                }
            }
        }
    }

    for (int i = 0; i < plantCountInGame; i++) {
        if (currentCooldown[i] < cooldown[i]) {
            currentCooldown[i] += dt;

            if (currentCooldown[i] >= cooldown[i]) currentCooldown[i] = cooldown[i];
        }
    }

    for (int i = 0; i < max_peas; i++) {
        if (peas[i].active) {
            // Check collision before moving
            bool hitZombie = false;
            for (int z = 0; z < max_zombies; z++) {
                if (zombies[z].active && zombies[z].row == peas[i].row && !zombies[z].changingRow && !zombies[z].hypnotized) {
                    if (CheckCollisionRecs(peas[i].rect, zombies[z].rect)) {
                        zombies[z].hp -= peas[i].damage;
                        peas[i].active = false;
                        hitZombie = true;
                        PlaySplatSound();
                        
                        break;
                    }
                }
            }
            
            // Only move if not hitting a zombie
            if (!hitZombie) {
                peas[i].rect.x += peas[i].speed * dt;
            }
            
            // Deactivate if off screen
            if (peas[i].rect.x > 1920) {
                peas[i].active = false;
            }
        }
    }
}

void InitPeas() {
    for(int i = 0; i < max_peas; i++) {
        peas[i].active = false;
    }
}

void DrawPeas(void) {
    for (int i = 0; i < max_peas; i++) {
        if (peas[i].active) {
//            DrawSphere((Vector3){peas[i].rect.x, peas[i].rect.y, 0}, peas[i].rect.width / 2, GREEN);
            DrawCircle((int)peas[i].rect.x, (int)peas[i].rect.y, peas[i].rect.width / 1.20f, LIME);
            DrawCircle((int)peas[i].rect.x - 2, (int)peas[i].rect.y - 2, peas[i].rect.width / 1.20f - 2, GREEN);
            DrawCircle((int)peas[i].rect.x - (peas[i].rect.width / 1.20f * 0.4f), (int)peas[i].rect.y - (peas[i].rect.width / 1.20f * 0.4f), peas[i].rect.width / 1.20f * 0.25f, WHITE);
        }
    }
}