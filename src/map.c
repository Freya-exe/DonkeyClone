#include <raylib.h>
#include "game.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "resource_dir.h"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define MAX_MAPS 10
#define TILE_SIZE 16

Map *read_map(FILE* map_file, Texture2D tileset, int scale){

    Map* map = malloc(sizeof(Map));

    char character;
    int cols = 0;
    map->resolution = (Vector2){ 0, 1 };

    while ((character = fgetc(map_file)) != EOF)
    {
        
        if (cols > map->resolution.x){
            map->resolution.x = cols;
        }

        if (character == '\n'){
            map->resolution.y++;
            cols = 0;
        }else{
            cols++;
        }

    }

    // Map tiles
    map->tiles = (char**)malloc(map->resolution.y * sizeof(char*));

    // failed to allocate memory
    if (map == NULL) return NULL;

    // allocate memory for rows
    for (int i = 0; i < map->resolution.x; i++){
        map->tiles[i] = (char*)malloc(map->resolution.x * sizeof(char));
        if (map == NULL) return NULL;
    }

    rewind(map_file);

    Vector2 margin = {(GetRenderWidth() - map->resolution.x * TILE_SIZE * scale)/2, (GetRenderHeight() - map->resolution.y * TILE_SIZE * scale)/2};
    
    map->enemies_quantity = 0;
    int max_enemy_count = map->resolution.x * map->resolution.y;
    map->enemies_pos = (Vector2*)malloc(max_enemy_count * sizeof(Vector2));

    for (int y = 0; y < map->resolution.y; y++){
        for (int x = 0; x < map->resolution.x; x++){

            character = fgetc(map_file);

            while (character == '\n' || character == '\r')
            {
                character = fgetc(map_file);
            }
            
            if (character == 'p') map->spawn_pos = tileToPosition((Vector2){ x, y }, margin, scale);

            if (character == 'f') map->door_pos = tileToPosition((Vector2){ x, y }, margin, scale);

            if (character == 'e') {
                map->enemies_pos[map->enemies_quantity] = tileToPosition((Vector2){ x, y }, margin, scale);
                map->enemies_quantity++;
            }

            map->tiles[y][x] = character;

        }
    }

    fclose(map_file);
    
    int collision_size = 0;
    int collision_count = 0;

    int ladder_size = 0;
    int ladder_count = 0;

    const int max_rects = ((int)(map->resolution.x * map->resolution.y) % 2) ? (map->resolution.x * map->resolution.y) / 2 + 1 : (map->resolution.x * map->resolution.y) / 2;
    
    Vector2* collisions_positions = (Vector2*)malloc(max_rects * sizeof(Vector2));
    Vector2* collisions_sizes = (Vector2*)malloc(max_rects * sizeof(Vector2));

    Vector2* ladders_positions = (Vector2*)malloc(max_rects * sizeof(Vector2));
    Vector2* ladders_sizes = (Vector2*)malloc(max_rects * sizeof(Vector2));

    for (int y = 0; y < map->resolution.y; y++){
        for (int x = 0; x < map->resolution.x; x++){

            int is_platform = (map->tiles[y][x] == 'z' || map->tiles[y][x] == 'l' || map->tiles[y][x] == 'r');
            int is_last_index = (x == map->resolution.x - 1);
            int has_next_platform = (map->tiles[y][x+1] != 'z');

            if (is_platform) collision_size++;         

            // complete the rect if there isnt a 'z' in the next position
            if (collision_size != 0 && ((is_last_index && is_platform) || (!is_last_index && has_next_platform))){   

                if (collision_size >= 3){
                    map->tiles[y][x] = 'r';
                    map->tiles[y][x-collision_size+1] = 'l';
                }else if (collision_size == 1){
                    map->tiles[y][x] = 'u';
                }
                

                collisions_positions[collision_count].x = (x - collision_size + 1);
                collisions_positions[collision_count].y = y;
                collisions_sizes[collision_count].x = collision_size;
                collisions_sizes[collision_count].y = 1;

                collision_count++;
                collision_size = 0;

            }
        }
    }

    for (int x = 0; x < map->resolution.x; x++){
        for (int y = 0; y < map->resolution.y; y++){     
            
            int is_ladder = (map->tiles[y][x] == 's' || map->tiles[y][x] == 'h' || map->tiles[y][x] == 'd');

            if (is_ladder) ladder_size++;

            if (ladder_size != 0 && ((y == map->resolution.y - 1 && is_ladder) || (y < map->resolution.y - 1 && (map->tiles[y+1][x] != 's' && map->tiles[y+1][x] != 'h' && map->tiles[y+1][x] != 'd')))){

                ladders_positions[ladder_count].x = x;
                ladders_positions[ladder_count].y = (y - ladder_size + 1);
                ladders_sizes[ladder_count].x = 1;
                ladders_sizes[ladder_count].y = ladder_size;


                ladder_count++;

                ladder_size = 0;

            }
        }
    }

    map->collisions_quantity = collision_count;

    map->collisions = (Rectangle*)malloc(map->collisions_quantity * sizeof(Rectangle));

    for (int i = 0; i < map->collisions_quantity; i++){

        Vector2 position = tileToPosition(collisions_positions[i], margin, scale);

        map->collisions[i] = (Rectangle){
            (float)position.x,
            (float)position.y,
            (float)collisions_sizes[i].x * TILE_SIZE * scale,
            (float)collisions_sizes[i].y * TILE_SIZE * scale
        };
            
    }

    map->ladders_quantity = ladder_count;

    map->ladders = (Rectangle*)malloc(map->ladders_quantity * sizeof(Rectangle));

    for (int i = 0; i < map->ladders_quantity; i++){

        Vector2 position = tileToPosition(ladders_positions[i], margin, scale);

        map->ladders[i] = (Rectangle){
            (float)position.x,
            (float)position.y,
            (float)ladders_sizes[i].x * TILE_SIZE * scale,
            (float)ladders_sizes[i].y * TILE_SIZE * scale
        };

    }

    free(collisions_positions);
    free(collisions_sizes);

    map->render_texture = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);

    createMapTexture(map, tileset, margin, scale);

    return map;
}

