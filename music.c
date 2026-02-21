#include "music.h"
#include "ui.h"

// --- تعریف متغیرهای گلوبال موزیک ---
Music backgroundMUSIC;
Music shopMUSIC;
Music gameMUSIC;
Sound winSOUND;
Sound loseSOUND;
Sound plantSOUND;
Sound buttonSOUND;
Sound potatoExplosionSOUND;
Sound chompSOUND;
Sound lawnmowerSOUND;
Sound pointSOUND;
Sound pauseSOUND;
Sound hugewaveSOUND;
Sound splat;
Sound jalapenoSOUND;

extern GameScreen currentScreen;
extern GameState currentGameState;

void LoadMusic() {
    jalapenoSOUND = LoadSound("assets/music/Jalapeno.ogg");
    backgroundMUSIC = LoadMusicStream("assets/music/backgroundMUSIC.mp3");
    shopMUSIC = LoadMusicStream("assets/music/shop.mp3");
    gameMUSIC = LoadMusicStream("assets/music/game.mp3");
    // توجه: فایل‌های زیر را در پوشه assets/music قرار دهید
    // اسم‌ها را می‌توانید به دلخواه عوض کنید، فقط مسیرها را در اینجا آپدیت کنید.
    winSOUND              = LoadSound("assets/music/win.mp3");
    loseSOUND             = LoadSound("assets/music/lose.mp3");
    plantSOUND            = LoadSound("assets/music/SFX plant.ogg");
    buttonSOUND           = LoadSound("assets/music/SFX buttonclick.ogg");
    potatoExplosionSOUND  = LoadSound("assets/music/SFX potato mine.ogg");
    chompSOUND            = LoadSound("assets/music/SFX chomp.ogg");
    lawnmowerSOUND        = LoadSound("assets/music/SFX lawnmower.ogg");
    pointSOUND            = LoadSound("assets/music/SFX points.ogg");
    pauseSOUND = LoadSound("assets/music/pause.mp3");
    hugewaveSOUND = LoadSound("assets/music/hugewave.mp3");
    splat = LoadSound("assets/music/SFX splat.ogg");

    // تنظیم صدای پیش‌فرض
    SetMusicVolume(backgroundMUSIC, 0.5f);
    SetMusicVolume(shopMUSIC, 0.5f);
    SetMusicVolume(gameMUSIC, 0.5f);
    SetSoundVolume(winSOUND, 0.7f);
    SetSoundVolume(loseSOUND, 0.7f);
    SetSoundVolume(plantSOUND, 0.7f);
    SetSoundVolume(buttonSOUND, 0.7f);
    SetSoundVolume(potatoExplosionSOUND, 0.7f);
    SetSoundVolume(chompSOUND, 0.7f);
    SetSoundVolume(lawnmowerSOUND, 0.7f);
    SetSoundVolume(pointSOUND, 0.7f);

    backgroundMUSIC.looping = true;
    shopMUSIC.looping = true;
    gameMUSIC.looping = true;
}

void UnloadMusic() {
    StopMusicStream(backgroundMUSIC);
    StopMusicStream(shopMUSIC);
    StopMusicStream(gameMUSIC);

    UnloadMusicStream(backgroundMUSIC);
    UnloadMusicStream(shopMUSIC);
    UnloadMusicStream(gameMUSIC);
    UnloadSound(jalapenoSOUND);
    UnloadSound(winSOUND);
    UnloadSound(loseSOUND);
    UnloadSound(plantSOUND);
    UnloadSound(buttonSOUND);
    UnloadSound(potatoExplosionSOUND);
    UnloadSound(chompSOUND);
    UnloadSound(lawnmowerSOUND);
    UnloadSound(pointSOUND);
    UnloadSound(pauseSOUND);
    UnloadSound(hugewaveSOUND);
    UnloadSound(splat);

    // نکته: CloseAudioDevice را اینجا بردارید و فقط در انتهای main.c بگذارید.
}

void PlayWinSound() {
    StopMusicStream(gameMUSIC);
    StopMusicStream(shopMUSIC);
    StopMusicStream(backgroundMUSIC);
    StopSound(loseSOUND);
    PlaySound(winSOUND);
}

void PlayLoseSound() {
    StopMusicStream(gameMUSIC);
    StopMusicStream(shopMUSIC);
    StopMusicStream(backgroundMUSIC);
    StopSound(winSOUND);
    PlaySound(loseSOUND);
}

void PlayPlantingSound() {
    PlaySound(plantSOUND);
}

void PlayButtonClickSound() {
    PlaySound(buttonSOUND);
}

void PlayPotatoExplosionSound() {
    PlaySound(potatoExplosionSOUND);
}

void PlayChompSound() {
    PlaySound(chompSOUND);
}

void PlaySplatSound() {
    PlaySound(splat);
}

void PlayLawnmowerSound() {
    PlaySound(lawnmowerSOUND);
}

void PlayPointSound() {
    PlaySound(pointSOUND);
}

void PlayPauseSound() {
    PlaySound(pauseSOUND);
}

void PlayJalapenoSound() {
    PlaySound(jalapenoSOUND);
}

void ManageMusic() {
    // در حالت پایان بازی (GAMEEND) وقتی هنوز روی صفحه GAME هستیم،
    // هیچ موزیک پس‌زمینه‌ای پخش نکن، فقط صدای برد/باخت را بشنویم.
    if (currentScreen == GAME && currentGameState == GAMEEND) {
        StopMusicStream(backgroundMUSIC);
        StopMusicStream(shopMUSIC);
        StopMusicStream(gameMUSIC);
        return;
    }

    // 1. Menu & Level Select -> Background Music
    if (currentScreen == MENU || currentScreen == LEVEL_SELECT) {
        if (!IsMusicStreamPlaying(backgroundMUSIC)) {
            StopMusicStream(shopMUSIC);
            StopMusicStream(gameMUSIC);
            PlayMusicStream(backgroundMUSIC);
        }
        UpdateMusicStream(backgroundMUSIC);
    }
        // 2. Shop -> Shop Music
    else if (currentScreen == SHOP) {
        if (!IsMusicStreamPlaying(shopMUSIC)) {
            StopMusicStream(backgroundMUSIC);
            StopMusicStream(gameMUSIC);
            PlayMusicStream(shopMUSIC);
        }
        UpdateMusicStream(shopMUSIC);
    }
        // 3. Game -> Game Music
    else if (currentScreen == GAME) {
        if (!IsMusicStreamPlaying(gameMUSIC)) {
            StopMusicStream(backgroundMUSIC);
            StopMusicStream(shopMUSIC);
            PlayMusicStream(gameMUSIC);
        }
        UpdateMusicStream(gameMUSIC);
    }
}
