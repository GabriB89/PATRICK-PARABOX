// DEFINIZIONI //

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1

#include "immediate2d.h"
#include <iostream>

using namespace std;
using Image = int;

// PROTOTIPI DI FUNZIONI //

void intro(bool instant);
void introPlus(short offset, bool instant);
void fadeIntro();

void mainMenu();
void drawButton(short x, short y, string button);
short checkInputButton();
void globalBSize(Image b);

void gameLobby();

void drawPerimeterMap(bool lobby);
void drawMapObj(short map);

void gameLoop();

void playerActions(bool lobby, char input);
void pMovement(char movement);

void playerEyes(char in);

// VARIABILI GLOBALI //

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;

const short lobbyX = 15, lobbyY = 11;

short colFade = 255;
short frameRate = 30;
short frameTime = floor(1000 / frameRate);

short bW, bH;

short pLx = floor(lobbyX / 2), pLy = floor(lobbyY / 2), tileSz = 80, pFrame = 0;
short movX = 0, movY = 0;
short pMapX = pLx, pMapY = pLy;
short pSpeed = 8;
short dir = -1;

bool buffer = false, moving = false;

Color

c1 = MakeColor(223, 248, 206),
c2 = MakeColor(134, 192, 108),
c3 = MakeColor(49, 105, 80),
c4 = MakeColor(7, 24, 34),
cAnim = MakeColor(colFade, colFade, colFade);

// MAPPE (MATRICI) //

char lobbyMap[lobbyX][lobbyY];

void run()
{
	//intro(false);
	//fadeIntro();
	mainMenu();
}

void intro(bool inst)
{
	float x, y, dist = 50, rot = 315;
	DrawString(ScrCenterX, 40, "Made with Immediate2D on", "Courier", 50, cAnim, true);

	if (inst)
	{
		colFade--;
		cAnim = MakeColor(colFade, colFade, colFade);
	}

	while (rot >= 45)
	{
		x = dist * cos(Radians(rot));
		y = dist * sin(Radians(rot));

		x += ScrCenterX;
		y += ScrCenterY;

		DrawCircle(x - 110, y, 5, cAnim);
		rot -= 5;

		Wait(33 * !(inst));
	}

	introPlus(0, inst);
	introPlus(110, inst);
}

void introPlus(short offX, bool inst)
{
	int x = 0, y = 40;

	while (y >= -40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, cAnim);
		y -= 5;
		Wait(33 * !(inst));
	}

	x = -40;
	y = 0;

	while (x <= 40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, cAnim);
		x += 5;
		Wait(33 * !(inst));
	}
}

void fadeIntro()
{
	while (colFade > 0)
	{
		intro(true);
	}

	Clear();
}

void mainMenu()
{
	drawButton(ScrCenterX, 250, "Play");
	drawButton(ScrCenterX, 400, "Options");
	drawButton(ScrCenterX, 550, "Quit");

	short o = checkInputButton();

	switch (o)
	{
		case 0:

			gameLobby();
			break;

		case 1:

			break;

		case 2:

			CloseWindow();
			break;

	}
}

void drawButton(short x, short y, string b)
{
	string bType = b;
	bType += "Button.png";

	Image bImg = LoadImage(bType.c_str());
	globalBSize(bImg);

	DrawImage(x - (bW / 2.0), y - (bH / 2.0), bImg);
}

void globalBSize(Image b)
{
	bW = ImageWidth(b);
	bH = ImageHeight(b);
}

short checkInputButton()
{
	short mX, mY;
	while (true)
	{
		mX = MouseX();
		mY = MouseY();

		for (int i = 0; i < 3; i++)
		{
			if (mX >= ScrCenterX - (bW / 2.0) && mX <= ScrCenterX + (bW / 2.0))
				if (mY >= 250 + (i * bH) && mY <= 250 + (i * bH) + bH)
					if (LeftMousePressed())
						return i;
		}
	}
}

void gameLobby()
{
	drawPerimeterMap(true);
	drawMapObj(0);
	gameLoop();
}

void drawPerimeterMap(bool lobby)
{
	if (lobby)
	{
		for (int i = 0; i < lobbyX; i++)
		{
			for (int j = 0; j < lobbyY; j++)
			{
				if (i == 0 || i == lobbyX - 1 || j == 0 || j == lobbyY - 1)
				{
					lobbyMap[i][j] = '1';
				}

				else
				{
					lobbyMap[i][j] = ' ';
				}
			}
		}
	}
}

void drawMapObj(short map)
{
	switch (map)
	{
		case 0:

			lobbyMap[(lobbyX / 2)][(lobbyY / 2)] = 0;
			break;
	}
}

void gameLoop()
{
	while (true)
	{
		char Input = LastKey();

		pFrame += moving;

		playerActions(true, Input);

		Wait(frameTime);
		Clear(c4);
	}
}

void playerActions(bool lobby, char in)
{
	switch (in)
	{
		case 'W':
		case 'w':

			pMovement('d');
			break;

		case 'A':
		case 'a':

			pMovement('l');
			break;

		case 'D':
		case 'd':

			pMovement('r');
			break;

		case 'S':
		case 's':

			pMovement('u');
			break;

		default:

			pMovement(' ');
			break;
	}

	if (moving && pFrame < pSpeed)
	{
		pLx += (tileSz * movX) / pSpeed;
		pLy += (tileSz * movY) / pSpeed;
	}

	else
	{
		buffer = false;
		moving = false;

		movX = 0;
		movY = 0;

		pFrame = pFrame % pSpeed;
	}

	DrawRectangle(ScrCenterX + pLx - (tileSz / 2), ScrCenterY + pLy - (tileSz / 2), tileSz, tileSz, c2);
	playerEyes(in);
}

void pMovement(char m)
{
	if (!buffer && m != ' ')
	{
		buffer = true;

		movX = 0;
		movY = 0;

		switch (m)
		{
		case 'u':

			dir = 90;
			break;

		case 'l':

			dir = 180;
			break;

		case 'd':

			dir = 270;
			break;

		case 'r':

			dir = 0;
			break;
		}
		
		movX = cos(Radians(dir));
		movY = sin(Radians(dir));
		
		if (lobbyMap[pMapX + movX][pMapY + movY] != '1')
		{
			moving = true;

			pMapX += movX;
			pMapY += movY;
		}
	}
}

void playerEyes(char in)
{
	short offx = cos(Radians(dir));
	short offy = sin(Radians(dir));

	if (dir < 0)
	{
		offx = 0;
		offy = 0;
	}

	DrawRectangle(ScrCenterX + pLx - (tileSz / 2.5) + (6 * offx), ScrCenterY + pLy - (tileSz * 0.1) + (6 * offy), (tileSz * 0.8), (tileSz * 0.2), c4);
	DrawRectangle(ScrCenterX + pLx - (tileSz * 0.2) + (6 * offx), ScrCenterY + pLy - (tileSz / 4) + (6 * offy), (tileSz * 0.4), (tileSz * 0.4), c2);
}