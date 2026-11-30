#include "game.h"

int main() {
	SetConfigFlags(FLAG_WINDOW_HIGHDPI);
	InitWindow(800,600,"DeadDash:v0.3_r1");

	InitAudioDevice();
	SetTargetFPS(60);

	RenderTexture2D target=LoadRenderTexture(GW,GH);
	SetTextureFilter(target.texture,TEXTURE_FILTER_POINT);

	game_context ctx={0};
	init_game(&ctx);
	while(!WindowShouldClose()) {
		float dt=GetFrameTime();

		float sw=(float)GetScreenWidth();
		float sh=(float)GetScreenHeight();
		float scale=fminf(sw/GW,sh/GH);
		float dw=GW*scale,dh=GH*scale;
		float ox=(sw-dw)*0.5f;
		float oy=(sh-dh)*0.5f;

		Vector2 mp=GetMousePosition();
		ctx.mouse_pos=(Vector2){(mp.x-ox)/scale,(mp.y-oy)/scale};

		update_game(&ctx,dt);

		BeginTextureMode(target);
		draw_game(&ctx);
		EndTextureMode();

		BeginDrawing();
		ClearBackground(BLACK);
		Rectangle src={0,0,GW,-GH};
		Rectangle dst={ox,oy,dw,dh};
		DrawTexturePro(target.texture,src,dst,(Vector2){0,0},0.0f,WHITE);
		EndDrawing();
	}

	UnloadRenderTexture(target);
	UnloadMusicStream(ctx.bgm);
	CloseAudioDevice();
	CloseWindow();
}
