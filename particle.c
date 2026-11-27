#include "game.h"

void update_particles(particle* arr,int* count,float dt) {
    for(int i=0;i<*count;i++) {
        arr[i].pos.x+=arr[i].vel.x*dt;
        arr[i].pos.y+=arr[i].vel.y*dt;
        arr[i].life-=dt;
    }

    for(int i=0;i<*count;i++) {
        if(arr[i].life<=0) {
            arr[i]=arr[*count-1];
            (*count)--;
            i--;
        }
    }
}

void draw_particles(particle* arr,int count) {
	for(int i=0;i<count;i++) {
		float alpha=arr[i].life/arr[i].max_life;
		Color c=Fade(arr[i].color,alpha);
		float size=6.0f*alpha;
		Vector2 b_pos=(Vector2){arr[i].pos.x-size/2.0f,arr[i].pos.y-size/2.0f};
		Vector2 b_size={size,size};
		DrawRectangleV(b_pos,b_size,c);
	}
}
