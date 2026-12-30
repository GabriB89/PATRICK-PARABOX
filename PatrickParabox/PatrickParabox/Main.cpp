// DEFINIZIONI//

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1

#include "immediate2d.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <chrono>

using namespace std;
using namespace std::chrono;
using Image = int;

// PROTOTIPI DI FUNZIONI //

// Startup:

void intro(bool instant);
void introPlus(short offset, bool instant, float tmp);
void fadeIntro();
void loadingBar();
void transition(short i, bool close);
void fullTransition(bool reset, short l);

// Prima del GameLoop:

void loadLevel(short level, short mW, short mH);
void mainMenu();
void globalBSize(Image b);

void drawButton(short x, short y, string button);
short checkInputButton();

// GameLoop:

void gameLoop();
void nextFrame();
bool levelProgress(short &progress);
void mapInfo(short& mW, short& mH, short l);

void clearMap(short mW, short mH);

// Azioni:

short openMenu(short menu);

void playerActions(bool control, char input);
void pMovement(char movement);

// Collisioni:

void checkTile();
bool checkColl();

// Disegno:

void drawMap(short w, short h);
void drawPerimeterMap(short x, short y);
void drawMapObj(short map, short pSpawnX, short pSpawnY);

void addTile(short x, short y, short w, short h, char tile);
void drawWall();

void drawPlayer(char in, bool moving);
void playerEyes(char in, short x, short y, bool m);

void drawDebug(bool show);

void randomColors(short l);

// Boxes:

void drawBoxes(short w, short h);
void createBox(short x, short y);
void drawTiles(short w, short h);

void drawBoxDots(short x, short y, short i);

bool checkBoxColl();
bool canBoxMove();

short checkPullBox(bool pull);

// Lobby:

void gameLobby();
void startGame();

void openOptions();

// UI:

void UIinputReq(string button, string txt, short border);
void drawUI(short progress, short tot, short level);

// Altro:

void addGallery(char in);
void startCutscene(short n);
bool eventCutscene(short time, Color& bg, short& cx, short &cy);
void updChrono();
void shakeCutscene(bool s);



// VARIABILI GLOBALI //

// Per lo schermo e costanti:

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;

const short lobbyX = 9, lobbyY = 9;
short prevMapSzX = lobbyX, prevMapSzY = lobbyY;

const short MAXEL = 8;
const short LEVELS = 20;
const short GALLERYIMG = 3;
const short GALLERYMAX = 10;

string txtFont = "Courier";

const long double R = (393.0 / 13.0);

// Intro:

short colFade = 255;
short frameRate = 30;
short frameTime = floor(1000 / frameRate);

short bW, bH;

// Movimenti Player:

short pFx = floor(lobbyX / 2), pFy = floor(lobbyY / 2), tileSz = 80, pFrame = 0;
short movX = 0, movY = 0;
short pMapX = pFx, pMapY = pFy;
short movSpeed = 8;
short dir = -1;

int eyeFrame = 0;

short pOffX = 0, pOffY = 0;
short lBoxes = 0;

bool reset = false;

bool canPull = false;
bool pulling = false;
bool hasPulled = false;

short uniqueDir = -1;
char uniqueMove = ' ';

// Boxes:

bool bMoving = false;
short box = -1;
short pulledBox = -1;

// UI:

short progress = 0;
bool buffer = false, pMoving = false, control = false, gameStart = false;

short records[2] = { 0 };

// Altro:

//string gallery[GALLERYIMG + GALLERYMAX] = { 0 };
short imgs = 0;

// Chrono:

auto tStart = steady_clock::now();
auto tNow = steady_clock::now();

float timer = 0;
long double programTimer = 0;
float startTimer = 0;
float lostTime = 0;

// Cutscene:

short shake = 0, shakeX = 0, shakeY = 0, shakeS = 0;

// Colori:

Color cObj = MakeColorHSB(180, (150 + rand() % 106), (75 + rand() % 26));
Color cBg = MakeColor(15, 15, 15);

Color cT = Black, cUI = White;
Color cAnim = MakeColor(colFade, colFade, colFade);

Color pColor = MakeColorHSB(324, 100, 75);
Color pColor2 = MakeColorHSB(324, 100, 25);
Color pColor3 = MakeColorHSB(324, 100, 175);

// MAPPE (MATRICI) //

float objPos[2][MAXEL] = { 0 };
char levelMap[20][20] = { 0 };
short tilePos[2][MAXEL] = { 0 };
short powerPos[2] = { 0 };

void run()
{
	srand(time(NULL));

	if (false)
	{
		intro(false);
		fadeIntro();
		loadingBar();
	}
	
	shake = rand() % 360;
	mainMenu();
}

void updChrono()
{
	tNow = steady_clock::now();
	auto delta = duration<double>(tNow - tStart);
	programTimer = static_cast<long double>(delta.count());
}

