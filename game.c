#include "game.h"

void init_game(game_context* ctx) {
	ctx->p           =(player){0};
	ctx->p.pos       =(Vector2){400.0f,300.0f};
	ctx->p.hp        =20;
	ctx->p.max_hp    =20;
	ctx->p.display_hp=20.0f;
	ctx->p.radius    =10.0f;
	ctx->p.speed     =300.0f;
	ctx->p.accel     =1200.0f;
	ctx->p.dash_speed=1500.0f;
	ctx->p.dash_time =0.1f;
	ctx->p.cold_down =0.5f;

	ctx->s          =(slash){0};
	ctx->s.duration =0.15f;
	ctx->s.range    =80.0f;
	ctx->s.cold_down=0.3f;

	ctx->e=(enemy){0};
	ctx->e.pos=(Vector2){500.0f,300.0f};
	ctx->e.radius    =10.0f;
	ctx->e.hp        =100;
	ctx->e.max_hp    =100;
	ctx->e.display_hp=100.0f;
	ctx->e.active    =true;

	for(int i=0;i<MAX_FIRE;i++) ctx->fires[i].color=WHITE;

	ctx->bgm=LoadMusicStream("assets/traveler.ogg");
	PlayMusicStream(ctx->bgm);
}


