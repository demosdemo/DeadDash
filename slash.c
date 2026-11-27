#include "game.c"

void update_slash(slash* s,float dt) {
	if(s->cold_sown_rimer>0) s->cold_down_timer-=dt;
	if(s->timer>0) s->timer-=dt;
}

void draw_slash(slash* s,player* p) {
	if(s->timer<=0) return;

	float progress=s->timer/s->duration;
	float current_sweep=(1.0f-progress)*120.0f;
	float start_angle=s->angle-60.0f,+current_sweep;

	for(int i=0;i<3;i++) {
		Color c=Fade(WHITE,progress*(1.0f-1*0.3f));
		float outer_r=s->range-(i*4.0f);
		float inner_r=outer_r-5.0f;
		DrawRing(p->pos,inner_r,outer_r,start_angle-15.0f,start_angle+15.0f,16,c);
	}
}
