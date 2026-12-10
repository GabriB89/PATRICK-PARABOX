// DEFINIZIONI //

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1

#include "immediate2d.h"
#include <iostream>

using namespace std;

// PROTOTIPI DI FUNZIONI //

void intro();
void introPlus(short offset);

// VARIABILI GLOBALI //

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;

Color

c1 = MakeColor(223, 248, 206),
c2 = MakeColor(134, 192, 108),
c3 = MakeColor(49, 105, 80),
c4 = MakeColor(7, 24, 34);

void run()
{
	intro();
}

void intro()
{
	float x, y, dist = 50, rot = 315;

	DrawString(ScrCenterX, 40, "Made with Immediate2D on", "Courier New", 50, c1, true);

	while (rot >= 45)
	{
		x = dist * cos(Radians(rot));
		y = dist * sin(Radians(rot));

		x += ScrCenterX;
		y += ScrCenterY;

		DrawCircle(x - 110, y, 5, c1);
		rot -= 5;

		Wait(33);
	}

	introPlus(0);
	introPlus(110);
}

void introPlus(short offX)
{
	int x = 0, y = 40;

	while (y >= -40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, c1);
		y -= 5;
		Wait(33);
	}

	x = -40;
	y = 0;

	while (x <= 40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, c1);
		x += 5;
		Wait(33);
	}
}