void createMapTexture(Map* map, Texture2D tileset, Vector2 margin, int scale){

    BeginTextureMode(map->render_texture);

    //ClearBackground(BLACK);

    for (int y = 0; y < map->resolution.y; y++){
        for (int x = 0; x < map->resolution.x; x++){

            char tile = map->tiles[y][x];
            Vector2 position = tileToPosition((Vector2){x,y}, margin, scale);
            Rectangle source_rect = {16, 0, 16, 16};
            Rectangle dest_rect = {position.x, position.y, TILE_SIZE * scale, TILE_SIZE * scale};
            Vector2 origin = {0,0};

            switch (tile){
                case 'z':
                    drawTile(position, tileset, getSpritePosition(1), scale);
                    break;

                case 'u':
                    drawTile(position, tileset, getSpritePosition(9), scale);
                    break;

                case 'l':
                    drawTile(position, tileset, getSpritePosition(8), -scale);
                    break;

                case 'r':
                    drawTile(position, tileset, getSpritePosition(8), scale);
                    break;

                case 's':
                    drawTile(position, tileset, getSpritePosition(0), scale);
                    break;

                case 'h':
                    drawTile(position, tileset, getSpritePosition(0), scale);
                    break;
                
                case 'd':
                    drawTile(position, tileset, getSpritePosition(0), scale);
                    break;

                case 'f':
                    drawTile(position, tileset, getSpritePosition(7), scale);
                    break;

                default:
                    break;
            }
        }
    }

    EndTextureMode();


}

Map** create_maps(Texture2D tileset, int scale, int* map_num){

    Map** maps = (Map**)malloc(MAX_MAPS*sizeof(maps));

    int map_exists = 1;


	for (int i = 0; i < MAX_MAPS; i++){

		maps[i] = (Map*)malloc(sizeof(Map));

	}

	do{

		char map_name[10];

		snprintf(map_name, sizeof(map_name), "%s%d", "mapa", (*map_num)+1);
		strcat(map_name, ".txt");
		
		FILE* map_file = fopen(map_name, "r");

		if (map_file == NULL){

			map_exists = 0;

		} else{

			maps[*map_num] = read_map(map_file, tileset, scale);

			(*map_num)++;

		}

	} while(map_exists);

    return maps;

}