void intro(bool inst)
{
	float x, y, dist = 50, rot = 315;
	DrawString(ScrCenterX, 40, "Made with Immediate2D on", txtFont.c_str(), 50, cAnim, true);

	float tmp = frameTime * 0.5 * !inst;

	if (inst)
	{
		colFade -= 5;
		cAnim = MakeColor(colFade, colFade, colFade);
	}

	while (rot >= 45)
	{
		x = dist * cos(Radians(rot));
		y = dist * sin(Radians(rot));

		x += ScrCenterX;
		y += ScrCenterY;

		DrawCircle(x - 110, y, 5, cAnim);
		rot -= 4;

		Wait(tmp);
		updChrono();
	}

	introPlus(0, inst, tmp);
	introPlus(110, inst, tmp);
}

void introPlus(short offX, bool inst, float tmp)
{
	int x = 0, y = 40;

	while (y >= -40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, cAnim);
		y -= 4;
		Wait(tmp);
		updChrono();
	}

	x = -40;
	y = 0;

	while (x <= 40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, cAnim);
		x += 4;
		Wait(tmp);
		updChrono();
	}
}

void fadeIntro()
{
	while (colFade > 0)
	{
		intro(true);
		Wait(16);
		updChrono(); 16;
	}

	Clear();
}

void loadingBar()
{
	const short M = 12;
	string tips[M] =

	{
		"Also try Ceometry Dash++\nby TheHectoret",
		"This message is NOT rare",
		"Mraw :3",
		"L'esercizio genera successo",
		"We love global variables",
		"9 verra' a prenderti...",
		"true = false;",
		"Hey Alexa, divide by 0.",
		"Boolean type is the best\nvariable type, change my mind",
		"int num = num;",
		"The next message is lying",
		"This message is rare ;)"
	};

	short tmp = 1 + (rand() % 100);
	short n = (ceil(tmp / 11.0)) - 1;

	DrawString(ScrCenterX, ScrCenterY + 100, tips[n].c_str(), txtFont.c_str(), 40, White, true);
	DrawLine(100, ScrCenterY, IMM2D_WIDTH - 100, ScrCenterY, 60, White);
	DrawLine(100, ScrCenterY, IMM2D_WIDTH - 100, ScrCenterY, 50, Black);

	int x = 100;
	short rTime = 89;

	while (x < IMM2D_WIDTH - 100)
	{
		rTime = 200 + (rand() % 501);

		Wait(rTime);
		updChrono();

		x += 50 + (rand() % 141);

		if (x > IMM2D_WIDTH - 100)
			x = IMM2D_WIDTH - 100;

		DrawLine(100, ScrCenterY, x, ScrCenterY, 35, White);
	}

	Wait(910);
	updChrono();
}

