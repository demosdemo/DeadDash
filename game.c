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

	ctx->skill_drop.active  =false;
	ctx->room.current_room_x=0;
	ctx->room.current_room_y=0;
	ctx->room.is_cleared    =false;
}

void spawn_fire_particles(game_context* ctx,int count,Vector2 pos,float s_min,float s_max,Color color,float life) {
	for(int i=0;i<count;i++) {
		if(ctx->fire_count<MAX_FIRE) {
			float angle=GetRandomValue(0,360)*DEG2RAD;
			float speed=(float)GetRandomValue((int)s_min,(int)s_max);
			ctx->fires[ctx->fire_count].pos=pos;
			ctx->fires[ctx->fire_count].vel.x=cosf(angle)*speed;
			ctx->fires[ctx->fire_count].vel.y=sinf(angle)*speed;
			ctx->fires[ctx->fire_count].life=life;
			ctx->fires[ctx->fire_count].max_life=life;
			ctx->fires[ctx->fire_count].color=color;
			ctx->fire_count++;
		}
	}
}

void spawn_blood_particles(game_context* ctx,int count,Vector2 pos,float s_min,float s_max,float life) {
	for(int i=0;i<count;i++) {
		if(ctx->blood_count<MAX_BLOOD) {
			float angle=GetRandomValue(0,360)*DEG2RAD;
			float speed=(float)GetRandomValue((int)s_min,(int)s_max);
			ctx->blood[ctx->blood_count].pos=pos;
			ctx->blood[ctx->blood_count].vel.x=cosf(angle)*speed;
			ctx->blood[ctx->blood_count].vel.y=sinf(angle)*speed;
			ctx->blood[ctx->blood_count].life=life;
			ctx->blood[ctx->blood_count].max_life=life;
			ctx->blood[ctx->blood_count].color=RED;
			ctx->blood_count++;
		}
	}

}
void trigger_shake(game_context* ctx,float timer,float power) {
	if(timer>ctx->shake_timer) {
		ctx->shake_timer=timer;
		ctx->shake_power=power;
	}
}

void update_trails(game_context* ctx,float dt) {
	if(ctx->p.is_dash) {
		ctx->trail_timer+=dt;
		if(ctx->trail_timer>=0.02f&&ctx->trail_count<MAX_AFTERIMAGE) {
			ctx->trail[ctx->trail_count].pos=ctx->p.pos;
			ctx->trail[ctx->trail_count].life=0.3f;
			ctx->trail[ctx->trail_count].max_life=0.3f;
			ctx->trail_count++;
			ctx->trail_timer=0;
		}
	}
	for(int i=0;i<ctx->trail_count;i++) {
		ctx->trail[i].life-=dt;
		if(ctx->trail[i].life<=0) {
			ctx->trail[i]=ctx->trail[ctx->trail_count-1];
			ctx->trail_count--;
			i--;
		}
	}
}

void update_player_ui(game_context* ctx,float dt) {
	if(ctx->p.invuln_timer>0) ctx->p.invuln_timer-=dt;
	if(ctx->p.display_hp>ctx->p.hp) {
		ctx->p.display_hp-=30.0f*dt;
		if(ctx->p.display_hp<ctx->p.hp) ctx->p.display_hp=ctx->p.hp;
	}
}

void handle_enemy_death(game_context* ctx) {
	if(ctx->e.hp<=0&&ctx->e.active) {
		ctx->e.hp=0;
		ctx->e.active=false;
		spawn_blood_particles(ctx,30,ctx->e.pos,200.0f,500.0f,0.8f);

		if(GetRandomValue(0,4)==0) {
			ctx->skill_drop.active=true;
			ctx->skill_drop.pos=ctx->e.pos;
			ctx->skill_drop.radius=5.0f;
		}
	}
}

