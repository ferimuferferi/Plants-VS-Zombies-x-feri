#include "shop.h"
#include "ui.h"
#include "music.h"

int playerCoins = 100;
int shovelCount = 0;
int hypnoCount = 0;
int potatoMineCount = 0;
extern GameScreen currentScreen;
extern float bestSurvivalTime;

void SaveGame(void) {
    FILE *file = fopen("savegame.txt", "w");
    if (file == NULL) {
        printf("Error saving game!\n");
        return;
    }

    // ترتیب: سکه - بیل - هیپنو - سیب‌زمینی - خرید بتل‌پس - فعال بودن بتل‌پس - بهترین زمان
    fprintf(file, "%d %d %d %d %d %d %.2f\n",
            playerCoins,
            shovelCount,
            hypnoCount,
            potatoMineCount,
            battlePassBought ? 1 : 0,
            battlePassEnabled ? 1 : 0,
            bestSurvivalTime); // اضافه کردن زمان به فایل

    fclose(file);
    printf("Game Saved Successfully! (Time: %.2f)\n", bestSurvivalTime);
}


void LoadGame(void) {
    FILE *file = fopen("savegame.txt", "r");
    if (file != NULL) {
        int bpBoughtTemp = 0;
        int bpEnabledTemp = 0;
        float loadedTime = 0.0f;

        // تلاش برای خواندن ۷ متغیر
        // نکته مهم: اینجا فقط از %f استفاده کنید، نه %.2f
        int readCount = fscanf(file, "%d %d %d %d %d %d %f",
                               &playerCoins,
                               &shovelCount,
                               &hypnoCount,
                               &potatoMineCount,
                               &bpBoughtTemp,
                               &bpEnabledTemp,
                               &loadedTime);

        // بررسی اینکه چند متغیر با موفقیت خوانده شد
        if (readCount >= 7) {
            // فایل کامل است (ورژن جدید)
            battlePassBought = (bpBoughtTemp == 1);
            battlePassEnabled = (bpEnabledTemp == 1);
            bestSurvivalTime = loadedTime;
        }
        else if (readCount == 6) {
            // فایل ورژن متوسط (بتل‌پس دارد، اما زمان ندارد)
            battlePassBought = (bpBoughtTemp == 1);
            battlePassEnabled = (bpEnabledTemp == 1);
            bestSurvivalTime = 0.0f; // مقدار پیش‌فرض
        }
        else if (readCount >= 4) {
            // فایل خیلی قدیمی (فقط سکه و آیتم‌ها)
            battlePassBought = false;
            battlePassEnabled = false;
            bestSurvivalTime = 0.0f;
        }
        else {
            // فایل خراب یا خالی
            printf("Save file corrupted. Starting fresh.\n");
            playerCoins = 10; // مقادیر اولیه
            shovelCount = 0;
            hypnoCount = 0;
            potatoMineCount = 0;
            battlePassBought = false;
            battlePassEnabled = false;
            bestSurvivalTime = 0.0f;
        }

        fclose(file);
        printf("Game Loaded! Coins: %d, Best Time: %.2f\n", playerCoins, bestSurvivalTime);
    } else {
        printf("No save file found. Starting fresh.\n");
    }
}