void mainMenu()
{
	Clear(cBg);

	drawButton(ScrCenterX, 250, "Play");
	drawButton(ScrCenterX, 400, "Options");
	drawButton(ScrCenterX, 550, "Quit");

	short o = checkInputButton();

	switch (o)
	{
	case 0:

		startGame();
		break;

	case 1:

		openOptions();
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
		Wait(frameTime);
		updChrono();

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

void drawPerimeterMap(short x, short y)
{
	for (int i = 0; i < prevMapSzX; i++)
	{
		for (int j = 0; j < prevMapSzY; j++)
		{
			levelMap[i][j] = ' ';
		}
	}

	prevMapSzX = x;
	prevMapSzY = y;

	for (int i = 0; i < x; i++)
	{
		for (int j = 0; j < y; j++)
		{
			if (i == 0 || i == x - 1 || j == 0 || j == y - 1)
			{
				levelMap[i][j] = '1';
			}
		}
	}
}

void drawMapObj(short map, short pX, short pY)
{
	pMapX = pX;
	pMapY = pY;

	pFx = 80 * (pMapX - 1);
	pFy = 80 * (pMapY - 1);

	objPos[0][MAXEL - 1] = pFx / (10.0 * movSpeed);
	objPos[1][MAXEL - 1] = pFy / (10.0 * movSpeed);

	lBoxes = 0;

	switch (map)
	{
	case 1:
		
		addTile(5, 1, 1, 1, 'a');
		addTile(1, 1, 1, 1, 'h');

		createBox(3, 3);

		break;

	case 2:

		addTile(3, 1, 3, 1, '1');
		addTile(1, 1, 1, 1, 'a');
		addTile(7, 1, 1, 1, 'b');
		addTile(4, 2, 1, 1, 'h');

		createBox(3, 4);
		createBox(5, 4);

		break;

	case 3:

		addTile(3, 1, 3, 1, '1');
		addTile(1, 1, 1, 1, 'a');
		addTile(7, 1, 1, 1, 'b');
		addTile(4, 2, 1, 1, 'h');

		createBox(5, 4);
		createBox(3, 4);

		break;

	case 4:

		addTile(2, 1, 1, 1, 'a');
		addTile(2, 8, 1, 1, 'h');

		createBox(2, 7);

		break;

	case 5:

		addTile(2, 1, 2, 1, '1');
		addTile(5, 1, 2, 1, '1');
		addTile(2, 7, 5, 1, '1');

		addTile(1, 1, 1, 1, 'a');
		addTile(7, 1, 1, 1, 'b');
		addTile(1, 7, 1, 1, 'c');
		addTile(7, 7, 1, 1, 'd');
		addTile(4, 1, 1, 1, 'h');

		createBox(3, 3);
		createBox(5, 3);
		createBox(3, 5);
		createBox(5, 5);

		break;

	case 6:

		addTile(1, 1, 3, 3, '1');
		addTile(1, 7, 3, 3, '1');
		addTile(7, 1, 3, 3, '1');
		addTile(7, 7, 3, 3, '1');

		addTile(2, 5, 1, 1, 'a');
		addTile(5, 2, 1, 1, 'h');
		addTile(8, 5, 1, 1, 'p');

		createBox(5, 1);

		break;

	case 7:

		addTile(1, 1, 4, 2, '1');
		addTile(8, 1, 4, 2, '1');
		addTile(6, 2, 1, 1, '1');

		addTile(1, 3, 1, 1, 'a');
		addTile(6, 1, 1, 1, 'h');
		addTile(6, 3, 1, 1, 'p');
		
		createBox(11, 3);

		break;

	case 8:

		addTile(2, 4, 1, 1, '1');
		addTile(4, 4, 1, 1, '1');
		addTile(6, 4, 1, 1, '1');
		addTile(8, 4, 1, 1, '1');
		addTile(10, 4, 1, 1, '1');

		addTile(1, 4, 1, 1, 'a');
		addTile(3, 4, 1, 1, 'b');
		addTile(5, 4, 1, 1, 'c');
		addTile(7, 4, 1, 1, 'd');
		addTile(9, 4, 1, 1, 'e');
		addTile(11, 4, 1, 1, 'f');
		addTile(6, 2, 1, 1, 'h');

		createBox(1, 2);
		createBox(3, 2);
		createBox(5, 2);
		createBox(7, 2);
		createBox(9, 2);
		createBox(11, 2);

		break;

	case 9:

		addTile(4, 1, 1, 1, 'a');
		addTile(7, 4, 1, 1, 'b');
		addTile(4, 7, 1, 1, 'c');
		addTile(1, 4, 1, 1, 'd');
		addTile(4, 4, 1, 1, 'h');

		createBox(5, 4);
		createBox(4, 5);
		createBox(3, 4);
		createBox(4, 3);

		break;

	case 10:

		addTile(3, 3, 1, 1, '1');
		addTile(6, 3, 1, 1, '1');
		addTile(3, 6, 4, 1, '1');

		addTile(3, 5, 1, 1, 'a');
		addTile(6, 5, 1, 1, 'b');
		addTile(1, 1, 1, 1, 'h');

		createBox(6, 7);
		createBox(3, 7);

		break;

	case 11:

		addTile(3, 3, 2, 1, '1');
		addTile(6, 3, 2, 1, '1');
		addTile(3, 7, 2, 1, '1');
		addTile(6, 7, 2, 1, '1');
		addTile(3, 4, 1, 1, '1');
		addTile(3, 6, 1, 1, '1');
		addTile(7, 4, 1, 1, '1');
		addTile(7, 6, 1, 1, '1');

		addTile(3, 5, 1, 1, 'a');
		addTile(5, 3, 1, 1, 'b');
		addTile(7, 5, 1, 1, 'c');
		addTile(5, 7, 1, 1, 'd');
		addTile(5, 5, 1, 1, 'h');
		addTile(9, 9, 1, 1, 'p');

		createBox(2, 5);
		createBox(5, 2);
		createBox(8, 5);
		createBox(5, 8);

		break;

	case 12:

		addTile(4, 4, 5, 4, '1');

		addTile(9, 7, 1, 1, 'a');
		addTile(11, 7, 1, 1, 'b');
		addTile(1, 7, 1, 1, 'h');
		addTile(10, 7, 1, 1, 'p');

		createBox(2, 6);
		createBox(2, 5);

		break;

	case 13:

		addTile(1, 1, 1, 6, '1');
		addTile(3, 2, 3, 1, '1');
		addTile(3, 3, 1, 4, '1');
		addTile(5, 4, 1, 3, '1');
		addTile(4, 6, 1, 1, '1');

		addTile(1, 7, 1, 1, 'a');
		addTile(4, 5, 1, 1, 'h');

		createBox(5, 7);

		break;

	case 14:

		addTile(1, 6, 9, 1, '1');
		addTile(9, 3, 1, 3, '1');
		addTile(3, 3, 6, 1, '1');

		addTile(8, 5, 1, 1, 'a');
		addTile(8, 4, 1, 1, 'h');

		createBox(2, 7);

		break;

	case 15:

		addTile(2, 2, 1, 1, 'a');
		addTile(2, 4, 1, 1, 'b');
		addTile(2, 6, 1, 1, 'c');
		addTile(6, 2, 1, 1, 'd');
		addTile(6, 4, 1, 1, 'e');
		addTile(6, 6, 1, 1, 'f');
		addTile(7, 7, 1, 1, 'h');

		createBox(3, 3);
		createBox(3, 4);
		createBox(3, 5);
		createBox(5, 3);
		createBox(5, 4);
		createBox(5, 5);

		break;

	case 16:

		addTile(2, 6, 1, 1, 'a');
		addTile(6, 2, 1, 1, 'b');
		addTile(6, 6, 1, 1, 'c');
		addTile(2, 2, 1, 1, 'd');
		addTile(4, 4, 1, 1, 'e');
		addTile(7, 7, 1, 1, 'h');

		createBox(2, 2);
		createBox(2, 6);
		createBox(4, 4);
		createBox(6, 2);
		createBox(6, 6);

		break;

	case 17:

		addTile(2, 3, 3, 2, '1');
		addTile(1, 1, 4, 1, '1');
		addTile(6, 1, 1, 1, '1');
		addTile(6, 3, 1, 4, '1');

		addTile(5, 1, 1, 1, 'a');
		addTile(6, 2, 1, 1, 'h');

		createBox(5, 2);

		break;

	case 18:

		addTile(3, 3, 1, 5, '1');
		addTile(5, 3, 1, 5, '1');
		addTile(7, 3, 1, 5, '1');

		addTile(6, 3, 1, 1, 'a');
		addTile(6, 7, 1, 1, 'b');
		addTile(6, 5, 1, 1, 'h');
		addTile(9, 1, 1, 1, 'p');

		createBox(2, 5);
		createBox(6, 8);

		break;

	case 19:

		addTile(4, 2, 1, 1, 'a');
		addTile(6, 3, 1, 1, 'b');
		addTile(6, 5, 1, 1, 'c');
		addTile(4, 6, 1, 1, 'd');
		addTile(2, 5, 1, 1, 'e');
		addTile(2, 3, 1, 1, 'f');
		addTile(4, 4, 1, 1, 'h');

		createBox(2, 2);
		createBox(2, 4);
		createBox(2, 6);
		createBox(6, 2);
		createBox(6, 4);
		createBox(6, 6);

		break;
	}
}

void addTile(short x, short y, short w, short h, char tile)
{
	short tmp = tile - 96;

	for (short i = x; i < (x + w); i++)
	{
		for (short j = y; j < (y + h); j++)
		{
			levelMap[i][j] = tile;
		}
	}

	if (tile != 'p')
	{
		if (tmp > 0 && tmp < (MAXEL + 1))
		{
			tilePos[0][tmp - 1] = x;
			tilePos[1][tmp - 1] = y;
		}
	}

	else
	{
		powerPos[0] = x;
		powerPos[1] = y;
	}
}

void createBox(short x, short y)
{
	lBoxes++;

	objPos[0][lBoxes - 1] = (x + 1);
	objPos[1][lBoxes - 1] = (y + 1);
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

		if (checkColl())
		{
			pMoving = true;

			pMapX += movX;
			pMapY += movY;
		}
	}

	checkTile();
}

bool checkColl()
{
	char nextTile = levelMap[pMapX + movX][pMapY + movY];
	bool canMove = true;

	if (nextTile == '1')
	{
		canMove = false;
	}

	else
	{
		canMove = checkBoxColl();
	}

	return canMove;
}

bool checkBoxColl()
{
	short tmpX = pMapX + movX, tmpY = pMapY + movY;
	bool moving = true;

	for (int i = 0; i < 7; i++)
	{
		if (tmpX + 1 == objPos[0][i] && tmpY + 1 == objPos[1][i])
		{
			box = i;
			moving = canBoxMove();
			break;
		}
	}

	return moving;
}

bool canBoxMove()
{
	short tmpX = pMapX + (2 * movX), tmpY = pMapY + (2 * movY);
	char tmp = levelMap[tmpX][tmpY];
	
	bool move = true;

	if (pulling)
	{
		move = false;
	}

	else
	{
		for (int i = 0; i < MAXEL - 2; i++)
		{
			if (tmp == '1')
			{
				move = false;
				break;
			}

			else if (objPos[0][i] == tmpX + 1 && objPos[1][i] == tmpY + 1)
			{
				move = false;
				break;
			}

			else
			{
				move = true;
			}
		}
	}

	bMoving = move;
	return move;
}

short checkPullBox(bool pull)
{
	short pullBox = -1;
	short pullDir = 0;
	short tmpX = 0, tmpY = 0;

	if (pull)
	{
		for (short i = 0; i < 4; i++)
		{
			pullDir = 90 * i;

			tmpX = cos(Radians(pullDir));
			tmpY = sin(Radians(pullDir));

			for (short j = 0; j < MAXEL - 1; j++)
			{
				if (pMapX + tmpX + 1 == objPos[0][j] && pMapY + tmpY + 1 == objPos[1][j])
				{
					pullBox = j;
					uniqueDir = pullDir;

					break;
				}
			}
		}
	}

	else
	{
		pulling = false;
	}
	
	return pullBox;
}

void playerActions(bool c, char in)
{
	if (control)
	{
		switch (in)
		{
		case 'W':
		case 'w':

			if (uniqueMove == 'w' || uniqueMove == ' ')
			{
				pMovement('d');
			}

			break;

		case 'A':
		case 'a':

			if (uniqueMove == 'a' || uniqueMove == ' ')
			{
				pMovement('l');
			}

			break;

		case 'D':
		case 'd':

			if (uniqueMove == 'd' || uniqueMove == ' ')
			{
				pMovement('r');
			}

			break;

		case 'S':
		case 's':

			if (uniqueMove == 's' || uniqueMove == ' ')
			{
				pMovement('u');
			}

			break;

		case 'E':
		case 'e':
		
			if (!pulling && !hasPulled)
			{
				pulling = true;
				pulledBox = checkPullBox(canPull);

				if (pulledBox < 0)
				{
					pulling = false;
				}
			}

			else
			{
				uniqueDir = -1;
				dir += 180 * (!hasPulled);
				dir = dir % 360;

				pulling = false;
				hasPulled = true;
			}	

			break;

		case 'r':
		case 'R':

			reset = true;
			control = false;
			break;

		default:

			pMovement(' ');
			break;
		}

		if (pFrame < movSpeed && pMoving)
		{	
			pFx += (tileSz * movX) / movSpeed;
			pFy += (tileSz * movY) / movSpeed;

			if (!pulling)
			{
				objPos[0][box] += ((float)bMoving * movX / movSpeed);
				objPos[1][box] += ((float)bMoving * movY / movSpeed);
			}

			else
			{
				objPos[0][pulledBox] += 1.0 * movX / movSpeed;
				objPos[1][pulledBox] += 1.0 * movY / movSpeed;
			}

			objPos[0][MAXEL - 1] = pFx / (10.0 * movSpeed);
			objPos[1][MAXEL - 1] = pFy / (10.0 * movSpeed);
			
		}

		else
		{
			buffer = false;
			pMoving = false;
			bMoving = false;

			movX = 0;
			movY = 0;

			pFrame = pFrame % movSpeed;
		}
	}

	switch (uniqueDir)
	{
	case 0:

		uniqueMove = 'a';
		break;

	case 90:

		uniqueMove = 'w';
		break;

	case 180:

		uniqueMove = 'd';
		break;

	case 270:

		uniqueMove = 's';
		break;

	default:

		uniqueMove = ' ';
		break;
	}

	drawPlayer(in, pMoving);
}

void drawPlayer(char dir, bool moving)
{
	short x = ScrCenterX + pFx - (tileSz / 2) - pOffX;
	short y = ScrCenterY + pFy - (tileSz / 2) - pOffY;

	DrawRectangle(x, y, tileSz, tileSz, pColor, pColor3);
	playerEyes(dir, x, y, moving);
}

void playerEyes(char in, short x, short y, bool m)
{
	short eyeDir = (uniqueDir < 0) ? dir + (180 * pulling) : uniqueDir;

	short offx = 6 * cos(Radians(eyeDir));
	short offy = 6 * sin(Radians(eyeDir));
	
	short eyeX = x + (tileSz / 2.0), eyeY = y + (tileSz / 2.0);
	short blinkWait = 70;

	offx = (dir < 0) ? 0 : offx;
	offy = (dir < 0) ? 0 : offy;

	if (eyeFrame > blinkWait)
	{
		DrawLine(eyeX + offx - 28, eyeY + offy, eyeX + offx - 16, eyeY + offy, 7, pColor2);
		DrawLine(eyeX + offx + 28, eyeY + offy, eyeX + offx + 16, eyeY + offy, 7, pColor2);

		if (eyeFrame > blinkWait + 5)
			eyeFrame = 0;
	}

	else
	{
		DrawCircle(eyeX + offx - 22, eyeY + offy, 8, pColor2);
		DrawCircle(eyeX + offx + 22, eyeY + offy, 8, pColor2);
	}
}

void checkTile()
{
	switch (levelMap[pMapX][pMapY])
	{
	case 'p':

		canPull = true;

		short tmpX = powerPos[0], tmpY = powerPos[1];

		levelMap[tmpX][tmpY] = ' ';

		powerPos[0] = 0;
		powerPos[1] = 0;

		break;
	}
}

void UIinputReq(string button, string txt, short b)
{
	DrawRectangle(b, IMM2D_HEIGHT - b, IMM2D_WIDTH - (2 * b), (0.75 * b), cUI);
	DrawRectangle(b + (0.1 * b), IMM2D_HEIGHT - b + (0.1 * b), (0.55 * b), (0.55 * b), 0U, White);

	DrawString(b + (0.025 * b), IMM2D_HEIGHT - b, button.c_str(), txtFont.c_str(), (b / 2), White);
	DrawString((1.7 * b), IMM2D_HEIGHT - (0.8 * b), txt.c_str(), txtFont.c_str(), (b / 6), White);
}

short openMenu(short m)
{
	control = false;
	return m;
}

void startGame()
{
	short l = 1;
	short mW = 0, mH = 0;

	bool tmpR = false;
	bool nextLvl = false;

	startTimer = programTimer;

	while (true)
	{
		nextLvl = false;
		short progress = 0;

		if (l != 2)
		{
			fullTransition(tmpR, l);
		}

		else
		{
			startCutscene(1);
		}
		
		mapInfo(mW, mH, l);
		loadLevel(l, mW, mH);
		
		while (!nextLvl)
		{
			char Input = LastKey();

			pFrame += pMoving;
			eyeFrame++;

			drawMap(mW, mH);
			playerActions(control, Input);

			if (reset)
			{
				nextLvl = true;
				continue;
			}

			nextLvl = levelProgress(progress);
			drawUI(progress, lBoxes, l);

			// addGallery(Input);

			drawDebug(true);

			if (Input == 'l' || Input == 'L')
			{
				nextLvl = true;
				l = 18;
			}

			if (nextLvl)
			{
				Wait(1000);
				updChrono();
			}
				
			nextFrame();
		}

		tmpR = reset;

		l -= reset;
		reset = false;

		l++;
		clearMap(mW, mH);
	}
}

void clearMap(short mW, short mH)
{
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 7; j++)
		{
			objPos[i][j] = 0;
		}

		for (int j = 0; j < 8; j++)
		{
			tilePos[i][j] = 0;
		}
	}

	for (int i = 0; i < mW; i++)
	{
		for (int j = 0; j < mH; j++)
		{
			levelMap[i][j] = ' ';
		}
	}
}

