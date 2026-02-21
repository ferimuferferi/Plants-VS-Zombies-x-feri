#include "zombie.h"
#include "raylib.h"
#include "plants.h"
#include "lawnmower.h"
#include "ui.h"
#include "music.h"
#include <stdlib.h>

// zombie spawning variables
float zombieSpawnTimer = 0.0f;
float timeBetweenZombies = 0.0f;
float initialZombieSpawnDelay = 1.0f; // wait before first spawn
static float cachedLaneWeights[rows];

int totalZombiesToSpawn = 30;
int spawnedZombies = 0;
int spawnedIntelligentZombies = 0;
int targetIntelligentZombies = 0;

Zombie zombies[max_zombies];
extern Cell grid[rows][cols];
extern Lawnmower lawnmowers[rows];
extern int currentLevel;
extern bool levelLost;

// from main.c
void SpawnCoinAtPosition(float x, float y);

// تعداد زامبی‌های کشته‌شده در هر مرحله (برای دراپ سکه)
static int zombiesKilledThisLevel = 0;

void ResetZombieKillCounter(void) {
    zombiesKilledThisLevel = 0;
}

void InitZombie () {
    for (int i = 0; i < max_zombies; i++) {
        zombies[i].active = false;
        zombies[i].intelligent = false;
        zombies[i].gameover = false;
        zombies[i].hypnotized = false;
        zombies[i].changingRow = false;
        zombies[i].targetRow = 0;
    }
}

void SpawnZombies(int row) {
    for (int i = 0; i < max_zombies; i++) {
        if (!zombies[i].active) {
            zombies[i].active = true;
            zombies[i].row = row;
            zombies[i].rect = (Rectangle){1920, 165.0f + row * cell_height, cell_width, cell_height};
            zombies[i].baseSpeed = 30.0f;  // Store original speed
            zombies[i].speed = 30.0f;
            zombies[i].hp = 200.0f;
            zombies[i].intelligent = false;
            zombies[i].hypnotized = false;
            zombies[i].changingRow = false;
            zombies[i].targetRow = row;
            break;
        }
    }
}

void SpawnIntelligentZombie(int row) {
    for (int i = 0; i < max_zombies; i++) {
        if (!zombies[i].active) {
            zombies[i].active = true;
            zombies[i].row = row;
            zombies[i].rect = (Rectangle){1920, 165.0f + row * cell_height, cell_width, cell_height};
            zombies[i].baseSpeed = 30.0f;  // Store original speed
            zombies[i].speed = 30.0f;
            zombies[i].hp = 200.0f;
            zombies[i].intelligent = true;
            zombies[i].hypnotized = false;
            zombies[i].changingRow = false;
            zombies[i].targetRow = row;
            break;
        }
    }
}

void CalculateAllLaneWeights(void) {
    const float initialHp = 300.0f;

    for (int r = 0; r < rows; r++) {
        // mower_i: 1 if present, 0 if used
        float mower_i = (!lawnmowers[r].usedOnce) ? 1.0f : 0.0f;

        int n_i = 0;
        float s_i = 0.0f;
        float Q_i = 0.0f;

        // پیمایش ستون‌ها برای محاسبه پارامترها
        for (int j = 1; j < cols; j++) {
            if (grid[r][j].hasPlant) {
                plantType type = grid[r][j].plant.type;

                // طبق داکیومنت: گل آفتاب‌گردان و رز محاسبه نمی‌شوند
                if (type == sunflower || type == rose) continue;

                n_i++;

                float ratio = (float)grid[r][j].plant.hp / initialHp;
                if (ratio < 0.0f) ratio = 0.0f;
                if (ratio > 1.0f) ratio = 1.0f;

                s_i += ratio;
                Q_i += ratio * ratio;
            }
        }

        // محاسبه دترمینان ماتریس 3x3 طبق بسط ساده شده:
        // Det(A) = 1 + n^2 + S^2 + Q^2
        float detA = 1.0f + (float)(n_i * n_i) + (s_i * s_i) + (Q_i * Q_i);

        // فرمول نهایی: Weight = 10 * mower + det(A)
        cachedLaneWeights[r] = (10.0f * mower_i) + detA;
    }
}

