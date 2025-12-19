#include <stdio.h>
#include <gint/display.h>
#include <gint/keyboard.h>
#include <stdlib.h>
#include <time.h>
#include <gint/timer.h>
#include <gint/clock.h>
#include "keycodes.h"

#define ENGINE_TICK 300
#define TILES_TOTAL 500

static volatile int tick = 1;
volatile int timeout = 5;
static int callback_tick(volatile int *tick)
{
	*tick = 1;
	return TIMER_CONTINUE;
}

struct Player
{
	char face;
	volatile int x;
	volatile int y;
};
struct Player player1 = {'.', 1, 10};


struct Obstacle
{
	int y;
	int x;
};


int get_key_presses()
{
int key = getkey().key; //getkey_opt(GETKEY_NONE, &timeout)
if (key == KEY_EXE_CODE) return -1;
if (key == KEY_RIGHT_CODE) player1.x ++;
if (key == KEY_TOP_CODE) player1.y --;
return key;
}

int main(void)
{

int t = timer_configure(TIMER_ANY, ENGINE_TICK*1000, GINT_CALL(callback_tick, &tick));
if(t >= 0) timer_start(t);


srand(time(0));
//images
extern bopti_image_t flappy;
extern bopti_image_t pipe_up;
extern bopti_image_t pipe_down;

// structs

struct Obstacle block;
block.y = 50; //potentially change later
block.x = 1;

while (1)
{
dclear(C_WHITE);
//changing the datatype of player's face
char buf[2];
buf[0] = '.';
buf[1] = '\0';
//
if(tick)
{
	player1.y ++;
	tick = 0;
}
//drawing random stuff to screen

dimage(50,0,&pipe_down);
dimage(50, 200, &pipe_up);
dimage(player1.x,player1.y,&flappy);

//working with keys
get_key_presses();

dupdate();
}
return 1;
}