void nextFrame()
{
	timer = 1 + programTimer - startTimer - lostTime;

	Wait(frameTime);
	updChrono();

	Clear(cBg);
}

void mapInfo(short &mW, short &mH, short l)
{
	switch (l)
	{
	case 1:

		mW = 7;
		mH = 7;
		break;

	case 2:
	case 3:

		mW = 9;
		mH = 7;
		break;

	case 4:

		mW = 5;
		mH = 10;
		break;

	case 5:
	case 9:
	case 15:
	case 16:
	case 19:

		mW = 9;
		mH = 9;
		break;

	case 6:
	case 11:
	case 18:

		mW = 11;
		mH = 11;
		break;

	case 7:

		mW = 13;
		mH = 5;
		break;

	case 8:

		mW = 13;
		mH = 6;
		break;

	case 10:

		mW = 10;
		mH = 10;
		break;

	case 12:

		mW = 13;
		mH = 9;
		break;

	case 13:

		mW = 8;
		mH = 9;
		break;

	case 14:

		mW = 13;
		mH = 10;
		break;

	case 17:

		mW = 8;
		mH = 7;
		break;
	}
}

bool levelProgress(short &progress)
{
	progress = 0;

	for (int i = 0; i < lBoxes; i++)
	{
		short rightTileX = 1 + tilePos[0][i], rightTileY = 1 + tilePos[1][i];

		if (objPos[0][i] == rightTileX && objPos[1][i] == rightTileY)
		{
			progress++;
		}
	}

	if (tilePos[0][MAXEL - 1] == pMapX && tilePos[1][MAXEL - 1] == pMapY && !buffer)
	{
		progress++;
	}

	bool end = (progress > lBoxes) ? true : false;
	return end;
}

