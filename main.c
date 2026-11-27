#include "game.h"

int main() {
	InitWindow(800,600,"DeadDash:V0.1");
	InitAudioDevice();
	SetTargetFPS(60);

	game_context ctx={0};
	init_game(&ctx);

	while(!WindowShouldClose()) {
		float dt=GetFrameTime();
		update_game(&ctx,dt);
		draw_game(&ctx);
	}

	UnloadMusicStream(ctx.bgm);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}
