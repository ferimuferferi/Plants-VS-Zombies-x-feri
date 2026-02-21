#ifndef MUSIC_H
#define MUSIC_H

#include "raylib.h"

void ManageMusic(void);

void LoadMusic(void);
void UnloadMusic(void);

void PlayWinSound();
void PlayLoseSound();
void PlayPlantingSound();
void PlayButtonClickSound();
void PlayPotatoExplosionSound();
void PlayChompSound();
void PlayLawnmowerSound();
void PlayPointSound();
void PlayPauseSound();
void PlaySplatSound();
void PlayJalapenoSound();

#endif