void drawUI(short p, short tot, short lvl)
{	
	string UI1 = to_string(p) + "/" + to_string(tot + 1);
	DrawString(ScrCenterX, 50, UI1.c_str(), txtFont.c_str(), 50, White, true);

	int tmp1 = floor(timer * 10);
	int tmp2 = tmp1 - (floor(tmp1 / 10.0) * 10);
	int tmp3 = (tmp1 - tmp2) / 10;

	string UI2 = to_string(tmp3) + "." + to_string(tmp2);
	DrawString(50, 50, UI2.c_str(), txtFont.c_str(), 50, White);

	string UI3 = to_string(lvl) + "/" + to_string(LEVELS);
	DrawString(50, 120, UI3.c_str(), txtFont.c_str(), 50, White);
}

void transition(short i, bool c)
{
	//DrawLine(0, 0, IMM2D_WIDTH, 0, abs(trSize - i), cT);
	//DrawLine(0, IMM2D_HEIGHT, IMM2D_WIDTH, IMM2D_HEIGHT, abs(trSize - i), cT);
	//DrawLine(0, 0, 0, IMM2D_HEIGHT, abs(trSize - i), cT);
	//DrawLine(IMM2D_WIDTH, 0, IMM2D_WIDTH, IMM2D_HEIGHT, abs(trSize - i), cT);

	if (c)
	{
		DrawCircle(ScrCenterX, ScrCenterY, i, cT);
		DrawCircle(ScrCenterX, ScrCenterY, (i - 50), cBg);
	}

	else
	{
		DrawCircle(ScrCenterX, ScrCenterY, i, cBg);
	}

	Wait(frameTime);
	updChrono();
}

