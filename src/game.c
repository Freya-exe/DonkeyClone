#include <raylib.h>
#include "game.h"
#include "utils.h"

#define TILE_SIZE 16
#define ENTITY_SCALE 2

void drawEntity(Rectangle entity_hitbox, int dir, Vector2 src_position){

	Texture2D tileset = LoadTexture("tileset.png");

	Rectangle src = {src_position.x, src_position.y, TILE_SIZE * dir, TILE_SIZE};
	Rectangle dest = {entity_hitbox.x - (entity_hitbox.width / ENTITY_SCALE), entity_hitbox.y - (entity_hitbox.height * (ENTITY_SCALE - 1)), entity_hitbox.width * ENTITY_SCALE, entity_hitbox.height * ENTITY_SCALE};
	Vector2 origin = { 0, 0 };

	DrawTexturePro(tileset, src, dest, origin, 0, WHITE);

}

void drawPlayer(Player* player){

	if (player->velocity.x != 0 || player->velocity.y != 0 || player->can_climb){
		drawEntity(player->hitbox, -player->facing_dir, getSpritePosition(3));
	}else{
		drawEntity(player->hitbox, -player->facing_dir, getSpritePosition(2));
	}

	DrawRectangleRec(player->hitbox, RED);

}

void drawEnemy(Enemy* enemy){
	
	int dir = -((enemy->velocity.x > 0) - (enemy->velocity.x < 0));
	drawEntity(enemy->hitbox, dir, getSpritePosition(4));

}

void drawTile(Vector2 tile_position, Texture2D tileset, Vector2 src_position, int scale){

	Rectangle src = {src_position.x, src_position.y, TILE_SIZE, TILE_SIZE};
	Rectangle dest = {tile_position.x, tile_position.y, TILE_SIZE * scale, TILE_SIZE * scale};
	Vector2 origin = { 0, 0 };

	DrawTexturePro(tileset, src, dest, origin, 0, WHITE);

}
