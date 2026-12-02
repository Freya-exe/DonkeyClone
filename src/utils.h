#include <stdlib.h>
#include "game.h"
#include <math.h>

#ifndef UTILS_H
#define UTILS_H

void free_map(Map* map);
void free_enemies(Enemy** enemies, int quantity);
void unloadTextures(Texture2D* textures, int qty);
void unloadSounds(Sound* textures, int qty);
void unloadMusic(Music* textures, int qty);
Vector2 tileToPosition(Vector2 coord, Vector2 margin, int scale);
Vector2 getSpritePosition(int sprite_n);
bool checkOverlap(Rectangle player, Rectangle target);
bool checkRayCollision(Vector2 origin, Vector2 ray_dir, Rectangle target, Vector2* collision_point, Vector2* collision_normal, float* t_near_hit);
bool checkPlayerCollision(Player* player, Rectangle* target, Vector2* collision_point, Vector2* collision_normal, float* contact_time, float delta_time);
bool checkEnemyCollision(Enemy* enemy, Rectangle* target, Vector2* collision_point, Vector2* collision_normal, float* contact_time, float delta_time);


#endif