void fullTransition(bool reset, short l)
{
	auto tTstart = steady_clock::now();
	auto second = 1s;

	float n = sqrt((IMM2D_HEIGHT * IMM2D_HEIGHT) + (IMM2D_WIDTH * IMM2D_WIDTH));

	short border = floor(n);
	short trSize = floor(n);

	if (!reset)
	{
		control = false;

		while (border > 0)
		{
			border -= 50;
			transition(border, true);
		}


		Clear(cT);
		randomColors(l);

		Wait(500);

		while (border < IMM2D_HEIGHT)
		{
			border += 50;
			transition(border, false);
		}

		border = floor(n);
		trSize = floor(n);
	}

	dir = -1;
	control = true;

	canPull = false;
	pulling = false;
	hasPulled = false;

	uniqueDir = -1;
	pulledBox = -1;

	auto tTend = steady_clock::now();
	auto delta = duration<double>(tTend - tTstart + second);
	float extraTime = static_cast<float>(delta.count());

	lostTime += extraTime;
}

void openOptions()
{

}

/*void addGallery(char in)
{
	short pos = imgs + GALLERYIMG;

	if (imgs < GALLERYMAX)
	{
		SaveImage(pos);

		gallery[pos] = "image_" + to_string(pos) + ".png";
		imgs++;
	}
}*/

