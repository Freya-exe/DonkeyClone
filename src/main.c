#include "resource_dir.h"
#include "game.h"
#include "utils.h"
#include <raylib.h>
#include <time.h>

int main()
{

	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	double current_time = -1;	

	InputBox *inputBox = makeInputBox(150, 150, 500, 60, 20);

	// Create the window and OpenGL context
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "MouseClimb");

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

	double end_time, time_interval;

	int cur_map = 0;
	int map_qty = 0;

	Map** maps = create_maps(tileset, SCALE, &map_qty);

	Player* player = makePlayer(maps[cur_map]->spawn_pos, SCALE);
	Enemy** enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, SCALE);

	RankingItem* ranking = makeRanking(TAM_RANKING);
	
	readRanking(ranking, TAM_RANKING);

	int updated_ranking = 0;
	int empty_ranking_slots = 0;
	
	for (int i = 0; i < TAM_RANKING; i++) {
		if (strcmp(ranking[i].name, "[VAZIO]") == 0) {
			empty_ranking_slots++;
		}
	}
	
	Texture2D title_background[SCROLL_TITLE_QTY];

	title_background[0] = LoadTexture(BACKGROUNDS_PATH"title1.png");
	title_background[1] = LoadTexture(BACKGROUNDS_PATH"title2.png");
	title_background[2] = LoadTexture(BACKGROUNDS_PATH"title3.png");

	float scroll_title[SCROLL_TITLE_QTY] = {0};
	float title_parallax_weights[SCROLL_TITLE_QTY] = {0.25, 0.5, 0.5};

	Texture2D game_background[SCROLL_GAME_QTY];

	game_background[0] = LoadTexture(BACKGROUNDS_PATH"game1.png");
	game_background[1] = LoadTexture(BACKGROUNDS_PATH"game2.png");
	game_background[2] = LoadTexture(BACKGROUNDS_PATH"game3.png");
	game_background[3] = LoadTexture(BACKGROUNDS_PATH"game4.png");
	game_background[4] = LoadTexture(BACKGROUNDS_PATH"game5.png");

	float scroll_game[SCROLL_GAME_QTY] = {0};
	float game_parallax_weights[SCROLL_GAME_QTY] = {0.25, 0.25, 0.5, 0.5, 1};

	srand(time(NULL));
	
	int rand_music_num = 1 + (rand() % (N_MUSIC - 1));

	while (!quit && !WindowShouldClose()) {

		float delta_time = GetFrameTime();

		BeginDrawing();
		ClearBackground(BLACK);

		switch (current_screen) {
			case TITLE:

				move_parallax_weights(title_background, scroll_title, title_parallax_weights, SCROLL_TITLE_QTY);

				// draw background
				drawTitleBackground(title_background, scroll_title);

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
					winner = 0;
					updated_ranking = 0;
					inputBox->done = 0;
					strcpy(inputBox->text, "");
					inputBox->letterCount = 0;
					cur_map = 0;

					for(int i = 0; i < SCROLL_TITLE_QTY; i++){
						scroll_title[i] = 0;
					}

					for (int i = 0; i < SCROLL_GAME_QTY; i++){
						scroll_game[i] = 0;
					}

					enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, SCALE);

					// reset positions 
					player->pos = maps[cur_map]->spawn_pos;
					for (int i = 0; i < maps[cur_map]->enemies_quantity; i++) {
						enemies[i]->pos = enemies[i]->spawn_pos;
					}

				}

				break;

			case GAMEPLAY:

				drawGameBackground(game_background, scroll_game);

				//pause
				if (IsKeyPressed(KEY_TAB)) {
					pause = !pause;
				}

				if (!pause) {

					move_parallax_weights(game_background, scroll_game, game_parallax_weights, SCROLL_GAME_QTY);

					DrawTextureRec(maps[cur_map]->render_texture.texture,  (Rectangle){ 0, 0, (float)maps[cur_map]->render_texture.texture.width, -(float)maps[cur_map]->render_texture.texture.height }, (Vector2){ 0, 0 }, WHITE);	
					
					handlePlayerMovement(player, maps[cur_map], delta_time);
					
					drawPlayer(player, tileset, delta_time);

					current_music = music[rand_music_num];

					if (!IsMusicStreamPlaying(current_music)) PlayMusicStream(current_music);
					UpdateMusicStream(current_music);

					if (player->pos.y >= SCREEN_HEIGHT) {
						current_screen = ENDING;
						inputBox->done = 0;
						strcpy(inputBox->text, "");
						inputBox->letterCount = 0;
						PlaySound(sounds[4]);
						PlaySound(sounds[3]);
					}

					for (int i = 0; i < maps[cur_map]->enemies_quantity; i++)
					{
						handleEnemyMovement(enemies[i], maps[cur_map], delta_time);
						drawEnemy(enemies[i], tileset, delta_time);

						if (checkOverlap(player->hitbox, enemies[i]->hitbox)) {
							current_screen = ENDING;
							inputBox->done = 0;
							strcpy(inputBox->text, "");
							inputBox->letterCount = 0;
							PlaySound(sounds[4]);
							PlaySound(sounds[3]);
						}
					}

					// mudar mapa, map->porta deve ter uma nova localizacao baseada no proximo mapa
					// player e inimigos devem ir para suas posicoes iniciais do novo mapa...
					if (checkOverlap(player->hitbox, (Rectangle){maps[cur_map]->door_pos.x, maps[cur_map]->door_pos.y, 16*SCALE, 16*SCALE}))
					{

						// ler o mapa se existe
						if (cur_map < map_qty - 1) {

							free_enemies(enemies, maps[cur_map]->enemies_quantity);

							cur_map++;

							player = makePlayer(maps[cur_map]->spawn_pos, SCALE);
							
							enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, SCALE);

							PlaySound(sounds[0]);

						} else {

							winner = 1;

							if (current_time != -1) {
								end_time = GetTime();
								printf("end time: %.2f\n", end_time);
								time_interval = end_time - current_time;
								current_time = -1;
							}
							current_screen = ENDING;

							PlaySound(sounds[2]);
						}
					}
					
					
				} else {

					handlePause(&current_screen, &pause, &current_music);
				
				}

				break;

			case ENDING:

				if (IsMusicStreamPlaying(current_music)) StopMusicStream(current_music);
				rand_music_num = 1 + (rand() % (N_MUSIC - 1));
				
				// count time to finish the game

				move_parallax_weights(title_background, scroll_title, title_parallax_weights, SCROLL_TITLE_QTY);
				drawTitleBackground(title_background, scroll_title);


				if (winner) {

					// handle input box
					if (inputBox->done == 0 && (time_interval < ranking[TAM_RANKING - 1].time || empty_ranking_slots > 0)) {
						DrawOutlinedText("Novo recorde! Digite o seu nome:", 20, 20, TAM_FONT, FONT_COLOR, OUTLINE_COLOR, 2);
						checkInput(inputBox);
						drawInputBox(inputBox);
						DrawOutlinedText("Aperte [ENTER] para enviar o seu nome", 20, 400, TAM_FONT, FONT_COLOR, OUTLINE_COLOR, 2);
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
							printf("time: %.2f\n", time_interval);
							updateRanking(ranking, TAM_RANKING, to_update, inputBox->text, time_interval);
							current_screen = TITLE;
						}

					}
				} else {
					drawEndingScreen();

					handleEndingSelection(&current_screen);
					handleEndingSounds(sounds);

					//reset variables
					if(current_time == -1) {
						current_time = GetTime();
					}
					free_enemies(enemies, maps[cur_map]->enemies_quantity);

					pause = 0;
					winner = 0;
					updated_ranking = 0;
					inputBox->done = 0;
					strcpy(inputBox->text, "");
					inputBox->letterCount = 0;
					cur_map = 0;

					for(int i = 0; i < SCROLL_TITLE_QTY; i++){
						scroll_title[i] = 0;
					}

					for (int i = 0; i < SCROLL_GAME_QTY; i++){
						scroll_game[i] = 0;
					}

					enemies = makeEnemies(maps[cur_map]->enemies_pos, maps[cur_map]->enemies_quantity, SCALE);

					// reset positions 
					player->pos = maps[cur_map]->spawn_pos;
					for (int i = 0; i < maps[cur_map]->enemies_quantity; i++) {
						enemies[i]->pos = enemies[i]->spawn_pos;
					}
				}

				break;
			case RANKING:

				move_parallax_weights(title_background, scroll_title, title_parallax_weights, SCROLL_TITLE_QTY);
				drawTitleBackground(title_background, scroll_title);

				sortRanking(ranking, TAM_RANKING);

				char sample_msg[20]= "ABCDEFGHIJKLMNOPQRS";

				Vector2 text_size = MeasureTextEx(GetFontDefault(), sample_msg, TAM_FONT, TAM_FONT/10);
				DrawRectangle((SCREEN_WIDTH - text_size.x - 20)/2, 30, text_size.x + 20, (60 * TAM_RANKING) + 20, OUTLINE_COLOR);
				DrawRectangle((SCREEN_WIDTH - text_size.x)/2, 40, text_size.x, (60 * TAM_RANKING), FONT_COLOR);

				for (int i = 0; i < TAM_RANKING; i++) {
					char msg[100];
					sprintf(msg, "%s:\t\t%.2fs", ranking[i].name, ranking[i].time);

					DrawOutlinedText(msg, (SCREEN_WIDTH - MeasureText(msg, TAM_FONT))/2, 60 * (i+1), TAM_FONT, FONT_COLOR, OUTLINE_COLOR, 2);

				}

				char *voltar_msg = "APERTE ESPACO PARA VOLTAR";
				DrawOutlinedText(voltar_msg, (SCREEN_WIDTH - MeasureText(voltar_msg, TAM_FONT))/2, SCREEN_HEIGHT - 250, TAM_FONT, FONT_COLOR, OUTLINE_COLOR, 2);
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

	for(int i = 0; i < map_qty; i++){

		for (int i = 0; i < maps[i]->enemies_quantity; i++) {
			free(enemies[i]);
		}

		free_map(maps[i]);

	}

	free(enemies);
	free(maps);

	UnloadTexture(tileset);

	unloadTextures(title_background, SCROLL_TITLE_QTY);

	unloadTextures(game_background, SCROLL_GAME_QTY);

	unloadSounds(sounds, MAX_SOUNDS);

	unloadMusic(music, MAX_MUSIC);

	// fechar jogo
	CloseAudioDevice();
	CloseWindow();

	return 0;
}
