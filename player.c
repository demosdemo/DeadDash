#include "game.h"

void update_player(player* p,float dt) {
	if(p->is_dead) return;
	if(p->is_dash) {
		p->dash_timer-=dt;
		if(p->dash_timer<=0) {
			p->is_dash=false;
			p->vel=Vector2Scale(p->vel,0.2f);
		}
	}

	if(!p->is_dash) {
		Vector2 ipd={0,0};
		if(IsKeyDown(KEY_W)) ipd.y-=1;
		if(IsKeyDown(KEY_S)) ipd.y+=1;
		if(IsKeyDown(KEY_A)) ipd.x-=1;
		if(IsKeyDown(KEY_D)) ipd.x+=1;

		if(Vector2Length(ipd)>0) {
			ipd=Vector2Normalize(ipd);
			p->vel.x+=ipd.x*p->accel*dt;
			p->vel.y+=ipd.y*p->accel*dt;

			if(Vector2Length(p->vel)>p->speed) {
				p->vel=Vector2Normalize(p->vel);
				p->vel.x*=p->speed;
				p->vel.y*=p->speed;
			}
		} else {
			p->vel.x=0.0f;
			p->vel.y=0.0f;
		}
	}
	p->pos.x+=p->vel.x*dt
	p->pos.y+=p->vel.y*dt
}

void draw_player(player* p,float flash_timer) {
	if(p->is_dead) return;
	
	float t=1.0f-(p->cold_down_timer/p->cold_down);
	if(t<0.0f) t=0.0f;
	if(t>1.0f) t=1.0f;

	Color player_color=ColorLerp(RED,BLUE,t);
	float current_radius=p->radius;

	if(flash_timer>0) {
		player_color=WHITE;
		current_radius=p->radius*1.3f;
	}

	DrawCircleV(p->pos,current_radius,player_color);
}