void randomColors(short l)
{
	short objHue = rand() % 360;

	switch (l)
	{
	case 19:

		objHue = 30;
		break;
	}

	cObj = MakeColorHSB(objHue, 255, 175);
	cBg = MakeColorHSB(objHue, 255, 50);
}

void loadLevel(short l, short mW, short mH)
{
	drawPerimeterMap(mW, mH);

	switch (l)
	{
	case 1:

		drawMapObj(l, 3, 5);
		break;

	case 2:

		drawMapObj(l, 4, 5);
		break;

	case 3:

		drawMapObj(l, 4, 5);
		break;

	case 4:

		drawMapObj(l, 2, 2);
		break;

	case 5:

		drawMapObj(l, 4, 4);
		break;

	case 6:

		drawMapObj(l, 5, 8);
		break;

	case 7:

		drawMapObj(l, 2, 3);
		break;

	case 8:

		drawMapObj(l, 1, 1);
		break;

	case 9:

		drawMapObj(l, 4, 4);
		break;

	case 10:

		drawMapObj(l, 8, 8);
		break;

	case 11:

		drawMapObj(l, 1, 1);
		break;

	case 12:

		drawMapObj(l, 2, 7);
		break;

	case 13:

		drawMapObj(l, 2, 7);
		break;

	case 14:

		drawMapObj(l, 1, 8);
		break;

	case 15:

		drawMapObj(l, 4, 4);
		break;

	case 16:

		drawMapObj(l, 1, 1);
		break;

	case 17:

		drawMapObj(l, 4, 2);
		break;

	case 18:

		drawMapObj(l, 1, 1);
		break;

	case 19:

		drawMapObj(l, 4, 4);
		break;
	}
}

void drawMap(short w, short h)
{
	pOffX = tileSz * w / 2.0;
	pOffY = tileSz * h / 2.0;

	DrawRectangle(ScrCenterX - pOffX, ScrCenterY - pOffY, tileSz * w, tileSz, cObj);
	DrawRectangle(ScrCenterX - pOffX, ScrCenterY + pOffY - tileSz, tileSz * w, tileSz, cObj);
	DrawRectangle(ScrCenterX - pOffX, ScrCenterY - pOffY, tileSz, tileSz * h, cObj);
	DrawRectangle(ScrCenterX + pOffX - tileSz, ScrCenterY - pOffY, tileSz, tileSz * h, cObj);

	drawTiles(w, h);

	pOffY -= (1.5 * tileSz);
	pOffX -= (1.5 * tileSz);

	drawBoxes(w, h);
}

void drawBoxes(short w, short h)
{
	for (int i = 0; i < lBoxes; i++)
	{
		short x = ScrCenterX - (tileSz * w / 2.0) + (tileSz * objPos[0][i]) - (tileSz);
		short y = ScrCenterY - (tileSz * h / 2.0) + (tileSz * objPos[1][i]) - (tileSz);

		Color cBox = MakeColorHSB((45 * i), 255, 255);
		Color cBoxOut = MakeColorHSB((45 * i), 255, 55);

		DrawRectangle(x, y, tileSz, tileSz, cBox, cBoxOut);
		drawBoxDots(x, y, i);
	}
}

void drawBoxDots(short x, short y, short i)
{
	short off = tileSz * 0.25, r = tileSz * 0.1;
	short newX = x + (tileSz * 0.5), newY = y + (tileSz * 0.5);

	float offX, offY;

	switch (i)
	{
	case 0:

		DrawCircle(newX, newY, r, White);
		break;

	case 1:

		DrawCircle(newX - off, newY - off, r, White);
		DrawCircle(newX + off, newY + off, r, White);
		break;

	case 2:

		DrawCircle(newX, newY, r, White);
		DrawCircle(newX + off, newY - off, r, White);
		DrawCircle(newX - off, newY + off, r, White);
		break;

	case 3:

		DrawCircle(newX + off, newY - off, r, White);
		DrawCircle(newX - off, newY + off, r, White);
		DrawCircle(newX - off, newY - off, r, White);
		DrawCircle(newX + off, newY + off, r, White);
		break;

	case 4:

		DrawCircle(newX + off, newY - off, r, White);
		DrawCircle(newX - off, newY + off, r, White);
		DrawCircle(newX - off, newY - off, r, White);
		DrawCircle(newX + off, newY + off, r, White);
		DrawCircle(newX, newY, r, White);
		break;

	case 5:

		DrawCircle(newX + off, newY - off, r, White);
		DrawCircle(newX - off, newY + off, r, White);
		DrawCircle(newX - off, newY - off, r, White);
		DrawCircle(newX + off, newY + off, r, White);
		DrawCircle(newX + off, newY, r, White);
		DrawCircle(newX - off, newY, r, White);
		break;

	case 6:

		DrawCircle(newX, newY, r, White);
		for (int i = 0; i < 6; i++)
		{
			offX = 1.25 * off * cos(Radians(30 + (60 * i)));
			offY = 1.25 * off * sin(Radians(30 + (60 * i)));

			DrawCircle(newX + offX, newY + offY, r, White);
		}
	}
}

