#ifndef PLANTS_H
#define PLANTS_H

#include "raylib.h"
#include "music.h"

#define rows 5
#define cols 10

#define cell_width 150
#define cell_height 175
#define plantCountInGame 7

#define max_peas 3000

typedef enum {
    sunflower,
    peashooter,
    chomper,
    rose,
    potato_mine,
    hypnoshroom,
    jalapeno
} plantType;

typedef struct {
    plantType type;
    int hp;
    float time;
    bool selected;
    bool firstSun;
    int cost;
} Plant;

typedef struct {
    Rectangle rect;
    bool hasPlant;
    Plant plant;
} Cell;

typedef struct {
    Rectangle rect;
    bool active;
    int damage;
    float speed;
    int row;
} Pea;

extern Cell grid[rows][cols];
extern plantType selectedPlantType;
extern float cooldown[plantCountInGame];
extern float currentCooldown[plantCountInGame];


static int plantCost(plantType type)
{
    if (type == sunflower) return 50;
    else if (type == peashooter) return 100;
    else if (type == chomper) return 150;
    else if (type == rose) return 150;
    else if (type == potato_mine) return 25;
    else if (type == hypnoshroom) return 125;
    else if (type == jalapeno) return 125;
    return 0;
}

void InitGrid();
void SelectPlant ();
void Planting (Vector2 mousePosition, int* sunCount);
void drawtexture (Texture2D image, float cellwid, float cellheight, int x, int y);
void DrawPlants (Texture2D sunflowerIMG, Texture2D peashooterIMG, Texture2D chomperIMG, Texture2D rose_img, Texture2D potato_mine_img, Texture2D hypno_img, Texture2D jalapeno_img);
void UpdatePlants (int * sunCount, float dt, Texture2D sun_img);
void cooldownBar (plantType type, int x, int y);
void InitPeas();
void DrawPeas();

#endif