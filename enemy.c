#include "game.h"
#include <raymath.h>

void update_enemies(enemy* enemies,int count,float dt,Vector2 player_pos) {
	for(int i=0;i<count;i++) {
		if(!enemies[i].active) continue;

		float dist=Vector2Distance(enemies[i].pos,player_pos);
		Vector2 dir={0,0};

		if(dist>enemies[i].radius+10.0f) {
			dir=Vector2Normalize(Vector2Subtract(player_pos,enemies[i].pos));
		}

		if(enemies[i].type==0) {
			if(dist<400.0f) {
				enemies[i].pos.x+=dir.x*80.0f*dt;
				enemies[i].pos.y+=dir.y*80.0f*dt;
			}
		} else if(enemies[i].type==1) {
			if(enemies[i].is_dashing) {
				enemies[i].pos.x+=dir.x*400.0f*dt;
				enemies[i].pos.y+=dir.y*400.0f*dt;
				enemies[i].dash_timer-=dt;

				if(enemies[i].dash_timer<=0.0f) {
					enemies[i].is_dashing=false;
					enemies[i].dash_timer=1.0f;
				}
			} else {
				if(dist<400.0f) {
					enemies[i].pos.x+=dir.x*40.0f*dt;
					enemies[i].pos.y+=dir.y*40.0f*dt;
				}

				enemies[i].dash_timer-=dt;
				if(enemies[i].dash_timer<=0.0f) {
					enemies[i].is_dashing=true;
					enemies[i].dash_timer=0.25f;
					enemies[i].flash_timer=0.25f;
				}
			}
		}

		enemies[i].pos.x+=enemies[i].vel.x*dt;
		enemies[i].pos.y+=enemies[i].vel.y*dt;
		enemies[i].vel.x*=powf(0.85f,dt*80.0f);
		enemies[i].vel.y*=powf(0.85f,dt*80.0f);

		if(enemies[i].pos.x<enemies[i].radius) enemies[i].pos.x=enemies[i].radius;
		if(enemies[i].pos.x>800-enemies[i].radius) enemies[i].pos.x=800-enemies[i].radius;
		if(enemies[i].pos.y<enemies[i].radius) enemies[i].pos.y=enemies[i].radius;
		if(enemies[i].pos.y>600-enemies[i].radius) enemies[i].pos.y=600-enemies[i].radius;

		if(enemies[i].flash_timer>0) enemies[i].flash_timer-=dt;
		if(enemies[i].hp_show_timer>0) enemies[i].hp_show_timer-=dt;
		if(enemies[i].display_hp> enemies[i].hp) {
			enemies[i].display_hp-=100.0f*dt;
			if(enemies[i].display_hp<enemies[i].hp) enemies[i].display_hp=enemies[i].hp;
		}
	}
}

void draw_enemies(enemy* enemies,int count) {
	for(int i=0;i<count;i++) {
		if(!enemies[i].active) continue;

		Color ec=RED;
		if(enemies[i].type==1) ec=ORANGE;

		if(enemies[i].is_dashing) ec=WHITE;
		else if(enemies[i].flash_timer>0) ec=WHITE;

		DrawCircleV(enemies[i].pos,enemies[i].radius,ec);
		if(enemies[i].hp_show_timer>0&&enemies[i].hp>0) {
			float bw=enemies[i].radius*2.0f;
			float bh=6.0f;
			float bx=enemies[i].pos.x-bw/2.0f;
			float by=enemies[i].pos.y-enemies[i].radius-15.0f;

			DrawRectangle(bx,by,bw,bh,WHITE);
			float d_ratio=enemies[i].display_hp/enemies[i].max_hp;
			DrawRectangle(bx,by,bw*d_ratio,bh,RED);
			float hp_ratio=(float)enemies[i].hp/(float)enemies[i].max_hp;
			DrawRectangle(bx,by,bw*hp_ratio,bh,RED);
		}
	}
}
