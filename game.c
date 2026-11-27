#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <math.h>
#include <stdio.h>

#define MAX_AFTERIMAGE 10
#define MAX_FIRE 1024
#define MAX_ENEMIES 1
#define MAX_BLOOD 1024
#define MAX_GRID 300

typedef struct {
	Vector2 pos;
	Vector2 vel;
	float life;
	float maxlife;
	Color color;
} particle;

typedef struct {
	Vector2 pos;
	float radius;
	float flash_timer;
	Vector2 vel;

	int hp;
	int max_hp;
	float display_hp;
	float hp_show_timer;

	bool active;
} enemy;

int main() {
	int sw=800; //screen width heigh
	int sh=600;
	InitWindow(sw,sh,"test");
	InitAudioDevice();
	SetTargetFPS(60);

	Vector2 player_p={sw/2.0f,sh/2.0f}; //on the mid
	Vector2 player_vel={0,0}; //speed
	int player_hp=20;
	int player_max_hp=20;
	float player_invuln_timer=0.0f;
	bool player_is_dead=false;
	float player_display_hp=20.0f;

	float red_o=0.0f;

	float br=10.0f; //ball's rdius
	float max_speed=300.f;
	float accel=1200.0f;
	//float friction=0.85f; why i did not use that?

	float dash_speed=1500.f;
	float dash_time=0.1f;
	float dash_timer=0.0f;
	float cold_down=0.5f;
	float cold_down_timer=0.0f;
	bool is_dash=false;
	float shake_timer=0.0f;
	float shake_power=7.0f;

	float flash_timer=0.0f;

	particle trail[MAX_AFTERIMAGE];
	int trail_count=0;
	float trail_timer=0.0f;

	particle fires[MAX_FIRE];
	for(int i=0;i<MAX_FIRE;i++) {
		fires[i].color=WHITE;
	}
	int fire_count=0;

	float slash_timer=0.0f;
	float slash_duration=0.15f;
	float slash_angle=0.0f;
	float slash_range=80.0f;
	float slash_cold_down=0.3f;
	float slash_cd_timer=0.0f;

	enemy enemy;
	enemy.pos=(Vector2){500.0f,300.0f};
	enemy.radius=10.0f;
	enemy.flash_timer=0.0f;
	enemy.vel=(Vector2){0,0};
	enemy.hp=100;
	enemy.max_hp=100;
	enemy.display_hp=100.0f;
	enemy.hp_show_timer=0.0f;
	enemy.active=true;

	particle blood[MAX_BLOOD];
	int blood_count=0;

	Music bgm=LoadMusicStream("assets/traveler.ogg");
	PlayMusicStream(bgm);

	while(!WindowShouldClose()) {
		float dt=GetFrameTime();
		UpdateMusicStream(bgm);

		Vector2 ipd={0,0};	//input dir
		if(IsKeyDown(KEY_W)) ipd.y-=1;
		if(IsKeyDown(KEY_S)) ipd.y+=1;
		if(IsKeyDown(KEY_A)) ipd.x-=1;
		if(IsKeyDown(KEY_D)) ipd.x+=1;

		if(IsKeyPressed(KEY_SPACE)&&!is_dash&&cold_down_timer<=0&&!player_is_dead) {
			shake_timer=0.3f;
			shake_power=7.0f;
			is_dash=true;
			dash_timer=dash_time;
			cold_down_timer=cold_down;

			if(Vector2Length(player_vel)>0) {
				player_vel=Vector2Scale(Vector2Normalize(player_vel),dash_speed);
			} else {
				player_vel=(Vector2){dash_speed,0};
			}
			for(int i=0;i<15;i++) {
				if(fire_count<MAX_FIRE) {
					Vector2 push_dir=Vector2Normalize(player_vel);
					push_dir=Vector2Scale(push_dir,-1.0f);
	
					float spread=(float)GetRandomValue(-150,150);
					float speed=(float)GetRandomValue(-150,150);
	
					fires[fire_count].pos=player_p;
					fires[fire_count].vel.x=push_dir.x*speed+spread;
					fires[fire_count].vel.y=push_dir.y*speed+spread;
					fires[fire_count].life=0.25f;
					fires[fire_count].maxlife=0.25f;
					fire_count++;
				}
			}
		}

		if(player_is_dead&&IsKeyPressed(KEY_T)) {
			player_hp=player_max_hp;
			player_display_hp=player_max_hp;
			player_is_dead=false;
			player_invuln_timer=1.5f;
			player_p=(Vector2){sw/2,sh/2};
			red_o=0.0f;
			shake_timer=0.2f;
			shake_power=6.0f;
		}


		if(slash_cd_timer>0) slash_cd_timer-=dt;
		if(slash_timer>0) slash_timer-=dt;

		if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&slash_cd_timer<=0&&!player_is_dead) {
			slash_cd_timer=slash_cold_down;
			slash_timer=slash_duration;

			Vector2 mouse=GetMousePosition();
			Vector2 slash_dir=Vector2Subtract(mouse,player_p);
			slash_angle=atan2f(slash_dir.y,slash_dir.x)*RAD2DEG;

			shake_timer=0.08f;
			shake_power=4.0f;
		}

		if(is_dash) {
			dash_timer-=dt;
			if(dash_timer<=0) {
				is_dash=false;
				player_vel=Vector2Scale(player_vel,0.2f);
			}
		}
		if(cold_down_timer>0) {
			cold_down_timer-=dt;

			if(cold_down_timer<=0) {
				cold_down_timer=0.0f;
				flash_timer=0.1f;

				for(int i=0;i<20;i++) {
					if(fire_count<MAX_FIRE) {
						float angle=GetRandomValue(0,360)*DEG2RAD;
						float speed=(float)GetRandomValue(200,245);

						fires[fire_count].pos=player_p;
						fires[fire_count].vel.x=cosf(angle)*speed;
						fires[fire_count].vel.y=sinf(angle)*speed;
						fires[fire_count].life=0.4f;
						fires[fire_count].maxlife=0.4f;
						fire_count++;
					}
				}
			}
		}

		if(flash_timer>0) flash_timer-=dt;
		
		if(!is_dash) {
			if(Vector2Length(ipd)>0) {
				ipd=Vector2Normalize(ipd);
	
				player_vel.x+=ipd.x*accel*dt;
				player_vel.y+=ipd.y*accel*dt;

				if(Vector2Length(player_vel)>max_speed) {
					player_vel=Vector2Normalize(player_vel);
					player_vel.x*=max_speed;
					player_vel.y*=max_speed;
				}
			} else if(Vector2Length(player_vel)>max_speed) {
				player_vel.x*=powf(0.85f,dt*60.0f);
				player_vel.y*=powf(0.85f,dt*60.0f);
			} else {
				player_vel.x=0.0f;
				player_vel.y=0.0f;
			}
		}

		//if(Vector2Length(ipd)==0) {
			//player_vel.x*=powf(friction,dt*60.0f);
			//player_vel.y*=powf(friction,dt*60.0f);

			//if(Vector2Length(player_vel)<5.0f) {
				//player_vel.x=0;
				//player_vel.y=0;
			//}
		//}

		if(!player_is_dead&&player_invuln_timer<=0&&enemy.active) {
			float dist=Vector2Distance(player_p,enemy.pos);
			if(dist<br+enemy.radius) {
				player_hp-=10;
				player_invuln_timer=1.0f;
				shake_timer=0.15f;
				shake_power=5.0f;
				if(player_hp<=0) {
					player_hp=0;
					player_is_dead=true;
					red_o=0.6f;
					shake_timer=0.3f;
					shake_power=10.0f;
					for(int i=0;i<30;i++) {
						if(blood_count<MAX_BLOOD) {
							blood[blood_count].pos=player_p;
							blood[blood_count].vel.x=GetRandomValue(-500,500);
							blood[blood_count].vel.y=GetRandomValue(-500,500);
							blood[blood_count].life=0.8f;
							blood[blood_count].maxlife=0.8f;
							blood[blood_count].color=RED;
							blood_count++;
						}
					}
				}
			}
		}

		if(player_invuln_timer>0) player_invuln_timer-=dt;

		if(player_display_hp>player_hp) {
			player_display_hp-=30.0f*dt;
			if(player_display_hp<player_hp) player_display_hp=player_hp;
		}

		if(!player_is_dead) {
			player_p.x+=player_vel.x*dt;
			player_p.y+=player_vel.y*dt;
		}

		enemy.pos.x+=enemy.vel.x*dt;
		enemy.pos.y+=enemy.vel.y*dt;

		enemy.vel.x*=powf(0.85f,dt*80.0f);
		enemy.vel.y*=powf(0.85f,dt*80.0f);

		if(enemy.flash_timer>0) {
			enemy.flash_timer-=dt;
		}
		if(enemy.hp_show_timer>0) {
			enemy.hp_show_timer-=dt;
		}
		if(enemy.display_hp>enemy.hp) {
			enemy.display_hp-=100.0f*dt;
		}

		float dist=Vector2Distance(player_p,enemy.pos);

		if(is_dash&&dist<br+enemy.radius) {
			Vector2 knock_dir=Vector2Normalize(player_vel);

			enemy.vel=Vector2Scale(knock_dir,1500.0f);
			enemy.flash_timer=0.1f;
			shake_timer=0.2f;
			shake_power=2.0f;
			for(int i=0;i<15;i++) {
				if(fire_count<MAX_FIRE) {
					fires[fire_count].pos=enemy.pos;
					fires[fire_count].vel.x=GetRandomValue(-300,300);
					fires[fire_count].vel.y=GetRandomValue(-300,300);
					fires[fire_count].life=0.3f;
					fires[fire_count].maxlife=0.3f;
					fire_count++;
				}
			}
		}

		if(slash_timer>0&&dist<slash_range+enemy.radius) {
			Vector2 to_enemy=Vector2Subtract(enemy.pos,player_p);
			float enemy_angle=atan2f(to_enemy.y,to_enemy.x)*RAD2DEG;

			float angle_diff=enemy_angle-slash_angle;
			while(angle_diff>180.0f) angle_diff-=360.0f;
			while(angle_diff<-180.0f) angle_diff+=360.0f;

			if(fabsf(angle_diff)<=30.0f) {
				if(enemy.flash_timer<=0) {
					Vector2 knock_dir=Vector2Normalize(to_enemy);
					enemy.vel=Vector2Scale(knock_dir,1000.0f);
					enemy.flash_timer=0.15f;
					
					enemy.hp_show_timer=3.0f;
					enemy.hp-=20;

					shake_timer=0.1f;
					shake_power=8.0f;

					for(int i=0;i<10;i++) {
						if(fire_count<MAX_FIRE) {
							fires[fire_count].pos=enemy.pos;
							fires[fire_count].vel.x=GetRandomValue(-200,200);
							fires[fire_count].vel.y=GetRandomValue(-200,200);
							fires[fire_count].life=0.2f;
							fires[fire_count].maxlife=0.2f;
							fire_count++;
						}
					}
				}
			}
		}
		if(!enemy.active) {
			enemy.hp_show_timer-=dt;
			if(enemy.hp_show_timer<=0.0f) {
				enemy.hp_show_timer=0.0f;
				enemy.hp=enemy.max_hp;
				enemy.display_hp=(float)enemy.max_hp;
				enemy.vel=(Vector2){0,0};
				enemy.active=true;
				enemy.pos=(Vector2){sw/2,sh/2};
			}
		}

		if(enemy.hp<=0&&enemy.active) {
			enemy.hp=0;
			enemy.active=false;
			enemy.hp_show_timer=2.0f;

			for(int i=0;i<30;i++) {
				if(blood_count<MAX_BLOOD) {
					blood[blood_count].pos=enemy.pos;
					blood[blood_count].vel.x=GetRandomValue(-500,500);
					blood[blood_count].vel.y=GetRandomValue(-500,500);
					blood[blood_count].life=0.8f;
					blood[blood_count].maxlife=0.8f;
					blood[blood_count].color=RED;
					blood_count++;
				}
			}
		}
		if(is_dash) {
			trail_timer+=dt;
			if(trail_timer>=0.02f&&trail_count<MAX_AFTERIMAGE) {
				trail[trail_count].pos=player_p;
				trail[trail_count].life=0.3f;
				trail[trail_count].maxlife=0.3f;
				trail_count++;
				trail_timer=0.0f;
			}

		}

		for(int i=0;i<trail_count;i++) {
			trail[i].life-=dt;
			if(trail[i].life<=0) {
				trail[i]=trail[trail_count-1];
				trail_count--;
				i--;
			}
		}

		for(int i=0;i<fire_count;i++) {
			fires[i].pos.x+=fires[i].vel.x*dt;
			fires[i].pos.y+=fires[i].vel.y*dt;
			fires[i].life-=dt;
		}

		for(int i=0;i<fire_count;i++) {
			if(fires[i].life<=0) {
				fires[i]=fires[fire_count-1];
				fire_count--;
				i--;
			}
		}

		for(int i=0;i<blood_count;i++) {
			blood[i].pos.x+=blood[i].vel.x*dt;
			blood[i].pos.y+=blood[i].vel.y*dt;
			blood[i].vel.x*=powf(0.85f,dt*60.0f);
			blood[i].vel.y*=powf(0.85f,dt*60.0f);
			blood[i].life-=dt;
		}

		for(int i=0;i<blood_count;i++) {
			if(blood[i].life<=0) {
				blood[i]=blood[blood_count-1];
				blood_count--;
				i--;
			}
		}

		float offset_x=0.0f;
		float offset_y=0.0f;
		if(shake_timer>0) {
			shake_timer-=dt;
			float current_power=shake_power*(shake_timer/0.15f);
			offset_x=(float)GetRandomValue(-100,100)/100.0f*current_power;
			offset_y=(float)GetRandomValue(-100,100)/100.0f*current_power;
		}

		float p_bar_w=300.0f*(player_display_hp/player_max_hp);
		if(p_bar_w<0) p_bar_w=0;
		DrawRectangle(20,20,300,20,WHITE);
		DrawRectangle(20,20,p_bar_w,20,RED);
		DrawText(TextFormat("HP:%d/%d",player_hp,player_max_hp),24,44,16,WHITE);
		

		BeginDrawing();
			ClearBackground(BLACK);
			float grid_size=40;
			for(int gx=0;gx<=sw;gx+=grid_size) {
				DrawLine(gx,0,gx,sh,Fade(WHITE,0.15f));
			}
			for(int gy=0;gy<=sh;gy+=grid_size) {
				DrawLine(0,gy,sw,gy,Fade(WHITE,0.15f));
			}
			
			rlPushMatrix();
			rlTranslatef(offset_x,offset_y,0.0f);
			
			Color enemy_color=RED;
			if(enemy.flash_timer>0) {
				enemy_color=WHITE;
			}
			if(enemy.active) {
				DrawCircleV(enemy.pos,enemy.radius,enemy_color);
			}
			if(enemy.hp_show_timer>0&&enemy.hp>0) {
				float bar_width=enemy.radius*2.0f;
				float bar_height=6.0f;
	
				float bar_x=enemy.pos.x-bar_width/2.0f;
				float bar_y=enemy.pos.y-enemy.radius-15.0f;

				DrawRectangle(bar_x,bar_y,bar_width,bar_height,WHITE);

				float display_ratio=enemy.display_hp/enemy.max_hp;
				DrawRectangle(bar_x,bar_y,bar_width*display_ratio,bar_height,Fade(YELLOW,10.0f));
	
				float hp_ratio=(float)enemy.hp/(float)enemy.max_hp;
				if(hp_ratio<0) hp_ratio=0;

				DrawRectangle(bar_x,bar_y,bar_width*hp_ratio,bar_height,RED);
			}
			for(int i=0;i<trail_count;i++) {
				float alpha=trail[i].life/trail[i].maxlife;
				Color shadow_color=Fade(BLUE,alpha);
				DrawCircleV(trail[i].pos,br,shadow_color);
			}
			
			float t=1.0f-(cold_down_timer/cold_down);
			if(t<0.0f) t=0.0f;
			if(t>1.0f) t=1.0f;
			Color player_color;
			player_color=ColorLerp(RED,BLUE,t);

			float current_radius=br;

			if(flash_timer>0) {
				player_color=WHITE;
				current_radius=br*1.3f;
			}

			for(int i=0;i<fire_count;i++) {
				float alpha=fires[i].life/fires[i].maxlife;
				Color c=Fade(WHITE,alpha);
				float size=6.0f*alpha;

				Vector2 block_pos={
					fires[i].pos.x-size/2.0f,
					fires[i].pos.y-size/2.0f
				};
				Vector2 block_size={size,size};
				DrawRectangleV(block_pos,block_size,c);
			}

			for(int i=0;i<blood_count;i++) {
				float var=blood[i].life/blood[i].maxlife;
				DrawCircleV(blood[i].pos,3.0f*var+1.0f,Fade(RED,var));
			}

			if(slash_timer>0) {
				float progress=slash_timer/slash_duration;
				float current_sweep=(1.0f-progress)*120.0f;
				float start_angle=slash_angle-60.0f+current_sweep;

				for(int i=0;i<3;i++) {
					Color c=Fade(WHITE,progress*(1.0f-i*0.3f));

					float outer_r=slash_range-(i*4.0f);
					float inner_r=outer_r-5.0f;

					DrawRing(player_p,inner_r,outer_r,start_angle-15.0f,start_angle+15.0f,16,c);
				}
			}


			if(!player_is_dead) {
				DrawCircleV(player_p,br,player_color);
			}
			rlPopMatrix();

			if(red_o>0.0f) {
				DrawRectangle(0,0,sw,sh,Fade(RED,red_o));
				if(player_is_dead) {
					DrawText("PRESS T TO RESPAWN",sw/2-110,sh/2-12,24,WHITE);
				}
			}

		EndDrawing();
	}
	CloseWindow();
	UnloadMusicStream(bgm);
	CloseAudioDevice();
	return 0;
}
