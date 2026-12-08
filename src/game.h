#include <raylib.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef GAME_H
#define GAME_H

#define SCREEN_WIDTH  1920
#define SCREEN_HEIGHT 1080

#define TARGET_FPS 60

#define MAX_MAPS 10
#define TILE_SIZE 16
#define SCALE 2

#define ENTITY_SCALE 2
#define FRAME_SPEED 0.3

#define TAM_FONT 30
#define TAM_FONT_BIG 60

#define TAM_RANKING 10
#define TAM_STRING_MAPA 10

#define MAX_SOUNDS 20
#define SOUND_PATH "resources/audio/sound/"

#define MAX_MUSIC 10
#define MUSIC_PATH "resources/audio/music/"

#define N_MUSIC 4
#define AUDIO_VOLUME 0.2

#define BACKGROUNDS_PATH "../resources/backgrounds/"

#define SCROLL_TITLE_QTY 3
#define SCROLL_GAME_QTY 5

#define FONT_COLOR DARKPURPLE
#define FONT_HIGHLIGHT PURPLE
#define OUTLINE_COLOR BLACK

typedef struct player {
	Vector2 pos;
	float size;
	Vector2 velocity;
	int facing_dir;
	int can_climb;
	Rectangle hitbox;
	float tick;

} Player;

typedef struct map {
	char** tiles;
    Vector2 resolution;

    Vector2 spawn_pos;
	Vector2 door_pos;

	int enemies_quantity;
	Vector2* enemies_pos;

	RenderTexture2D render_texture;

	int collisions_quantity;
	Rectangle* collisions;

	int ladders_quantity;
	Rectangle* ladders;
} Map;

typedef struct ranking_item {
	char name[20];
	double time;
} RankingItem;

typedef struct input_box {
	Rectangle box;
	int mouseOnText;
	char *text;
	int maxText;
	int letterCount;
	int done;
} InputBox;

typedef struct enemy
{
	Vector2 pos;
	Vector2 spawn_pos;
	float size;
	Vector2 velocity;
	Rectangle hitbox;
	float tick;

} Enemy;

enum {
	TITLE = 0,
	GAMEPLAY,
	ENDING,
	RANKING,
	QUIT
};

Player* makePlayer(Vector2 pos, int scale);
Enemy** makeEnemies(Vector2* pos, int quantity, int scale);
Map* read_map(FILE* map_file, Texture2D tileset, int scale);
Map** create_maps(Texture2D tileset, int scale, int* map_num);
void createMapTexture(Map* map, Texture2D tileset, Vector2 margin, int scale);

void drawMenu();
void handleScreenSelection(int *current_screen);
void handlePause(int *current_screen, int* pause, Music* current_music);

void drawTitleBackground(Texture2D* title_background, float* scroll);
void drawGameBackground(Texture2D* game_background, float* scroll);
void move_parallax_weights(Texture2D* backgrounds, float* scroll, float* weights, int quantity);
void drawTile(Vector2 tile_position, Texture2D tileset, Vector2 src_position, int scale);
void drawEntity(Rectangle entity_hitbox, Texture2D tileset, int dir, Vector2 src_position);
void drawPlayer(Player* player, Texture2D tileset, float delta_time);
void drawEnemy(Enemy* enemy, Texture2D tileset, float delta_time);
void DrawOutlinedText(const char *text, int pos_x, int pos_y, int font_size, Color color, Color outline_color, int outline_size);

void handlePlayerMovement(Player* p, Map* map, float delta_time);
void handleEnemyMovement(Enemy* enemy, Map* map, float delta_time);

void drawEndingScreen();
void handleEndingSelection(int *current_screen);

RankingItem *makeRanking(int n);
void updateRanking(RankingItem *r, int n, int index, char *name, double time);
void sortRanking(RankingItem *r, int n);
void writeRanking(RankingItem *r, int n);
void readRanking(RankingItem *r, int n);

InputBox *makeInputBox(double x, double y, double width, double height, int maxText);
void checkInput(InputBox *inputBox);
void drawInputBox(InputBox *inputBox);

void loadSounds(Sound *sounds);
void handleTitleSounds(Sound *sounds);
void handleEndingSounds(Sound *sounds);

void loadMusic(Music *music);
void handleTitleMusic(Music music);

#endif