void handle_collisions(game_context* ctx) {
	if(!ctx->p.is_dead&&ctx->p.invuln_timer<=0&&ctx->e.active) {
		float dist=Vector2Distance(ctx->p.pos,ctx->e.pos);
		if(dist<ctx->p.radius+ctx->e.radius) {
			ctx->p.hp-=10;
			ctx->p.invuln_timer=1.0f;
			trigger_shake(ctx,0.15f,5.0f);
			if(ctx->p.hp<=0) {
				ctx->p.hp=0;
				ctx->p.is_dead=true;
				ctx->red_o=0.6f;
				trigger_shake(ctx,0.3f,10.0f);
				spawn_blood_particles(ctx,30,ctx->p.pos,200.0f,500.0f,0.8f);
			}
		}
	}

	if(ctx->p.is_dash) {
		int hit=-1;
		if(check_dash_hit(&ctx->p,&ctx->e,1,&hit)) {
			Vector2 knock=Vector2Normalize(ctx->p.vel);
			ctx->e.vel=Vector2Scale(knock,1500.0f);
			trigger_shake(ctx,0.2f,2.0f);
			spawn_fire_particles(ctx,15,ctx->e.pos,150.0f,300.0f,WHITE,0.3f);
		}
	}

	if(ctx->s.timer>0) {
		int hit=-1;
		if(check_slash_hit(&ctx->p,&ctx->s,&ctx->e,1,&hit)) {
			if(ctx->e.flash_timer<=0) {
				Vector2 to_e=Vector2Subtract(ctx->e.pos,ctx->p.pos);
				ctx->e.vel=Vector2Scale(Vector2Normalize(to_e),1000.0f);
				ctx->e.flash_timer=0.15f;
				ctx->e.hp_show_timer=3.0f;
				ctx->e.hp-=20;
				trigger_shake(ctx,0.1f,8.0f);
				spawn_fire_particles(ctx,10,ctx->e.pos,100.0f,200.0f,WHITE,0.2f);
			}
		}
	}
}

void reset_player(game_context* ctx) {
	ctx->p.hp=ctx->p.max_hp;
	ctx->p.display_hp=ctx->p.max_hp;
	ctx->p.is_dead=false;
	ctx->p.invuln_timer=1.5f;
	ctx->p.pos=(Vector2){500.0f,300.0f};
	ctx->red_o=0.0f;
	ctx->shake_timer=0.2f;
	ctx->shake_power=6.0f;
}

