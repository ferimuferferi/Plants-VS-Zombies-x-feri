#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "raylib.h"

#define cell_width 150
#define cell_height 175
#define max_zombies 500

#include "plants.h"
#include "lawnmower.h"
#include "ui.h"

// zombie spawning variables
extern float zombieSpawnTimer;
extern float timeBetweenZombies;
extern float initialZombieSpawnDelay;

extern int totalZombiesToSpawn;
extern int spawnedZombies;
extern int spawnedIntelligentZombies;

extern int targetIntelligentZombies;

extern float gameTime;
extern float dt;
extern enum GameState currentGameState;

typedef struct {
    Rectangle rect;
    int hp;
    float speed;
    float baseSpeed;  // Store original speed to restore after chomper effect
    int row;
    bool active;
    bool isEating;
    bool intelligent;
    bool gameover;
    bool hypnotized;
    bool changingRow;
    int targetRow;
} Zombie;

extern Zombie zombies[max_zombies];

void drawtexture (Texture2D image, float cellwid, float cellheight, int x, int y);
void InitZombie ();
void SpawnZombies(int row);
void SpawnIntelligentZombie(int row);
void UpdateZombies(float dt);
void DrawZombies(Texture2D normalImage, Texture2D intelligentImage, Texture2D hypnoImage);
void zombieSpawnLogicForEachLevel (float dt);
void ResetZombieKillCounter();

void CalculateAllLaneWeights(void);


#endif