void HandleShopScreen(Vector2 mouse) {
    DrawTextureFullscreen(shopBG);

    const char *coinText = TextFormat("Coins: %d", playerCoins);
    DrawText(coinText, 60, 60, 50, YELLOW);
    DrawTextureEx(coin, (Vector2){ 280.0f, 60.0f }, 0.0f, 0.6f, WHITE);

    // 3(BACK)
    Rectangle backRect = { 50, 950, 200, 80 };
    if (CheckCollisionPointRec(mouse, backRect)) {
        DrawRectangleRec(backRect, Fade(WHITE, 0.2f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            SaveGame();
            PlayButtonClickSound();
            currentScreen = MENU;
        }
    }
    DrawText("BACK", (int)backRect.x + 40, (int)backRect.y + 20, 40, RED);


    // items
    //shovel
    Rectangle shovelRect = { 550, 680, 270, 250 };
    int shovelPrice = 2;
    if (CheckCollisionPointRec(mouse, shovelRect)) {
        DrawRectangleRec(shovelRect, Fade(WHITE, 0.06f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (playerCoins >= shovelPrice) {
                playerCoins -= shovelPrice;
                shovelCount++;
                SaveGame();
                PlayButtonClickSound();
            }
        }
    }
    DrawText(TextFormat("Price: %d", shovelPrice), (int)shovelRect.x + 80, (int)shovelRect.y + 280, 30, GRAY);
    DrawText(TextFormat("Owned: %d", shovelCount), (int)shovelRect.x + 80, (int)shovelRect.y + 320, 30, GRAY);

    // hypno
    Rectangle hypnoRect = { 830, 680, 270, 250 };
    int hypnoPrice = 3;
    if (CheckCollisionPointRec(mouse, hypnoRect)) {
        DrawRectangleRec(hypnoRect, Fade(WHITE, 0.06f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (playerCoins >= hypnoPrice) {
                playerCoins -= hypnoPrice;
                hypnoCount++;
                SaveGame();
                PlayButtonClickSound();
            }
        }
    }
    DrawText(TextFormat("Price: %d", hypnoPrice), (int)hypnoRect.x + 80, (int)hypnoRect.y + 280, 30, GRAY);
    DrawText(TextFormat("Owned: %d", hypnoCount), (int)hypnoRect.x + 80, (int)hypnoRect.y + 320, 30, GRAY);

    // potato mine
    Rectangle potatoRect = { 1110, 680, 270, 250 };
    int potatoPrice = 2;
    if (CheckCollisionPointRec(mouse, potatoRect)) {
        DrawRectangleRec(potatoRect, Fade(WHITE, 0.06f));
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (playerCoins >= potatoPrice) {
                playerCoins -= potatoPrice;
                potatoMineCount++;
                SaveGame();
                PlayButtonClickSound();
            }
        }
    }
    DrawText(TextFormat("Price: %d", potatoPrice), (int)potatoRect.x + 80, (int)potatoRect.y + 280, 30, GRAY);
    DrawText(TextFormat("Owned: %d", potatoMineCount), (int)potatoRect.x + 80, (int)potatoRect.y + 320, 30, GRAY);

    // battlepass
    Rectangle battlepassRect = { 510, 150, 900, 370 };
    int battlePassPrice = 20;

    // منطق تعامل (هاور و کلیک)
    if (CheckCollisionPointRec(mouse, battlepassRect)) {
        // افکت سفید هنگام هاور (مثل سایر آیتم‌ها)
        DrawRectangleRec(battlepassRect, Fade(WHITE, 0.06f));

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (!battlePassBought) {
                // حالت خرید: اگر پول داریم بخریم
                if (playerCoins >= battlePassPrice) {
                    playerCoins -= battlePassPrice;
                    battlePassBought = true;
                    battlePassEnabled = true; // بعد از خرید خودکار فعال شود
                    SaveGame();
                    PlayButtonClickSound();
                }
            } else {
                // حالت مالکیت: تغییر وضعیت (Toggle)
                battlePassEnabled = !battlePassEnabled;
                SaveGame();
                PlayButtonClickSound();
            }
        }
    }

    // رسم متن‌ها بر اساس وضعیت
    if (!battlePassBought) {
        // متن حالت خرید
        DrawText(TextFormat("Price: %d Coins", battlePassPrice), (int)battlepassRect.x + 320, (int)battlepassRect.y + 120, 30, GRAY);
    } else {
        // متن حالت مدیریت (فعال/غیرفعال)
        if (battlePassEnabled) {
            DrawText("ACTIVE", (int)battlepassRect.x + 440, (int)battlepassRect.y + 35, 60, GREEN);
            DrawText("(Click to Disable)", (int)battlepassRect.x + 360, (int)battlepassRect.y + 180, 20, GRAY);
        } else {
            DrawText("OFF", (int)battlepassRect.x + 440, (int)battlepassRect.y + 35, 60, RED);
            DrawText("(Click to Enable)", (int)battlepassRect.x + 365, (int)battlepassRect.y + 180, 20, BLACK);
        }
    }

}
