#include "resource_dir.h"
#include "game.h"
#include "utils.h"
#include <time.h>

int main()
{

	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	double current_time = -1;	

	InputBox *inputBox = makeInputBox(150, 150, 500, 60, 20);

	// Create the window and OpenGL context
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Donkey Kong");

	TraceLog(LOG_INFO, "%s", "INITIALIZED WINDOW");

	InitAudioDevice();

	Sound sounds[MAX_SOUNDS] = {0};
	loadSounds(sounds);

	Music music[MAX_MUSIC] = {0};
	loadMusic(music);

	Music current_music;

	SetMasterVolume(AUDIO_VOLUME);

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");
	
	SetTargetFPS(TARGET_FPS);

	Texture2D tileset = LoadTexture("tileset.png");

	int current_screen = TITLE;
	int winner = 0;
	int quit = 0;
	int pause = 0;

	int scale = 2;

	int cur_map = 0;
	int map_num = 0;

	Map** maps = create_maps(tileset, scale, &map_num);

	Player* player = makePlayer(maps[cur_map]->spawn_pos, scale);
	Enemy** enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, scale);

	float timer_player = 0;
	float timer_enemy = 0;

	RankingItem* ranking = makeRanking(TAM_RANKING);
	
	readRanking(ranking, TAM_RANKING);

	int updated_ranking = 0;
	int empty_ranking_slots = 0;
	
	for (int i = 0; i < TAM_RANKING; i++) {
		if (strcmp(ranking[i].name, "[VAZIO]") == 0) {
			empty_ranking_slots++;
		}
	}
	
	Texture2D title_background[SCROLL_T_QTY];

	title_background[0] = LoadTexture(BACKGROUNDS_PATH"title1.png");
	title_background[1] = LoadTexture(BACKGROUNDS_PATH"title2.png");
	title_background[2] = LoadTexture(BACKGROUNDS_PATH"title3.png");

	Texture2D game_background[SCROLL_G_QTY];

	game_background[0] = LoadTexture(BACKGROUNDS_PATH"game1.png");
	game_background[1] = LoadTexture(BACKGROUNDS_PATH"game2.png");
	game_background[2] = LoadTexture(BACKGROUNDS_PATH"game3.png");
	game_background[3] = LoadTexture(BACKGROUNDS_PATH"game4.png");
	game_background[4] = LoadTexture(BACKGROUNDS_PATH"game5.png");

	float scroll_t[3] = {0};

	float scroll_g[SCROLL_G_QTY] = {0};

	srand(time(NULL));
	
	int rand_music_num = 1 + (rand() % (N_MUSIC - 1));

	while (!quit && !WindowShouldClose()) {

		float delta_time = GetFrameTime();

		BeginDrawing();
		ClearBackground(BLACK);

		switch (current_screen) {
			case TITLE:

				scroll_t[0] -= 0.25;
				scroll_t[1] -= 0.5;
				scroll_t[2] -= 0.5;

				for(int i = 0; i < SCROLL_T_QTY; i++){
					if (scroll_t[i] <= -title_background[i].width*4) scroll_t[i] = 0;
				}

				// draw background
				drawTitleBackground(title_background, scroll_t);

				// music
				handleTitleMusic(music[0]);
				current_music = music[0];

				// handle menu
				handleScreenSelection(&current_screen);
				handleTitleSounds(sounds);
				drawMenu();
				
				if (IsKeyPressed(KEY_ONE)) {

					if(current_time == -1) {
						current_time = GetTime();
					}

					free_enemies(enemies, maps[cur_map]->enemies_quantity);

					//reset variables
					pause = 0;
					current_time = -1;
					winner = 0;
					updated_ranking = 0;
					inputBox->done = 0;
					strcpy(inputBox->text, "");
					inputBox->letterCount = 0;
					cur_map = 0;

					for(int i = 0; i < SCROLL_T_QTY; i++){
						scroll_t[i] = 0;
					}

					for (int i = 0; i < SCROLL_G_QTY; i++){
						scroll_g[i] = 0;
					}

					enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, scale);

					// reset positions 
					player->pos = maps[cur_map]->spawn_pos;
					for (int i = 0; i < maps[cur_map]->enemies_quantity; i++) {
						enemies[i]->pos = enemies[i]->spawn_pos;
					}

				}

				break;

			case GAMEPLAY:

				drawGameBackground(game_background, scroll_g);

				//pause
				if (IsKeyPressed(KEY_TAB)) {
					pause = !pause;
				}

				if (!pause) {

					// handle background variables
					scroll_g[0] -= 0.25;
					scroll_g[1] -= 0.25;
					scroll_g[2] -= 0.50;
					scroll_g[3] -= 0.50;
					scroll_g[4] -= 1.00;

					for (int i = 0; i < 5; i++){
						if (scroll_g[i] <= -game_background[i].width*4) scroll_g[i] = 0;
					}

					//draw map
					DrawTextureRec(maps[cur_map]->render_texture.texture,  (Rectangle){ 0, 0, (float)maps[cur_map]->render_texture.texture.width, -(float)maps[cur_map]->render_texture.texture.height }, (Vector2){ 0, 0 }, WHITE);	
					
					handlePlayerMovement(player, maps[cur_map], delta_time);
					
					drawPlayer(player, tileset, &timer_player, delta_time);

					current_music = music[rand_music_num];

					if (!IsMusicStreamPlaying(current_music)) PlayMusicStream(current_music);
					UpdateMusicStream(current_music);

					for (int i = 0; i < maps[cur_map]->enemies_quantity; i++)
					{
						handleEnemyMovement(enemies[i], maps[cur_map], delta_time);
						drawEnemy(enemies[i], tileset, &timer_enemy, delta_time);

						if (checkOverlap(player->hitbox, enemies[i]->hitbox)) {
							current_screen = ENDING;
							winner = 0;
							inputBox->done = 0;
							strcpy(inputBox->text, "");
							inputBox->letterCount = 0;
							PlaySound(sounds[4]);
							PlaySound(sounds[3]);
						}
					}

					// mudar mapa, map->porta deve ter uma nova localizacao baseada no proximo mapa
					// player e inimigos devem ir para suas posicoes iniciais do novo mapa...
					if (checkOverlap(player->hitbox, (Rectangle){maps[cur_map]->door_pos.x, maps[cur_map]->door_pos.y, 16*scale, 16*scale}))
					{

						// ler o mapa se existe
						if (cur_map < map_num) {

							free_enemies(enemies, maps[cur_map]->enemies_quantity);

							cur_map++;

							player = makePlayer(maps[cur_map]->spawn_pos, scale);
							
							enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, scale);

							PlaySound(sounds[0]);

						} else {

							winner = 1;
							current_screen = ENDING;

							PlaySound(sounds[2]);
						}
					}
					
					
				} else {

					handlePause(&current_screen, &pause, &current_music);
				
				}

				break;

			case ENDING:
				if (IsMusicStreamPlaying(current_music))
					StopMusicStream(current_music);
				
				for(int i = 0; i < SCROLL_T_QTY; i++){
					scroll_t[i] = 0;
				}

				rand_music_num = 1 + (rand() % (N_MUSIC - 1));
				
				// count time to finish the game
				double end_time, time_interval;
				if (current_time != -1) {
					end_time = GetTime();
					time_interval = end_time - current_time;
					current_time = -1;
				}
				
				
				// reset positions
				player->pos = maps[cur_map]->spawn_pos;

				for (int i = 0; i < maps[cur_map]->enemies_quantity; i++) {
					enemies[i]->pos = enemies[i]->spawn_pos;
				}

				if (winner) {
					// handle input box
					if (inputBox->done == 0 && (time_interval < ranking[TAM_RANKING - 1].time || empty_ranking_slots > 0)) {
						DrawText("Novo recorde! Digite o seu nome:", 20, 20, TAM_FONT, FONT_COLOR);
						checkInput(inputBox);
						drawInputBox(inputBox);
						DrawText("Aperte [ENTER] para enviar o seu nome", 20, 400, TAM_FONT, FONT_COLOR);
					} else {
						current_screen = TITLE;
					}

					if (inputBox->done == 1) {
						sortRanking(ranking, TAM_RANKING);

						int to_update = -1;
						for (int i = 0; i < TAM_RANKING; i++) {
							if (strcmp(ranking[i].name, "[VAZIO]") == 0 && updated_ranking == 0) {
								to_update = i;
								updated_ranking = 1;
								empty_ranking_slots--;
							}
						}
						if (updated_ranking == 0) {
							to_update = TAM_RANKING - 1;
							updated_ranking = 1;
						}
						if (updated_ranking == 1 && to_update >= 0) {
							updateRanking(ranking, TAM_RANKING, to_update, inputBox->text, time_interval);
							current_screen = TITLE;
						}

					}
				} else {
					drawEndingScreen();
					handleEndingSelection(&current_screen);
					handleEndingSounds(sounds);
				}

				break;
			case RANKING:

				sortRanking(ranking, TAM_RANKING);
				for (int i = 0; i < TAM_RANKING; i++) {
					char msg[100];
					sprintf(msg, "%s:\t\t%.2fs", ranking[i].name, ranking[i].time);
					DrawText(msg, 20, i * 30, TAM_FONT, FONT_COLOR);
				}
				char *voltar_msg = "APERTE ESPACO PARA VOLTAR";
				DrawText(voltar_msg, (SCREEN_WIDTH - MeasureText(voltar_msg, TAM_FONT))/2, SCREEN_HEIGHT - 50, TAM_FONT, FONT_COLOR);
				if (IsKeyPressed(KEY_SPACE)) current_screen = TITLE;
				if (IsKeyPressed(KEY_SPACE)) PlaySound(sounds[1]);

				if (!IsMusicStreamPlaying(music[0])) {
					PlayMusicStream(music[0]);
					current_music = music[0];
				}
				UpdateMusicStream(current_music);

				break;

			case QUIT:
				quit = 1;
				break;
		}
		EndDrawing();
	}
	
	// salvar ranking
	writeRanking(ranking, TAM_RANKING);

	// liberar memoria utilizada
	free(inputBox->text);
	free(inputBox);

	free(player);

	for(int i = 0; i < map_num; i++){

		for (int i = 0; i < maps[i]->enemies_quantity; i++) {
			free(enemies[i]);
		}

		free_map(maps[i]);

	}

	free(enemies);
	free(maps);

	UnloadTexture(tileset);

	unloadTextures(title_background, SCROLL_T_QTY);

	unloadTextures(game_background, SCROLL_G_QTY);

	unloadSounds(sounds, MAX_SOUNDS);

	unloadMusic(music, MAX_MUSIC);

	// fechar jogo
	CloseAudioDevice();
	CloseWindow();

	return 0;
}
