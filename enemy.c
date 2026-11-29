#include "game.h"

void update_enemies(enemy* enemies,int count,float dt,Vector2 player_pos) {
	for(int i=0;i<count;i++) {
		if(!enemies[i].active) continue;

		float dist=Vector2Distance(enemies[i].pos,player_pos);
		
		if(dist<400.0f&&dist>enemies[i].radius+10.0f) {
			Vector2 dir=Vector2Normalize(Vector2Subtract(player_pos,enemies[i].pos));
			enemies[i].pos.x+=dir.x*80.0f*dt;
			enemies[i].pos.y+=dir.y*80.0f*dt;
		}

		enemies[i].pos.x+=enemies[i].vel.x*dt;
		enemies[i].pos.y+=enemies[i].vel.y*dt;
		enemies[i].vel.x*=powf(0.85f,dt*80.0f);
		enemies[i].vel.y*=powf(0.85f,dt*80.0f);

		if(enemies[i].flash_timer>0) enemies[i].flash_timer-=dt;
		if(enemies[i].hp_show_timer>0) enemies[i].hp_show_timer-=dt;

		if(enemies[i].display_hp>enemies[i].hp) {
			enemies[i].display_hp-=100.0f*dt;
			if(enemies[i].display_hp<enemies[i].hp) enemies[i].display_hp=enemies[i].hp;
		}

		float wall_size=10.0f;
		float min_bound=wall_size+enemies[i].radius;
		float max_x=800.0f-wall_size-enemies[i].radius;
		float max_y=600.0f-wall_size-enemies[i].radius;

		if(enemies[i].pos.x<min_bound) {
			enemies[i].pos.x=min_bound;
			enemies[i].vel.x=-enemies[i].vel.x*0.5f;
		} else if(enemies[i].pos.x>max_x) {
			enemies[i].pos.x=max_x;
			enemies[i].vel.x=-enemies[i].vel.x*0.5f;
		}
		if(enemies[i].pos.y<min_bound) {
			enemies[i].pos.y=min_bound;
			enemies[i].vel.y=-enemies[i].vel.y*0.5f;
		} else if(enemies[i].pos.y>max_y) {
			enemies[i].pos.y=max_y;
			enemies[i].vel.y=-enemies[i].vel.y*0.5f;
		}
	}
}

void draw_enemies(enemy* enemies,int count) {
	for(int i=0;i<count;i++) {
		if(!enemies[i].active) continue;

		Color ec=(enemies[i].flash_timer>0)?WHITE:RED;
		DrawCircleV(enemies[i].pos,enemies[i].radius,ec);

		if(enemies[i].hp_show_timer>0&&enemies[i].hp>0) {
			float bw=enemies[i].radius*2.0f;
			float bh=6.0f;
			float bx=enemies[i].pos.x-bw/2.0f;
			float by=enemies[i].pos.y-enemies[i].radius-15.0f;

			DrawRectangle(bx,by,bw,bh,WHITE);

			float d_ratio=enemies[i].display_hp/enemies[i].max_hp;
			DrawRectangle(bx,by,bw*d_ratio,bh,YELLOW);

			float hp_ratio=(float)enemies[i].hp/(float)enemies[i].max_hp;
			DrawRectangle(bx,by,bw*hp_ratio,bh,RED);
		}
	}
}
