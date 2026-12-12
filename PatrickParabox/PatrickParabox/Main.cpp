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

void transition(short i);
void fullTransition();

void mainMenu();
void pAction();
short openMenu(short menu);
void drawButton(short x, short y, string button);
short checkInputButton();
void globalBSize(Image b);

void gameLobby();
void startGame();

void drawPerimeterMap(bool lobby);
void drawMapObj(short map);

void gameLoop();

void playerActions(bool control, bool lobby, char input);
void pMovement(char movement);
void checkTile();
bool checkColl();

void playerEyes(char in);

void UIinputReq(string button, string txt, short border);

// VARIABILI GLOBALI //

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;

const short lobbyX = 13, lobbyY = 11;

short colFade = 255;
short frameRate = 30;
short frameTime = floor(1000 / frameRate);

short bW, bH;

short pLx = floor(lobbyX / 2), pLy = floor(lobbyY / 2), tileSz = 80, pFrame = 0;
short movX = 0, movY = 0;
short pMapX = pLx, pMapY = pLy;
short pSpeed = 8;
short dir = -1;

bool buffer = false, moving = false, control = false, gameStart = false;

short menu = 0;
short records[10] = { 0 };
short border = IMM2D_HEIGHT;
short trSize = IMM2D_HEIGHT;

Color

c1 = MakeColor(223, 248, 206),
c2 = MakeColor(134, 192, 108),
c3 = MakeColor(49, 105, 80),
c4 = MakeColor(7, 24, 34),
cAnim = MakeColor(colFade, colFade, colFade),
pColor = MakeColorHSB(324, 100, 75),
pColor2 = MakeColorHSB(324, 100, 27);


// MAPPE (MATRICI) //

char lobbyMap[lobbyX][lobbyY];
short objPos[2][4] = { 0 };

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

			control = true;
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

			lobbyMap[(lobbyX / 2)][(lobbyY / 2)] = '0';
			lobbyMap[2][1] = 'L';
			lobbyMap[lobbyX - 3][1] = 'C';
			lobbyMap[lobbyX / 2][1] = 'S';

			break;
	}
}

void gameLoop()
{
	while (true)
	{
		if (gameStart)
			break;

		char Input = LastKey();
		pFrame += moving;
		playerActions(control, true, Input);

		Wait(frameTime);
		Clear(c4);
	}	

	startGame();
}

void playerActions(bool c, bool lobby, char in)
{
	if (control)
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

		case 'E':
		case 'e':

			pAction();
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

		if (in == Esc)
		{
			menu = 0;
			control = true;
		}

		switch (menu)
		{
		case 1:

			DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, c1);
			break;

		case 2:

			DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, c1);
			break;

		default:

			break;
		}
	}

	DrawRectangle(ScrCenterX + pLx - (tileSz / 2), ScrCenterY + pLy - (tileSz / 2), tileSz, tileSz, pColor);
	playerEyes(in);

	int temp1 = (pMapX * 10) + pMapY;
	string temp2 = to_string(temp1);
	DrawString(0, 0, temp2.c_str(), "Arial", 100, c1);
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

		if (!checkColl())
		{
			moving = true;

			pMapX += movX;
			pMapY += movY;
		}
	}

	checkTile();
}

bool checkColl()
{
	bool wall = (lobbyMap[pMapX + movX][pMapY + movY] == '1') ? true : false;
	return wall;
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

	DrawRectangle(ScrCenterX + pLx - (tileSz / 2.5) + (5 * offx), ScrCenterY + pLy - (tileSz * 0.1) + (5 * offy), (tileSz * 0.8), (tileSz * 0.2), pColor2);
	DrawRectangle(ScrCenterX + pLx - (tileSz * 0.2) + (5 * offx), ScrCenterY + pLy - (tileSz / 4) + (5 * offy), (tileSz * 0.4), (tileSz * 0.4), pColor);
}

void checkTile()
{
	if (lobbyMap[pMapX][pMapY] == 'L')
	{
		UIinputReq("E", "Open Leaderboards", 200);
	}

	else if (lobbyMap[pMapX][pMapY] == 'C')
	{
		UIinputReq("E", "Open Credits", 200);
	}

	else if (lobbyMap[pMapX][pMapY] == 'S')
	{
		UIinputReq("E", "Start Game", 200);
	}
}

void UIinputReq(string button, string txt, short b)
{
	DrawRectangle(b, IMM2D_HEIGHT - b, IMM2D_WIDTH - (2 * b), (0.75 * b), c3);
	DrawRectangle(b + (0.1 * b), IMM2D_HEIGHT - b + (0.1 * b), (0.55 * b), (0.55 * b), 0U, c1);

	DrawString(b + (0.025 * b), IMM2D_HEIGHT - b, button.c_str(), "Courier", (b / 2), c1);
	DrawString((1.7 * b), IMM2D_HEIGHT - (0.8 * b), txt.c_str(), "Courier", (b / 6), c1);
}

void pAction()
{
	if (lobbyMap[pMapX][pMapY] == 'L')
	{
		menu = openMenu(1);
	}

	else if (lobbyMap[pMapX][pMapY] == 'C')
	{
		menu = openMenu(2);
	}

	else if (lobbyMap[pMapX][pMapY] == 'S')
	{
		gameStart = true;
	}
}

short openMenu(short m)
{
	control = false;
	return m;
}

void startGame()
{
	fullTransition();
}

void transition(short i)
{
	DrawLine(0, 0, IMM2D_WIDTH, 0, abs(trSize - i), c3);
	DrawLine(0, IMM2D_HEIGHT, IMM2D_WIDTH, IMM2D_HEIGHT, abs(trSize - i), c3);
	DrawLine(0, 0, 0, IMM2D_HEIGHT, abs(trSize - i), c3);
	DrawLine(IMM2D_WIDTH, 0, IMM2D_WIDTH, IMM2D_HEIGHT, abs(trSize - i), c3);

	Wait(frameTime);
}

void fullTransition()
{
	control = false;

	while (border > 0)
	{
		border -= 50;
		transition(border);
	}

	Clear(c3);
	Wait(500);
	
	while (border < IMM2D_HEIGHT)
	{
		border += 50;
		transition(border);
		Clear(c4);
	}

	border = IMM2D_HEIGHT;
	trSize = IMM2D_HEIGHT;
	control = true;
}