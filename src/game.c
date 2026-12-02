#include "game.h"
#include "utils.h"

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

void drawTitleBackground(Texture2D* title_background, float* scroll){

	DrawTextureEx(title_background[0], (Vector2){scroll[0],0}, 0, 4.0f, WHITE);
	DrawTextureEx(title_background[0], (Vector2){title_background[0].width*4 + scroll[0], 0}, 0, 4.0f, WHITE);

	DrawTextureEx(title_background[1], (Vector2){scroll[1], 20}, 0, 4.0f, WHITE);
	DrawTextureEx(title_background[1], (Vector2){title_background[1].width*4 + scroll[1], 20}, 0, 4.0f, WHITE);

	DrawTextureEx(title_background[2], (Vector2){scroll[2], 40}, 0, 4.0f, WHITE);
	DrawTextureEx(title_background[2], (Vector2){title_background[2].width*4 + scroll[2], 40}, 0, 4.0f, WHITE);

}

void drawGameBackground(Texture2D* game_background, float* scroll){

	DrawTextureEx(game_background[0], (Vector2){scroll[0],0}, 0, 4.0f, DARKPURPLE);
	DrawTextureEx(game_background[0], (Vector2){game_background[0].width*4 + scroll[0],0}, 0, 4.0f, DARKPURPLE);

	DrawTextureEx(game_background[1], (Vector2){scroll[1],10}, 0, 4.0f, DARKPURPLE);
	DrawTextureEx(game_background[1], (Vector2){game_background[1].width*4 + scroll[1],10}, 0, 4.0f, DARKPURPLE);

	DrawTextureEx(game_background[2], (Vector2){scroll[2],10}, 0, 4.0f, DARKPURPLE);
	DrawTextureEx(game_background[2], (Vector2){game_background[2].width*4 + scroll[2],10}, 0, 4.0f, DARKPURPLE);

	DrawTextureEx(game_background[3], (Vector2){scroll[3],20}, 0, 4.0f, DARKPURPLE);
	DrawTextureEx(game_background[3], (Vector2){game_background[3].width*4 + scroll[3],30}, 0, 4.0f, DARKPURPLE);

	DrawTextureEx(game_background[4], (Vector2){scroll[4],20}, 0, 4.0f, DARKPURPLE);
	DrawTextureEx(game_background[4], (Vector2){game_background[4].width*4 + scroll[4],30}, 0, 4.0f, DARKPURPLE);

}