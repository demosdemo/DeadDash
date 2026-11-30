#include "game.h"

bool check_slash_hit(player* p,slash* s,enemy* enemies,int count,int* hit_index) {
	if(s->timer<=0) return false;
	
	for(int i=0;i<count;i++) {
		if(!enemies[i].active) continue;
		float dist=Vector2Distance(p->pos,enemies[i].pos);
		if(dist<s->range+enemies[i].radius) {
			Vector2 to_enemy=Vector2Subtract(enemies[i].pos,p->pos);
			float enemy_angle=atan2f(to_enemy.y,to_enemy.x)*RAD2DEG;
			float angle_diff=enemy_angle-s->angle;
			while(angle_diff>180.0f) angle_diff-=360.0f;
			while(angle_diff<-180.0f) angle_diff+=360.0f;

			if(fabsf(angle_diff)<=60.0f) {
				*hit_index=i;
				return true;
			}
		}
	}
	return false;
}

bool check_dash_hit(player* p,enemy* enemies,int count,int* hit_index) {
	if(!p->is_dash) return false;

	for(int i=0;i<count;i++) {
		if(!enemies[i].active) continue;

		float dist=Vector2Distance(p->pos,enemies[i].pos);
		if(dist<p->radius+enemies[i].radius) {
			*hit_index=i;
			return true;
		}
	}
	return false;
}
