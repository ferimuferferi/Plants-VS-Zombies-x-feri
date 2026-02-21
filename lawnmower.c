#include "lawnmower.h"
#include "plants.h" // for definition of rows and cell_height
#include "zombie.h"
#include "music.h"

Lawnmower lawnmowers[rows];

void InitLawnmower () {
    for (int i = 0; i < rows; i++) {
        lawnmowers[i].active = false;
        lawnmowers[i].usedOnce = false;
        lawnmowers[i].row = i;
        lawnmowers[i].speed = 300.0f;
        lawnmowers[i].rect.x = 315;
        lawnmowers[i].rect.y = 165 + i * cell_height; // Match grid starting position
        lawnmowers[i].rect.height = cell_height;
        lawnmowers[i].rect.width = cell_width;
    }
}

void UpdateLawnmower (float dt, Texture2D img) {
    for (int i = 0; i < rows; i++) {
        // Check for collisions with zombies in the same row
        for (int z = 0; z < max_zombies; z++) {
            if (zombies[z].active && zombies[z].row == i) {
                if (CheckCollisionRecs(lawnmowers[i].rect, zombies[z].rect)) {
                    // Activate lawnmower if not already active
                    if (!lawnmowers[i].active) {
                        lawnmowers[i].active = true;
                        lawnmowers[i].usedOnce = true;
                        PlayLawnmowerSound();
                    }
                    // Kill the zombie
                    zombies[z].hp = 0;
                    zombies[z].active = false;
                }
            }
        }
        
        // Move the lawnmower if it's active
        if (lawnmowers[i].active) {
            lawnmowers[i].rect.x += lawnmowers[i].speed * dt;
            
            // Deactivate lawnmower when it goes off screen
            if (lawnmowers[i].rect.x > 315 + 8 * cell_height) {
                lawnmowers[i].active = false;
                lawnmowers[i].rect.x = 0;
                lawnmowers[i].rect.y = 0;
            }
        }
        
        // Draw the lawnmower at its current position (only if not used or currently active)
        if (!lawnmowers[i].usedOnce || lawnmowers[i].active) {
            drawtexture(img, cell_width, cell_height, (int)lawnmowers[i].rect.x, (int)lawnmowers[i].rect.y);
        }
    }
}
