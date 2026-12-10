#include <raylib.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "utils.h"

#define MOVE_SPEED 150
#define GRAVITY 150
#define TILE_SIZE 16

Player* makePlayer(Vector2 pos, int scale) {
	Player* p = malloc(sizeof(Player));

	p->size = TILE_SIZE * scale * 0.75;
	p->pos.x = pos.x;
	p->pos.y = pos.y;
	p->velocity = (Vector2){0, 0};
	p->facing_dir = 1;
	p->can_climb = 0;
	p->hitbox = (Rectangle){pos.x, pos.y, p->size, p->size};
	p->tick = 0;
	return p;

}

void handlePlayerMovement(Player* player, Map* map, float delta_time)
{
	// Reset horizontal velocity (no inertia)
	player->velocity.x = 0;
	player->velocity.y = 0;

	// Movement input
	if (IsKeyDown(KEY_RIGHT)) { player->velocity.x = MOVE_SPEED; player->facing_dir = 1; }
	if (IsKeyDown(KEY_DOWN) && player->can_climb) player->velocity.y = MOVE_SPEED;
	if (IsKeyDown(KEY_LEFT)) { player->velocity.x = -MOVE_SPEED; player->facing_dir = -1; }
	if (IsKeyDown(KEY_UP) && player->can_climb) player->velocity.y = -MOVE_SPEED;
	if (!player->can_climb) player->velocity.y = GRAVITY;

	// Screen boundaries
	if ((player->pos.x >= (GetScreenWidth() - player->size)) && (player->velocity.x > 0)) player->velocity.x = 0;
	if ((player->pos.x <= 0) && (player->velocity.x < 0)) player->velocity.x = 0;

	Vector2 collision_point = { 0, 0 };
	Vector2 collision_normal = { 0, 0 };
	float contact_time = 0;

	// Solid collision detection
	for (int i = 0; i < map->collisions_quantity; i++){
		if (checkPlayerCollision(player, &map->collisions[i], &collision_point, &collision_normal, &contact_time, delta_time)){

			// counter velocity on each axis
			player->velocity.x += collision_normal.x * fabs(player->velocity.x) * (1-contact_time);
			player->velocity.y += collision_normal.y * fabs(player->velocity.y) * (1-contact_time);

		}

	}

	player->can_climb = 0;

	// Handle ladder
	for (int i = 0; i < map->ladders_quantity; i++){
		if(checkOverlap(player->hitbox, map->ladders[i])){
			player->can_climb = 1;
			if(player->pos.y < (map->ladders[i].y - player->hitbox.height)){
			player->velocity.y = fabs(player->velocity.y);
			}
		}
	}

	// Apply velocity
	player->pos.x += player->velocity.x * delta_time;
	player->pos.y += player->velocity.y * delta_time;

	// Update player rectanle position
	player->hitbox = (Rectangle){player->pos.x, player->pos.y, player->size, player->size};

}