void update_game(game_context* ctx,float dt) {
	UpdateMusicStream(ctx->bgm);

	Vector2 ipd={0,0};
	if(IsKeyDown(KEY_W)) ipd.y-=1;
	if(IsKeyDown(KEY_S)) ipd.y+=1;
	if(IsKeyDown(KEY_A)) ipd.x-=1;
	if(IsKeyDown(KEY_D)) ipd.x+=1;

	if(IsKeyPressed(KEY_SPACE)&&!ctx->p.is_dash&&ctx->p.cold_down_timer<=0&&!ctx->p.is_dead) {
		ctx->shake_timer=0.3f;
		ctx->shake_power=7.0f;
		ctx->p.is_dash=true;
		ctx->p.dash_timer=ctx->p.dash_time;
		ctx->p.cold_down_timer=ctx->p.cold_down;

		if(Vector2Length(ctx->p.vel)>0) ctx->p.vel=Vector2Scale(Vector2Normalize(ctx->p.vel),ctx->p.dash_speed); //why not it fucking so fucking long??????? fuck you all?????
		else ctx->p.vel=(Vector2){ctx->p.dash_speed,0};

		for(int i=0;i<15;i++) {
			if(ctx->fire_count<MAX_FIRE) {
				Vector2 push_dir=Vector2Scale(Vector2Normalize(ctx->p.vel),1.0f);
				float spread=(float)GetRandomValue(-150,150);
				float speed=(float)GetRandomValue(-150,150);
				ctx->fires[ctx->fire_count].pos=ctx->p.pos;
				ctx->fires[ctx->fire_count].vel.x=push_dir.x*speed+spread;
				ctx->fires[ctx->fire_count].vel.y=push_dir.y*speed+spread;
				ctx->fires[ctx->fire_count].life=0.25f;
				ctx->fires[ctx->fire_count].max_life=0.25f;
				ctx->fire_count++;
			}
		}
	}
	
	if(ctx->p.is_dead&&IsKeyPressed(KEY_T)) reset_player(ctx);

	if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&ctx->s.timer<=0&&!ctx->p.is_dead) {
		ctx->s.cold_down_timer=ctx->s.cold_down;
		ctx->s.timer=ctx->s.duration;
		Vector2 mouse=GetMousePosition();
		Vector2 dir=Vector2Subtract(mouse,ctx->p.pos);
		ctx->s.angle=atan2f(dir.y,dir.x)*RAD2DEG;
		trigger_shake(ctx,0.08f,4.0f);
	}

	if(ctx->p.cold_down_timer>0) {
		ctx->p.cold_down_timer-=dt;
		if(ctx->p.cold_down_timer<=0) {
			ctx->p.cold_down_timer=0.0f;
			ctx->flash_timer=0.1f;
			spawn_fire_particles(ctx,20,ctx->p.pos,200.0f,245.0f,WHITE,0.4f);
		}
	}

	if(ctx->flash_timer>0) ctx->flash_timer-=dt;

	update_player(&ctx->p,ipd,dt);
	update_slash(&ctx->s,dt);
	update_enemies(&ctx->e,1,dt,ctx->p.pos);
	update_particles(ctx->fires,&ctx->fire_count,dt);
	update_particles(ctx->blood,&ctx->blood_count,dt);

	handle_collisions(ctx);
	handle_enemy_death(ctx);
	update_trails(ctx,dt);
	update_player_ui(ctx,dt);

	if(ctx->skill_drop.active) {
		ctx->skill_drop.bob_timer+=dt*5.0f;
		float dist=Vector2Distance(ctx->p.pos,ctx->skill_drop.pos);
		if(dist<ctx->p.radius+ctx->skill_drop.radius) {
			ctx->skill_drop.active=false;

			int type=GetRandomValue(0,2);
			if(type==0) {
				ctx->p.max_hp+=10;
				ctx->p.hp=ctx->p.max_hp;
				ctx->p.display_hp=ctx->p.max_hp;
			} else if(type==1) {
				ctx->p.speed+=30.0f;
			} else {
				ctx->s.range+=15.0f;
			}
		}
	}

	if(!ctx->e.active) {
		ctx->room.is_cleared=true;
	}
	
	float wall_size=10.0f;
	float door_start=300.0f;
	float door_end=500.0f;
	float door_lr_start=200.0f;
	float door_lr_end=400.0f;

	if(ctx->room.is_cleared) {
		bool moved=false;
		
		if(!moved&&ctx->p.pos.y<wall_size+ctx->p.radius) {
			if(ctx->p.pos.x>door_start&&ctx->p.pos.x<door_end) {
				ctx->room.current_room_y--;
				ctx->p.pos.y=590;
				moved=true;
			} else {
				ctx->p.pos.y=wall_size+ctx->p.radius;
			}
		}

		if(!moved&&ctx->p.pos.y>600-wall_size-ctx->p.radius) {
			if(ctx->p.pos.x>door_start&&ctx->p.pos.x<door_end) {
				ctx->room.current_room_y++;
				ctx->p.pos.y=10;
				moved=true;
			} else {
				ctx->p.pos.y=600-wall_size-ctx->p.radius;
			}
		}

		if(!moved&&ctx->p.pos.x<wall_size+ctx->p.radius) {
			if(ctx->p.pos.y>door_lr_start&&ctx->p.pos.y<door_lr_end) {
				ctx->room.current_room_x--;
				ctx->p.pos.x=790;
				moved=true;
			} else {
				ctx->p.pos.x=wall_size+ctx->p.radius;
			}
		}

		if(!moved&&ctx->p.pos.x>800-wall_size-ctx->p.radius) {
			if(ctx->p.pos.y>door_lr_start&&ctx->p.pos.y<door_lr_end) {
				ctx->room.current_room_x++;
				ctx->p.pos.x=10;
				moved=true;
			} else {
				ctx->p.pos.x=800-wall_size-ctx->p.radius;
			}
		}

		if(moved) {
			ctx->room.is_cleared=false;
			ctx->e.active=true;
			ctx->e.pos=(Vector2){400,300};
			int difficulty=abs(ctx->room.current_room_x)+abs(ctx->room.current_room_y);
			ctx->e.max_hp=100+difficulty*20;
			ctx->e.hp=ctx->e.max_hp;
		}
	} else {
		if(ctx->p.pos.x<wall_size+ctx->p.radius) ctx->p.pos.x=wall_size+ctx->p.radius;
		if(ctx->p.pos.x>800-wall_size-ctx->p.radius) ctx->p.pos.x=800-wall_size-ctx->p.radius;
		if(ctx->p.pos.y<wall_size+ctx->p.radius) ctx->p.pos.y=wall_size+ctx->p.radius;
		if(ctx->p.pos.y>600-wall_size-ctx->p.radius) ctx->p.pos.y=600-wall_size-ctx->p.radius;
	}
}

