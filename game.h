#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_AFTERIMAGE 10
#define MAX_FIRE 1024
#define MAX_ENEMIES 5
#define MAX_BLOOD 1024
#define MAX_GRID 300
#define GW 800
#define GH 600
#define MAP_SIZE 5
#define SUPPLY_FLOOR_INTERVAL 5

typedef struct {
    Vector2 pos;
    Vector2 vel;
    float life;
    float max_life;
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

    int type;
    float dash_timer;
    bool is_dashing;
} enemy;

typedef struct {
    Vector2 pos,vel;
    float radius,speed,accel;
    int hp,max_hp,attact;
    float display_hp,invuln_timer;
    bool is_dead,is_dash;
    float dash_speed,dash_time,dash_timer,cold_down,cold_down_timer;
} player;

typedef struct {
    float timer,duration,angle,range,cold_down,cold_down_timer;
} slash;

typedef struct {
    Vector2 pos;
    float radius;
    bool active;
    float bob_timer;
} drop_item;

typedef struct {
    int current_floor;
    int grid_x,grid_y;
    bool is_cleared;
    bool is_supply_room;
    int map[MAP_SIZE][MAP_SIZE];
    bool spawned[MAP_SIZE][MAP_SIZE];

    int exit_x;
    int exit_y;
} room_state;

typedef struct {
    player p;
    slash s;
    enemy enemies[MAX_ENEMIES];
    int enemy_count;

    particle trail[MAX_AFTERIMAGE];
    int trail_count;
    float trail_timer;

    particle fires[MAX_FIRE];
    int fire_count;

    particle blood[MAX_BLOOD];
    int blood_count;
    
    float shake_timer;
    float shake_power;
    float flash_timer;
    float red_o;

    Music bgm;

    drop_item skill_drop;
    room_state room;

    Vector2 mouse_pos;
} game_context;

void init_game(game_context* ctx);
void update_game(game_context* ctx,float dt);
void draw_game(game_context* ctx);
void reset_player(game_context* ctx);
void spawn_fire_particles(game_context* ctx,int count,Vector2 pos,float s_min,float s_max,Color color,float life);
void spawn_blood_particles(game_context* ctx,int count,Vector2 pos,float s_min,float s_max,float life);
void spawn_wave(game_context* ctx);
void trigger_shake(game_context* ctx,float timer,float power);
void update_trails(game_context* ctx,float dt);
void update_player_ui(game_context* ctx,float dt);
void handle_enemy_death(game_context* ctx);
void handle_collisions(game_context* ctx);

void update_particles(particle* arr,int* count,float dt);
void draw_particles(particle* arr,int count);

void update_slash(slash* s,float dt);
void draw_slash(slash* s,player* p);

void update_player(player* p,Vector2 ipd,float dt);
void draw_player(player* p,float flash_timer);

void update_enemies(enemy* enemies,int count,float dt,Vector2 player_pos);
void draw_enemies(enemy* enemies,int count);

bool check_slash_hit(player* p,slash* s,enemy* enemies,int count,int* hit_index);
bool check_dash_hit(player* p,enemy* enemies,int count,int* hit_index);

void init_room(room_state* room);
void generate_room_floor(room_state* room);
void update_room(game_context* ctx,float wall_size);
void draw_room(game_context* ctx,float wall_size);

#endif