void drawTiles(short w, short h)
{
	string txt = "";
	bool tileSpecial = false;
	short tmp = 0;
	Image objImg = LoadImage("test.png");

	for (int i = 1; i < (w - 1); i++)
	{
		for (int j = 1; j < (h - 1); j++)
		{
			switch (levelMap[i][j])
			{
			case '1':

				DrawRectangle(ScrCenterX - pOffX + (i * tileSz), ScrCenterY - pOffY + (j * tileSz), tileSz, tileSz, cObj);
				break;
			
			case 'a':
			case 'b':
			case 'c':
			case 'd':
			case 'e':
			case 'f':
			case 'g':
			case 'h':

				tmp = levelMap[i][j] - 96;
				txt = to_string(tmp);

				tileSpecial = false;

				if (levelMap[i][j] == 'g')
				{
					txt = "???";
					tileSpecial = true;
				}

				else if (levelMap[i][j] == 'h')
				{
					txt = "•   •";
					tileSpecial = true;
				}

				else
					tileSpecial = false;
					
				DrawRectangle(ScrCenterX - pOffX + (i * tileSz), ScrCenterY - pOffY + (j * tileSz), tileSz, tileSz, 0U, White);
				DrawString(ScrCenterX - pOffX + (i * tileSz) + (0.5 * tileSz), ScrCenterY - pOffY + (j * tileSz) - (0.1 * tileSz) + (0.3 * tileSz * tileSpecial), txt.c_str(), txtFont.c_str(), (0.8 * tileSz) * (0.5 + (0.5 * !tileSpecial)), White, true);
				break;

			case 'p':

				DrawImage(ScrCenterX - pOffX + (powerPos[0] * tileSz), ScrCenterY - pOffY + (powerPos[1] * tileSz), objImg);
				break;
			}
		}
	}
}

void startCutscene(short n)
{
	long double t = programTimer;
	long double wF = 1000.0 / 13.0;

	short cx = 0, cy = 0;
	short UIsize = 66;
	bool drawUI = true;

	Color bg = cBg;
	float x = -166.5;

	while (t > R)
	{
		t -= R;
	}

	long double r = 500 + 1000.0 * abs(R - t);
	Wait(r);
	
	Image g = LoadImage("cutscene.gif");

	double tEvent = 0;
	auto cutClockS = steady_clock::now();

	while (true)
	{
		auto cutClockE = steady_clock::now();
		auto delta = duration_cast<seconds>(cutClockE - cutClockS);
		tEvent = static_cast<double>(delta.count());

		drawUI = eventCutscene(tEvent, bg, cx, cy);

		DrawImage((x + cx + shakeX), (cy + shakeY), g);

		if (drawUI)
		{
			DrawRectangle(0, 0, IMM2D_WIDTH, UIsize, cT);
			DrawRectangle(0, IMM2D_HEIGHT - UIsize, IMM2D_WIDTH, UIsize, cT);
		}

		else
		{
			DrawRectangle(0, IMM2D_HEIGHT - UIsize, 50, UIsize, cT);
		}
		
		Wait(wF);
		tEvent += wF;

		Clear(bg);
	}
}

bool eventCutscene(short time, Color& bg, short& cx, short &cy)
{
	bool b = false;
	double t = time;

	if (t >= 13.6)
	{
		cx = -250;
		cy = -100;
		return false;
	}

	else if (t >= 9)
	{
		bg = Black;
		return false;
	}

	else if (t >= 3 && t <= 5.5)
	{
		b = (t <= 4.25) ? true : false;
		shakeCutscene(b);
	}

	return true;
}

void shakeCutscene(bool s)
{
	shake += (135 + (rand() % 91));
	shakeS += (2 * s) - 1;

	shakeX = shakeS * cos(Radians(shake));
	shakeY = shakeS * sin(Radians(shake));
}

void drawDebug(bool show)
{
	if (show)
	{
		string debug;
		debug = "Pos: " + to_string(pMapX) + ", " + to_string(pMapY) + "\nTile: " + to_string((char)levelMap[pMapX][pMapY]);
		for (int i = 0; i < MAXEL; i++)
		{
			debug += "\nBox" + to_string(i + 1) + ": " + to_string(objPos[0][i]) + ", " + to_string(objPos[1][i]);
			debug += "\nTile" + to_string(i + 1) + ": " + to_string(tilePos[0][i]) + ", " + to_string(tilePos[1][i]);
		}
		
		debug += "\npL: " + to_string(pFx) + ", " + to_string(pFy);
		debug += "\n" + to_string(canPull) + to_string(pulling) + to_string(pulledBox) + " " + to_string(uniqueDir);
		debug += "\n" + to_string(programTimer) + " " + to_string(lostTime);

		DrawString(0, 0, debug.c_str(), "Arial", 15, White);
	}
}