void draw_game(game_context* ctx) {
	BeginDrawing();
	ClearBackground(BLACK);

	float sw=800; float sh=600;

	float grid_size=40;
	for(int gx=0;gx<=sw;gx+=grid_size) DrawLine(gx,0,gx,sh,Fade(WHITE,0.15f));
	for(int gy=0;gy<=sh;gy+=grid_size) DrawLine(0,gy,sw,gy,Fade(WHITE,0.15f));

	//float p_bar_w=300.0f*(ctx->p.display_hp/ctx->p.max_hp);
	//if(p_bar_w<0) p_bar_w=0;
	//DrawRectangle(20,20,300,20,WHITE);
	//DrawRectangle(20,20,p_bar_w,20,RED);
	//DrawText(TextFormat("HP:%d/%d",ctx->p.hp,ctx->p.max_hp),24,44,16,WHITE);
	//DrawText(TextFormat("Room:[%d,%d]",ctx->room.current_room_x,ctx->room.current_room_y),20,80,20,WHITE);

	float ox=0,oy=0;
	if(ctx->shake_timer>0) {
		ctx->shake_timer-=GetFrameTime();
		float cp=ctx->shake_power*(ctx->shake_timer/0.15f);
		ox=(float)GetRandomValue(-100,100)/100.0f*cp;
		oy=(float)GetRandomValue(-100,100)/100.0f*cp;
	}

	rlPushMatrix();
	rlTranslatef(ox,oy,0.01f);

	draw_enemies(&ctx->e,1);
	draw_player(&ctx->p,ctx->flash_timer);

	for(int i=0;i<ctx->trail_count;i++) {
		DrawCircleV(ctx->trail[i].pos,ctx->p.radius,Fade(BLUE,ctx->trail[i].life/ctx->trail[i].max_life));
	}

	draw_particles(ctx->fires,ctx->fire_count);
	draw_particles(ctx->blood,ctx->blood_count);
	draw_slash(&ctx->s,&ctx->p);

	if(ctx->skill_drop.active) {
		float offset_y=sinf(ctx->skill_drop.bob_timer)*5.0f;
		DrawCircleV((Vector2){ctx->skill_drop.pos.x,ctx->skill_drop.pos.y+offset_y},ctx->skill_drop.radius,GOLD);
	}

	if(!ctx->room.is_cleared) {
		DrawRectangleLinesEx((Rectangle){0,0,800,600},10,WHITE);
	} else {
		DrawRectangle(0,0,300,10,WHITE);
		DrawRectangle(0,590,300,10,WHITE);
		DrawRectangle(0,0,10,200,WHITE);
		DrawRectangle(790,0,10,200,WHITE);
		DrawRectangle(500,0,300,10,WHITE);
		DrawRectangle(500,590,300,10,WHITE);
		DrawRectangle(0,400,10,200,WHITE);
		DrawRectangle(790,400,10,600,WHITE);
	}

	rlPopMatrix();

	float p_bar_w=300.0f*(ctx->p.display_hp/ctx->p.max_hp);
	if(p_bar_w<0) p_bar_w=0;
	DrawRectangle(20,20,300,20,WHITE);
	DrawRectangle(20,20,p_bar_w,20,RED);
	DrawText(TextFormat("HP:%d/%d",ctx->p.hp,ctx->p.max_hp),24,44,16,WHITE);
	DrawText(TextFormat("Room:[%d,%d]",ctx->room.current_room_x,ctx->room.current_room_y),20,80,20,WHITE);

	if(ctx->red_o>0.0f) {
		DrawRectangle(0,0,sw,sh,Fade(RED,ctx->red_o));
		if(ctx->p.is_dead) DrawText("PRESS T TO RESPAWN",sw/2-100,sh/2-12,24,WHITE);
	}

	EndDrawing();
}
