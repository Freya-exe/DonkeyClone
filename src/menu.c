#include <stdio.h>
#include <raylib.h>
#include "game.h"

#define TAM_FONT 30
#define MENU_X 20
#define MENU_Y 20

#define MUSIC_VOLUME 0.5

void drawMenu()
{
	DrawOutlinedText("MOUSECLIMB MENU", MENU_X, MENU_Y, TAM_FONT, FONT_COLOR, BLACK, 2);
	DrawOutlinedText("1. NOVO JOGO", MENU_X, MENU_Y + 100, TAM_FONT, FONT_COLOR, BLACK, 2);
	DrawOutlinedText("2. RANKING",MENU_X, MENU_Y + 200, TAM_FONT, FONT_COLOR, BLACK, 2);
	DrawOutlinedText("3. SAIR", MENU_X, MENU_Y + 300, TAM_FONT, FONT_COLOR, BLACK, 2);
}

void handleScreenSelection(int *current_screen)
{
	if (IsKeyPressed(KEY_ONE)) *current_screen = GAMEPLAY;
	if (IsKeyPressed(KEY_TWO)) *current_screen = RANKING;
	if (IsKeyPressed(KEY_THREE)) *current_screen = QUIT;
}

void handleTitleSounds(Sound *sounds)
{
	if (IsKeyPressed(KEY_ONE)) PlaySound(sounds[1]);
	if (IsKeyPressed(KEY_TWO)) PlaySound(sounds[1]);
	if (IsKeyPressed(KEY_THREE)) PlaySound(sounds[1]);
}

void handleTitleMusic(Music music)
{
	if (!IsMusicStreamPlaying(music)) {
		PlayMusicStream(music);
		SetMusicVolume(music, MUSIC_VOLUME);
	}
	UpdateMusicStream(music);

	if (IsKeyPressed(KEY_ONE)) StopMusicStream(music);
	if (IsKeyPressed(KEY_THREE)) StopMusicStream(music);
}

void handlePause(int *current_screen, int* pause, Music* current_music){

	PauseMusicStream(*current_music);

	char pause_msg[] = "JOGO PAUSADO";
	double pause_msg_size = MeasureText(pause_msg, TAM_FONT_BIG);
	
	DrawText(pause_msg, (SCREEN_WIDTH - pause_msg_size) / 2.0, (SCREEN_HEIGHT)/2.0 - 100, TAM_FONT_BIG, FONT_COLOR);
	DrawText("[1] Continuar  [2] Menu  [3] Sair", (SCREEN_WIDTH - pause_msg_size) / 2.0, (SCREEN_HEIGHT)/2.0 - 20, TAM_FONT, FONT_COLOR);

	if (IsKeyPressed(KEY_ONE)) *pause = 0;
	if (IsKeyPressed(KEY_TWO)) *current_screen = TITLE;
	if (IsKeyPressed(KEY_THREE)) *current_screen = QUIT;

	// music
	if (IsKeyPressed(KEY_ONE)) ResumeMusicStream(*current_music);
	if (IsKeyPressed(KEY_TWO)) StopMusicStream(*current_music);

}
