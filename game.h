#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <math.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>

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

#endif
