#include "game.h"

void init_room(room_state* room) {
	room->current_floor=1;
	room->is_cleared=false;
	generate_room_floor(room);
}

void generate_room_floor(room_state* room) {
	if(room->current_floor%SUPPLY_FLOOR_INTERVAL==0) {
		room->is_supply_room=true;
		room->grid_x=2;
		room->grid_y=2;
		room->is_cleared=true;
		return;
	}

	room->is_supply_room=false;
	room->grid_x=2;
	room->grid_y=2;

	for(int i=0;i<MAP_SIZE;i++) {
		for(int j=0;j<MAP_SIZE;j++) {
			room->spawned[i][j]=false;
			room->map[i][j]=1;
		}
	}

	room->is_cleared=false;

	room->exit_x=GetRandomValue(0,4);
	room->exit_y=GetRandomValue(0,4);
	while(room->exit_x==2&&room->exit_y==2) {
		room->exit_x=GetRandomValue(0,4);
		room->exit_y=GetRandomValue(0,4);
	}
}

void update_room(game_context* ctx,float wall_size) {
		if(ctx->p.pos.y<wall_size+ctx->p.radius) {
			ctx->room.grid_y--;
			if(ctx->room.grid_y<0) ctx->room.grid_y=MAP_SIZE-1;
			ctx->p.pos.y=GH-wall_size-ctx->p.radius-20;
			//ctx->p.vel.y*=-0.5f;
		} else if(ctx->p.pos.y>GH-wall_size-ctx->p.radius) {
			ctx->room.grid_y++;
			if(ctx->room.grid_y>=MAP_SIZE) ctx->room.grid_y=0;
			ctx->p.pos.y=wall_size+ctx->p.radius+20;
			//ctx->p.vel.y*=-0.5f;
		} else if(ctx->p.pos.x<wall_size+ctx->p.radius) {
			ctx->room.grid_x--;
			if(ctx->room.grid_x<0) ctx->room.grid_x=MAP_SIZE-1;
			ctx->p.pos.x=GW-wall_size-ctx->p.radius-20;
			//ctx->p.vel.x*=-0.5f;
		} else if(ctx->p.pos.x>GW-wall_size-ctx->p.radius) {
			ctx->room.grid_x++;
			if(ctx->room.grid_x>=MAP_SIZE) ctx->room.grid_x=0;
			ctx->p.pos.x=wall_size+ctx->p.radius+20;
			//ctx->p.vel.x*=-0.5f;
		}
	
		if(!ctx->room.is_supply_room) {
			int cx=ctx->room.grid_x;
			int cy=ctx->room.grid_y;
	
			if(ctx->room.map[cx][cy]==1) {
				if(!ctx->room.spawned[cx][cy]){
					spawn_wave(ctx);
				}
				ctx->room.spawned[cx][cy]=true;
				ctx->room.is_cleared=true;
	
				bool all_dead=true;
				for(int i=0;i<ctx->enemy_count;i++) {
					if(ctx->enemies[i].active) {
						all_dead=false;
						break;
					}
				}
				if(all_dead) {
					ctx->room.map[cx][cy]=0;
					ctx->room.is_cleared=true;
				}
			} else {
				for(int i=0;i<ctx->enemy_count;i++) {
					ctx->enemies[i].active=false;
				}
				ctx->room.is_cleared=true;
			}
		}
		
	
		if(ctx->room.is_cleared||ctx->room.is_supply_room) {
			bool is_on_exit_room=(ctx->room.grid_x==ctx->room.exit_x&&ctx->room.grid_y==ctx->room.exit_y);
			
			if(is_on_exit_room||ctx->room.is_supply_room) {
				float dist=Vector2Distance(ctx->p.pos,(Vector2){400,300});
				if((is_on_exit_room||ctx->room.is_supply_room)&&dist<30.0f) {
					ctx->room.current_floor++;
					generate_room_floor(&ctx->room);
					ctx->p.pos=(Vector2){400,450};
	
					ctx->room.is_cleared=false;
					for(int i=0;i<ctx->enemy_count;i++) {
						ctx->enemies[i].active=false;
						ctx->enemies[i].hp=0;
					}
					if(ctx->room.is_supply_room) {
						ctx->p.max_hp+=10;
						ctx->p.hp=ctx->p.max_hp;
						ctx->p.display_hp=ctx->p.max_hp;
						ctx->s.range+=10.0f;
					spawn_fire_particles(ctx,40,ctx->p.pos,100,300,GREEN,0.8f);
					}
				}
			}
		}
	}


void draw_room(game_context* ctx,float wall_size) {
	if(ctx->room.is_supply_room) {
	//	DrawRectangleLinesEx((Rectangle){0,0,GW,GH},wall_size,WHITE);
	//} else {
		DrawRectangleLinesEx((Rectangle){0,0,GW,GH},wall_size,GREEN);
	}
	
	bool can_exit=false;

	if(ctx->room.is_supply_room) {
		can_exit=true;
	} else if(ctx->room.is_cleared&&ctx->room.grid_x==ctx->room.exit_x&&ctx->room.grid_y==ctx->room.exit_y) {
		can_exit=true;
	}

	if(can_exit) {
		DrawCircleV((Vector2){400,300},20,Fade(BLUE,0.5f));
		DrawCircleLines(400,300,30,BLUE);
		DrawText("ENTER",375,310,10,WHITE);
	}

	if(!ctx->room.is_supply_room) {
		int mx=650,my=50,size=15;
		for(int i=0;i<MAP_SIZE;i++) {
			for(int j=0;j<MAP_SIZE;j++) {
				Color c=(ctx->room.map[i][j]==1)?GRAY:BLANK;
				DrawRectangle(mx+i*size,my+j*size,size-2,size-2,c);

				if(i==ctx->room.grid_x&&j==ctx->room.grid_y) {
					DrawRectangleLines(mx+i*size,my+j*size,size-2,size-2,WHITE);
				}
			}
		}
	}

	DrawText(TextFormat("Floor:%d",ctx->room.current_floor),20,80,20,WHITE);
	if(ctx->room.is_supply_room) {
		DrawText("SUPPLY ROOM",300,200,30,GREEN);
	}
}