void UpdateZombies(float dt) {
    CalculateAllLaneWeights();
    for (int i = 0; i < max_zombies; i++) {
        if (zombies[i].active) {
            // Check if zombie is dead
            if (zombies[i].hp <= 0) {
                zombiesKilledThisLevel++;

                // برای هر ۴ زامبی کشته‌شده، یک سکه ظاهر می‌شود
                if (zombiesKilledThisLevel % 4 == 0) {
                    float cx = zombies[i].rect.x + zombies[i].rect.width / 2.0f;
                    float cy = zombies[i].rect.y + zombies[i].rect.height / 2.0f;
                    SpawnCoinAtPosition(cx, cy);
                }

                zombies[i].active = false;
                continue;
            }
            
            // Restore base speed
            zombies[i].speed = zombies[i].baseSpeed;
            
            // Check if there's a chomper in this row that slows zombies
            for (int j = 0; j < cols; j++) {
                if (grid[zombies[i].row][j].hasPlant && grid[zombies[i].row][j].plant.type == chomper) {
                    // Slow down zombie by 3x
                    zombies[i].speed = zombies[i].baseSpeed / 3.0f;
                    break;
                }
            }
            
            zombies[i].isEating = false;

            // Handle smooth row changes for intelligent zombies
            if (zombies[i].changingRow) {
                // Move only vertically when changing rows, and faster than horizontal speed.
                float verticalSpeed = zombies[i].speed * 2.0f;
                float targetY = 165.0f + zombies[i].targetRow * cell_height;
                if (zombies[i].rect.y < targetY) {
                    zombies[i].rect.y += verticalSpeed * dt;
                    if (zombies[i].rect.y >= targetY) {
                        zombies[i].rect.y = targetY;
                        zombies[i].row = zombies[i].targetRow;
                        zombies[i].changingRow = false;
                    }
                } else if (zombies[i].rect.y > targetY) {
                    zombies[i].rect.y -= verticalSpeed * dt;
                    if (zombies[i].rect.y <= targetY) {
                        zombies[i].rect.y = targetY;
                        zombies[i].row = zombies[i].targetRow;
                        zombies[i].changingRow = false;
                    }
                }
            }

            int zombie_centerx = zombies[i].rect.x + zombies[i].rect.width / 2;
            int zombie_centery = zombies[i].rect.y + zombies[i].rect.height / 2;

            int col = (zombie_centerx - 315) / cell_width;
            int row = (zombie_centery - 165) / cell_height;

            if (!zombies[i].hypnotized) {
                // Normal zombies attack plants
                if (row >= 0 && row < rows && col >= 0 && col < cols) {
                    if (grid[row][col].hasPlant) {
                        if (CheckCollisionRecs(zombies[i].rect, grid[row][col].rect)) {
                            zombies[i].isEating = true;
                            grid[row][col].plant.hp -= 100.0f * dt;
                            PlayChompSound();

                            if (grid[row][col].plant.hp <= 0) {
                                grid[row][col].hasPlant = false;
                                zombies[i].isEating = false;

                            }
                        }
                    }
                    int rowIdx = zombies[i].row;

                    bool mowerExists = (currentLevel != II);
                    bool mowerUsed   = mowerExists ? lawnmowers[rowIdx].usedOnce : true;

                    // Zombie has PASSED the lawnmower completely
                    if (zombies[i].rect.x /*+ zombies[i].rect.width*/ < 315 && mowerUsed) {
                        levelLost = true;
                        // وضعیت GAMEEND و صدا در حلقه اصلی در main.c مدیریت می‌شود
                    }
                }
            }
            else {
                // Hypnotized zombies attack other zombies in the same row
                for (int j = 0; j < max_zombies; j++) {
                    if (j == i) continue;
                    if (!zombies[j].active) continue;
                    if (zombies[j].row != zombies[i].row) continue;
                    if (CheckCollisionRecs(zombies[i].rect, zombies[j].rect)) {
                        zombies[i].isEating = true;
                        zombies[j].hp -= 100.0f * dt;
                        PlayChompSound();
                        if (zombies[j].hp <= 0) {
                            // coin spawn will happen when this zombie is processed in its own update
                            zombies[j].active = false;
                        }
                        break;
                    }
                }
            }

            if (!zombies[i].isEating) {
                if (zombies[i].intelligent && !zombies[i].changingRow && !zombies[i].hypnotized) {
                    // Intelligent zombie: choose among current, upper, and lower rows
                    int currentRow = zombies[i].row;
                    int bestRow = currentRow;
                    float currentWeight = cachedLaneWeights[currentRow];
                    float bestWeight = currentWeight;

                    // Check upper row
                    if (currentRow - 1 >= 0) {
                        float upWeight = cachedLaneWeights[currentRow - 1];
                        if (upWeight < bestWeight) { // کمتر بودن وزن = ایمن‌تر بودن
                            bestWeight = upWeight;
                            bestRow = currentRow - 1;
                        }
                    }

                    // Check lower row
                    if (currentRow + 1 < rows) {
                        float downWeight = cachedLaneWeights[currentRow + 1];
                        if (downWeight < bestWeight) {
                            bestWeight = downWeight;
                            bestRow = currentRow + 1;
                        }
                    }

                    // Begin smooth move to the best row if it changed
                    if (bestRow != zombies[i].row) {
                        zombies[i].changingRow = true;
                        zombies[i].targetRow = bestRow;
                    }
                }

                // Movement:
                //  - Normal zombies move left
                //  - Hypnotized zombies move right (backwards)
                if (zombies[i].hypnotized) {
                    zombies[i].rect.x += zombies[i].speed * dt;
                } else {
                    zombies[i].rect.x -= zombies[i].speed * dt;
                }
            }

            // Hypnotized zombies disappear when they leave the screen to the right
            if (zombies[i].hypnotized && zombies[i].rect.x > 1920) {
                zombies[i].active = false;
            }
        }
    }
}

