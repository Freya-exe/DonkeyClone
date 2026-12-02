#include <raylib.h>
#include "game.h"
#include "utils.h"

#define TILE_SIZE 16
#define ENTITY_SCALE 2
#define FRAME_SPEED 0.3



void drawEntity(Rectangle entity_hitbox, Texture2D tileset, int dir, Vector2 src_position){

	Rectangle src = {src_position.x, src_position.y, TILE_SIZE * dir, TILE_SIZE};
	Rectangle dest = {entity_hitbox.x - (entity_hitbox.width / ENTITY_SCALE), entity_hitbox.y - (entity_hitbox.height * (ENTITY_SCALE - 1)), entity_hitbox.width * ENTITY_SCALE, entity_hitbox.height * ENTITY_SCALE};
	Vector2 origin = { 0, 0 };

	DrawTexturePro(tileset, src, dest, origin, 0, WHITE);

}

void drawPlayer(Player* player, Texture2D tileset, float* timer, float delta_time){

	if (*timer <= FRAME_SPEED * 2) (*timer) += delta_time;

	if (player->velocity.x != 0 || player->velocity.y != 0 || player->can_climb){
		if (*timer < FRAME_SPEED){
			drawEntity(player->hitbox, tileset, -player->facing_dir, getSpritePosition(3));
		} else if (*timer >= FRAME_SPEED && *timer <= 2 * FRAME_SPEED){
			drawEntity(player->hitbox, tileset, -player->facing_dir, getSpritePosition(4));
		} else if (*timer > 2 * FRAME_SPEED){
			drawEntity(player->hitbox, tileset, -player->facing_dir, getSpritePosition(4));
			*timer = 0;
		}
		
	}else{
		drawEntity(player->hitbox, tileset, -player->facing_dir, getSpritePosition(2));
	}

}

void drawEnemy(Enemy* enemy, Texture2D tileset, float* timer, float delta_time){

	if (*timer <= FRAME_SPEED * 2) (*timer) += delta_time;
	
	int dir = -((enemy->velocity.x > 0) - (enemy->velocity.x < 0));

	if (*timer < FRAME_SPEED){
		drawEntity(enemy->hitbox, tileset, dir, getSpritePosition(5));
	} else if (*timer >= FRAME_SPEED && *timer <= 2 * FRAME_SPEED){
		drawEntity(enemy->hitbox, tileset, dir, getSpritePosition(6));
	} else if (*timer > 2 * FRAME_SPEED){
		drawEntity(enemy->hitbox, tileset, dir, getSpritePosition(6));
		*timer = 0;
	}
	
}

void drawTile(Vector2 tile_position, Texture2D tileset, Vector2 src_position, int scale){

	int dir = (scale > 0) - (scale < 0);

	Rectangle src = {src_position.x, src_position.y, TILE_SIZE * dir, TILE_SIZE};
	Rectangle dest = {tile_position.x, tile_position.y, TILE_SIZE * scale, TILE_SIZE * scale};
	Vector2 origin = { 0, 0 };


	DrawTexturePro(tileset, src, dest, origin, 0, WHITE);

}