void DrawZombies(Texture2D Zombie_img, Texture2D IntelligentZombie_img, Texture2D HypnoZombie_img) {
    for (int i = 0; i < max_zombies; i++) {
        if (zombies[i].active) {
            Texture2D img = Zombie_img;
            float w = cell_width;
            float h = cell_height;

            if (zombies[i].hypnotized) {
                img = HypnoZombie_img;
                // Hypno zombies a bit bigger for emphasis
                w *= 1.4f;
                h *= 1.3f;
            } else if (zombies[i].intelligent) {
                img = IntelligentZombie_img;
                w *= 1.3;
                h *= 1.1;
            } else {
                w *= 1.1;
                h *= 1.1;
            }

            drawtexture(img, w, h, (int)zombies[i].rect.x, (int)zombies[i].rect.y);
        }
    }
}

void zombieSpawnLogicForEachLevel (float dt) {
    if (currentLevel == I) {
        if (spawnedZombies < 5) {
            timeBetweenZombies = 25.0f;
        } else if (spawnedZombies < 10) {
            timeBetweenZombies = 10.0f;
        } else {
            timeBetweenZombies = 5.0f;
        }
    }
    else if (currentLevel == II) {
        if (spawnedZombies < 1) {
            timeBetweenZombies = 60.0f;
        } else if (spawnedZombies < 5) {
            timeBetweenZombies = 25.0f;
        } else if (spawnedZombies < 10) {
            timeBetweenZombies = 15.0f;
        } else {
            timeBetweenZombies = 2.5f;
        }
    }
    else if (currentLevel == III) {
        if (spawnedZombies < 2) {
            timeBetweenZombies = 30.0f;
        } else if (spawnedZombies < 10) {
            timeBetweenZombies = 20.0f;
        }else if (spawnedZombies < 20) {
            timeBetweenZombies = 4.0f;
        } else {
            timeBetweenZombies = 1.5f;
        }
    }
    else if (currentLevel == IV) {
        if (gameTime < 20.0f) return;

        // 1. سرعت پایه: شروع از 8 ثانیه (نه 10). هر زامبی که میمیرد 0.2 ثانیه از زمان کم میکند.
        float difficulty = (float)spawnedZombies * 0.2f;
        timeBetweenZombies = 8.0f - difficulty;

        // 2. فاز وحشی: اگر بیش از 20 زامبی اسپاون شده باشند، خیلی سریعتر میشوند
        if (spawnedZombies > 20) {
            timeBetweenZombies = 2.0f;
        }

        // 3. سقف نهایی: هیچوقت کمتر از 0.5 ثانیه نشود (حد جنون)
        if (timeBetweenZombies < 0.5f) timeBetweenZombies = 0.5f;

        // نکته: برای ایجاد وقفههای کوتاه استراحت (Wave feel)
        // هر 25 زامبی، برای 5 ثانیه یک نفس راحت میدهد، بعد دوباره حمله میکند
        if (spawnedZombies > 10 && spawnedZombies % 25 == 0 && zombieSpawnTimer < 1.0f) {
            timeBetweenZombies = 5.0f;
        }
    }
    if (gameTime < initialZombieSpawnDelay) return;
    if (currentLevel != IV && spawnedZombies >= totalZombiesToSpawn) return;

    zombieSpawnTimer += dt;
    if (zombieSpawnTimer >= timeBetweenZombies) {
        zombieSpawnTimer = 0.0f;

        // انتخاب ردیف تصادفی
        int randomRow = rand() % 5;

        // تعیین نوع زامبی (هوشمند یا معمولی)
        bool spawnIntelligent = false;

        if (currentLevel == IV) {
            int chance = 20 + spawnedZombies;
            if (chance > 80) chance = 80;

            spawnIntelligent = (rand() % 100 < chance);
        } else {
            // منطق توزیع دقیق برای مراحل داستانی
            int remainingZombies = totalZombiesToSpawn - spawnedZombies;
            int remainingIntelligent = targetIntelligentZombies - spawnedIntelligentZombies;

            if (remainingIntelligent > 0) {
                // اگر به اواخر بازی رسیدیم و هنوز هوشمندها تمام نشده‌اند، مجبورش کن هوشمند بسازد
                if (remainingIntelligent >= remainingZombies) {
                    spawnIntelligent = true;
                } else {
                    // شانس ۵۰-۵۰
                    spawnIntelligent = (rand() % 2 == 0);
                }
            }
        }

        // فراخوانی توابع اسپاون
        if (spawnIntelligent) {
            SpawnIntelligentZombie(randomRow);
            spawnedIntelligentZombies++;
        } else {
            SpawnZombies(randomRow);
        }

        // افزایش شمارنده (در مرحله ۴ شاید بخواهید بی نهایت باشد، اما اینجا طبق کد شماست)
        spawnedZombies++;
    }
}
