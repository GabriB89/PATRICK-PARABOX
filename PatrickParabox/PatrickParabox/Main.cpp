// DEFINIZIONI E LIBRERIE //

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



// STARTUP:

void intro(bool instant);
void introPlus(short offset, bool instant, float tmp);
void fadeIntro();
void loadingBar();
void transition(short i, bool close, bool color);
void fullTransition(bool reset, short l);

// MAIN MENU:

void mainMenu();
void resetVariables();

void drawButton(short x, short y, string button);
short checkInputButton(bool& click);
void drawRecords(float t);

void openGallery();
void drawGallery(short& g, short P);

// GAMELOOP:

void startGame();
void nextFrame();

void loadLevel(short level, short mW, short mH);
bool levelProgress(short &progress);

void mapInfo(short& mW, short& mH, short l);
void clearMap(short mW, short mH);

void gameOver();

// PLAYER E AZIONI:

void playerActions(bool control, char input, short &b, short l);
void pMovement(char movement);
void drawHat();

void checkTile();
bool checkColl();

void fixObjPos();

// DISEGNO OGGETTI:

void drawMap(short w, short h, short l);
void drawPerimeterMap(short x, short y);
void drawMapObj(short map, short pSpawnX, short pSpawnY);

void addTile(short x, short y, short w, short h, char tile);
void drawTiles(short w, short h);

void drawPlayer(char in, bool moving, short &b, short l);
void playerEyes(char in, short x, short y, bool m, short &b, short l);
void changeObjectsColors(short l);

void drawUI(short progress, short tot, short level);
void drawDebug(bool show);

// SCATOLE:

void createBox(short x, short y);

void drawBoxes(short w, short h, short l);
void drawBoxDots(short x, short y, short i);

bool checkBoxColl();
bool canBoxMove();
short checkPullBox(bool pull);

// CUTSCENE:

void startCutscene(short n);
bool eventCutscene(short time, Color& bg, Color &c, short& cx, short &cy, bool &l, float frame);
void shakeScreen(bool s, bool c);

// TIMER (chrono):

void updChrono();
void updTimer(short &l, auto c, bool &nextLvl);



// VARIABILI GLOBALI //



// SCHERMO:

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;
const float dSCREEN = sqrt((IMM2D_WIDTH * IMM2D_WIDTH) + (IMM2D_HEIGHT * IMM2D_HEIGHT));

short shake = 0, shakeX = 0, shakeY = 0, shakeS = 0;

// COSTANTI:

const short PLAYERSPEED = 5;
const short TILESIZE = 80;

const short MAXOBJECTS = 8;
const short LEVELS = 20;

const long double R = (393.0 / 13.0);
const float FLOATSIZE = pow(2, (8 * sizeof(float)));

const short FPS = 30;
const short FRAMETIME = floor(1000 / FPS);

const short FINALTIMER = 60;

// STARTUP:

short colFade = 255;
bool gUnlocked = true;
float records[2] = { FLOATSIZE, FLOATSIZE };

// MAPPA:

float objPos[2][MAXOBJECTS] = { 0 };
char levelMap[15][11] = { 0 };
short tilePos[2][MAXOBJECTS] = { 0 };
short powerPos[2] = { 0 };

short prevMapSzX = 9, prevMapSzY = 9;

// PLAYER:

short pAnimX = 0, pAnimY = 0, pFrame = 0;
short movX = 0, movY = 0;
short pMapX = 0, pMapY = 0;

short pDir = -1;
int eyeFrame = 0;

short pOffX = 0, pOffY = 0;

short hat = 0;
Image pHat = LoadImage("");

bool buffer = false;
bool control = false;
bool pMoving = false;

short face = false;
bool playerDeath = false;

// SCATOLE:

bool canPull = false;
bool pulling = false;
bool hasPulled = false;

short uniqueDir = -1;
char uniqueMove = ' ';

short lBoxes = 0;
bool bMoving = false;
short box = -1;
short pulledBox = -1;

// TIMER (chrono):

auto tStart = steady_clock::now();
auto tNow = steady_clock::now();
long double programTimer = 0;
double t1t = 0, t2t = 0;

float timer = 0;
float startTimer = 0;
float lostTime = 0;
float totTimer = FLOATSIZE;

// COLORI:

Color cObj = MakeColorHSB(180, (150 + rand() % 106), (75 + rand() % 26));
Color cBg = MakeColor(41, 24, 41);
Color cAnim = MakeColor(colFade, colFade, colFade);

Color pColor = MakeColorHSB(324, 100, 75);
Color pColor2 = MakeColorHSB(324, 100, 25);
Color pColor3 = MakeColorHSB(324, 100, 175);

// ALTRO:

string txtFont = "Courier";
bool reset = false;

short rif = 0;
bool dev = false;



// INIZIO PROGRAMMA //



void run()
{
	srand(time(NULL));

	if (false)
	{
		intro(false);
		fadeIntro();
		loadingBar();
	}
	
	mainMenu();
}

void updChrono()
{
	tNow = steady_clock::now();
	auto delta = duration<double>(tNow - tStart);
	programTimer = static_cast<long double>(delta.count());
}

void resetVariables()
{
	pAnimX = 250;
	pAnimY = 20;
	pMapX = 0;
	pMapY = 0;
	pFrame = 0;
	movX = 0;
	movY = 0;

	eyeFrame = 0;
	pOffX = 0;
	pOffY = 0;
	face = 0;

	lBoxes = 0;
	reset = false;

	canPull = false;
	pulling = false;
	hasPulled = false;

	uniqueDir = -1;
	uniqueMove = ' ';

	pMoving = false;
	bMoving = false;

	box = -1;
	pulledBox = -1;

	buffer = false;
	control = false;

	timer = 0;
	startTimer = 0;
	lostTime = 0;
	totTimer = FLOATSIZE;

	shake = rand() % 360;

	pColor = MakeColorHSB(324, 100, 75);
	pColor2 = MakeColorHSB(324, 100, 25);
	pColor3 = MakeColorHSB(324, 100, 175);

	cObj = MakeColorHSB(180, (150 + rand() % 106), (75 + rand() % 26));
	cBg = MakeColor(41, 24, 41);
}

void intro(bool inst)
{
	float x, y, dist = 50, rot = 315;
	DrawString(ScrCenterX, 40, "Made with Immediate2D on", txtFont.c_str(), 50, cAnim, true);

	float tmp = FRAMETIME * 0.5 * !inst;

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
	double tmp = totTimer;
	resetVariables();

	bool loop = true;
	float b = sqrt((IMM2D_HEIGHT * IMM2D_HEIGHT) + (IMM2D_WIDTH * IMM2D_WIDTH));

	bool isClicking = false;
	Color cHat = MakeColor(26, 10, 23);

	Clear(cBg);
	Image bg = LoadImage("./images/menuBg.png");

	DrawImage(0, 0, bg);
	drawRecords(tmp);

	drawButton(200, 350, "Play");
	drawButton(200, 500, "Gallery");

	if (!gUnlocked)
		drawButton(200, 500, "blocked");

	drawButton(200, 650, "Quit");

	DrawCircle(600, 400, 30, DarkGray);
	DrawCircle(900, 400, 30, DarkGray);
	DrawString(600, 375, "<", "Arial", 35, White, true);
	DrawString(900, 375, ">", "Arial", 35, White, true);

	drawPlayer(-1, false, rif, -1);

	while(loop)
	{ 
		short o = checkInputButton(isClicking);

		if (o == 0 || o == 1 || o == 2)
		{
			drawButton(200, (350 + (150 * o)), "clicked");
		}
			
		else
		{
			DrawRectangle(630, 0, 240, IMM2D_HEIGHT, cHat);
			drawPlayer(-1, false, rif, -1);

			if (hat < 0)
				hat = 19;

			if (hat > 19)
				hat = 0;

			if (hat == 0)
			{
				drawPlayer(-1, false, rif, -1);
			}

			else
			{
				string nHat = "./images/hats/hat" + to_string(hat) + ".png";
				pHat = LoadImage(nHat.c_str());

				if (hat < 4 || (hat > 5 && hat < 14 && hat != 10) || (hat > 15 && hat < 19))
				{
					drawPlayer(-1, false, rif, -1);
					drawHat();
				}

				else
				{
					drawHat();
					drawPlayer(-1, false, rif, -1);
				}
			}

			DrawString(750, 600, (to_string(hat + 1) + " / 20").c_str(), txtFont.c_str(), 45, LightGray, true);
			continue;
		}

		Wait(100);
		updChrono();

		if (o == 0)
		{
			loop = false;
			drawButton(200, (350 + (150 * o)), "Play");

			startGame();
		}

		else if (o == 1)
		{
			loop = false;

			drawButton(200, (350 + (150 * o)), "Gallery");

			if (!gUnlocked)
				drawButton(200, (350 + (150 * o)), "blocked");

			openGallery();
		}

		else if (o == 2)
		{
			loop = false;

			drawButton(200, (350 + (150 * o)), "Quit");

			Wait(500);
			updChrono();

			while (b > 0)
			{
				b -= 50;
				transition(b, true, true);
			}

			Clear(Black);
			Wait(1000);
			CloseWindow();
		}

		else
		{
			loop = true;
		}
	}
}

void drawButton(short x, short y, string b)
{
	string bType = "./images/buttons/";
	bType += b + "Button.png";

	Image bImg = LoadImage(bType.c_str());

	UseAntiAliasing();
	DrawImage(x - 162, y - 66, bImg);
	StopAntiAliasing();
}

void drawRecords(float t)
{
	bool b = false;

	records[1] = t;
	if (t < records[0])
		records[0] = t;

	do
	{
		string txt = "--:--:--";
		int time = floor(records[b] * 100);

		short min = 0, s = 0, m = 0;

		if (records[b] < FLOATSIZE)
		{
			gUnlocked = true;

			m = time - (100 * floor(time / 100)); 
			time -= m;
			time /= 100;

			s = time % 60;
			min = floor((time - s) / 60);

			txt = to_string(min) + " : " + to_string(s) + " : " + to_string(m);
		}

		DrawString(125 - (35 * !b), 10 + (90 * !b), txt.c_str(), txtFont.c_str(), 50 - (10 * !b), White);
		b = !b;
	}

	while (b);

	short x = 35, y = 80;

	DrawLine(x, y, x + 60, y, 5, White);
	DrawLine(x + 60, y, x + 80, y - 50, 5, White);
	DrawLine(x + 80, y - 50, x + 55, y - 35, 5, White);
	DrawLine(x + 55, y - 35, x + 30, y - 70, 5, White);
	DrawLine(x + 5, y - 35, x + 30, y - 70, 5, White);
	DrawLine(x + 5, y - 35, x - 20, y - 50, 5, White);
	DrawLine(x - 20, y - 50, x, y, 5, White);
	DrawLine(x - 5, y - 14, x + 65, y - 14, 5, White);

	DrawArc(x + 17, y + 55, 30, 5, White, Tau / 9, (0.875 * Tau));
	DrawLine(x + 25, y + 35, x + 39, y + 35, 5, White);
	DrawLine(x + 39, y + 35, x + 39, y + 21, 5, White);

	DrawLine(x + 17, y + 55, x + 17, y + 40, 5, White);
	DrawLine(x + 17, y + 55, x + 25, y + 63, 5, White);
}

short checkInputButton(bool &click)
{
	int mX, mY;
	short tmp = 0;

	while (true)
	{
		Wait(FRAMETIME);
		updChrono();

		mX = MouseX();
		mY = MouseY();

		if (mX <= 500)
		{
			for (int i = 0; i < 3; i++)
			{
				if (mX >= 26 && mX <= 324)
				{
					if (mY >= 284 + (150 * i) && mY <= 383 + (150 * i))
					{
						if (LeftMousePressed())
							return i;
					}					
				}					
			}
		}

		else
		{
			for (short j = 0; j < 2; j++)
			{
				if (mX >= 570 + (300 * j) && mX <= 630 + (300 * j))
				{
					if (mY >= 370 && mY <= 430)
					{
						if (LeftMousePressed())
						{
							if (!click)
							{
								click = true;
								tmp = (j * 2) - 1;
								hat += tmp;
							}	
						}

						else
						{
							click = false;
						}
					}
				}
			}
		}

		return 99;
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

	pAnimX = 80 * (pMapX - 1);
	pAnimY = 80 * (pMapY - 1);

	objPos[0][MAXOBJECTS - 1] = pAnimX / (10.0 * PLAYERSPEED);
	objPos[1][MAXOBJECTS - 1] = pAnimY / (10.0 * PLAYERSPEED);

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

		addTile(7, 4, 1, 1, 'a');
		addTile(4, 7, 1, 1, 'b');
		addTile(1, 4, 1, 1, 'c');
		addTile(4, 1, 1, 1, 'd');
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
		createBox(2, 7);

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

	case 20:

		addTile(4, 1, 1, 3, '1');
		addTile(4, 7, 1, 3, '1');
		addTile(10, 1, 1, 3, '1');
		addTile(10, 7, 1, 3, '1');
		addTile(5, 3, 2, 1, '1');
		addTile(5, 1, 5, 1, '1');
		addTile(6, 2, 1, 1, '1');
		addTile(8, 2, 1, 1, '1');
		addTile(8, 3, 2, 1, '1');
		addTile(6, 8, 3, 1, '1');

		addTile(2, 2, 1, 1, 'a');
		addTile(2, 5, 1, 1, 'b');
		addTile(2, 8, 1, 1, 'c');
		addTile(12, 2, 1, 1, 'd');
		addTile(12, 5, 1, 1, 'e');
		addTile(12, 8, 1, 1, 'f');
		addTile(7, 7, 1, 1, 'g');
		addTile(7, 9, 1, 1, 'p');
		addTile(7, 2, 1, 1, 'h');
		addTile(5, 2, 1, 1, '?');
		addTile(9, 2, 1, 1, '?');

		createBox(4, 4);
		createBox(4, 5);
		createBox(4, 6);
		createBox(10, 4);
		createBox(10, 5);
		createBox(10, 6);
		createBox(7, 3);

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
		if (tmp > 0 && tmp < (MAXOBJECTS + 1))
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

			pDir = 90;
			break;

		case 'l':

			pDir = 180;
			break;

		case 'd':

			pDir = 270;
			break;

		case 'r':

			pDir = 0;
			break;
		}

		movX = cos(Radians(pDir));
		movY = sin(Radians(pDir));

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

void fixObjPos()
{
	for (short i = 0; i < MAXOBJECTS; i++)
	{
		short tmp = round(objPos[0][i]);
		objPos[0][i] = tmp;

		tmp = round(objPos[1][i]);
		objPos[1][i] = tmp;
	}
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
		for (int i = 0; i < MAXOBJECTS - 2; i++)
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

			for (short j = 0; j < MAXOBJECTS - 1; j++)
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

void playerActions(bool c, char in, short &b, short l)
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
				pDir += 180 * (!hasPulled);
				pDir = pDir % 360;

				pulling = false;
				hasPulled = true;

				fixObjPos();
			}	

			break;

		case 'r':
		case 'R':

			if (l != 20)
			{
				reset = true;
				control = false;
				buffer = false;
				pMoving = false;
				bMoving = false;

				movX = 0;
				movY = 0;

				pFrame = pFrame % PLAYERSPEED;
			}

			break;

		case 'q':
		case 'Q':

			dev = !dev;
			break;

		default:

			pMovement(' ');
			break;
		}

		if (pFrame < PLAYERSPEED && pMoving)
		{	
			pAnimX += (TILESIZE * movX) / PLAYERSPEED;
			pAnimY += (TILESIZE * movY) / PLAYERSPEED;

			if (!pulling)
			{
				objPos[0][box] += ((float)bMoving * movX / PLAYERSPEED);
				objPos[1][box] += ((float)bMoving * movY / PLAYERSPEED);
			}

			else
			{
				objPos[0][pulledBox] += 1.0 * movX / PLAYERSPEED;
				objPos[1][pulledBox] += 1.0 * movY / PLAYERSPEED;
			}

			objPos[0][MAXOBJECTS - 1] = pAnimX / (10.0 * PLAYERSPEED);
			objPos[1][MAXOBJECTS - 1] = pAnimY / (10.0 * PLAYERSPEED);
			
		}

		else
		{
			buffer = false;
			pMoving = false;
			bMoving = false;

			movX = 0;
			movY = 0;

			pFrame = pFrame % PLAYERSPEED;
			fixObjPos();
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

	switch (hat)
	{

	case 0:

		drawPlayer(in, pMoving, b, l);
		break;

	case 1:
	case 2:
	case 3:
	case 6:
	case 7:
	case 8:
	case 9:
	case 11:
	case 12:
	case 13:
	case 16:
	case 17:
	case 18:

		drawPlayer(in, pMoving, b, l);
		drawHat();
		break;

	default:

		drawHat();
		drawPlayer(in, pMoving, b, l);
		break;
	}
}

void drawPlayer(char dir, bool moving, short &b, short l)
{
	short x = ScrCenterX + pAnimX - (TILESIZE / 2) - pOffX;
	short y = ScrCenterY + pAnimY - (TILESIZE / 2) - pOffY;

	DrawRectangle(x, y, TILESIZE, TILESIZE, pColor, pColor3);
	playerEyes(dir, x, y, moving, b, l);
}

void playerEyes(char in, short x, short y, bool m, short &b, short l)
{
	short eyeDir = (uniqueDir < 0) ? pDir + (180 * pulling) : uniqueDir;

	short offx = 6 * cos(Radians(eyeDir));
	short offy = 6 * sin(Radians(eyeDir));

	short eyeX = x + (TILESIZE / 2.0), eyeY = y + (TILESIZE / 2.0);

	face = (l == 20) ? 2 : face;
	face = (playerDeath) ? 1 : face;

	offx = (pDir < 0) ? 0 : offx;
	offy = (pDir < 0) ? 0 : offy;


	if (face == 1)
	{
		DrawCircle(eyeX - 22, eyeY, 8, pColor2);
		DrawCircle(eyeX + 22, eyeY, 8, pColor2);
		DrawLine(eyeX, eyeY - 20, eyeX - 31, eyeY - 5, 9, pColor);
		DrawLine(eyeX, eyeY - 20, eyeX + 31, eyeY - 5, 9, pColor);
	}

	else
	{
		if (eyeFrame > b)
		{
			DrawLine(eyeX + offx - 28, eyeY + offy, eyeX + offx - 16, eyeY + offy, 7, pColor2);
			DrawLine(eyeX + offx + 28, eyeY + offy, eyeX + offx + 16, eyeY + offy, 7, pColor2);

			if (eyeFrame > b + 5)
			{
				b = (rand() % 51) + 50;
				eyeFrame = 0;
			}
		}

		else if (face == 2)
		{
			DrawCircle(eyeX + offx - 22, eyeY + offy, 8, pColor2);
			DrawCircle(eyeX + offx + 22, eyeY + offy, 8, pColor2);

			if (face == 2)
			{
				DrawLine(eyeX + offx, eyeY + offy + 14, eyeX + offx - 27, eyeY + offy - 13, 9, pColor);
				DrawLine(eyeX + offx, eyeY + offy + 14, eyeX + offx + 27, eyeY + offy - 13, 9, pColor);
			}
		}

		else
		{
			DrawCircle(eyeX + offx - 22, eyeY + offy, 8, pColor2);
			DrawCircle(eyeX + offx + 22, eyeY + offy, 8, pColor2);
		}
	}
}

void drawHat()
{
	UseAntiAliasing();
	DrawImage(ScrCenterX + pAnimX - (3 * TILESIZE / 2) - pOffX + 4, ScrCenterY + pAnimY - (3 * TILESIZE / 2) - pOffY + 3, pHat);
	StopAntiAliasing();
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

void startGame()
{
	short l = 12;
	short mW = 0, mH = 0;

	bool tmpR = false;
	bool nextLvl = false;
	bool endGame = false;

	short blinkWait = 70;
	startTimer = programTimer;

	auto countdown = steady_clock::now();

	while (true)
	{
		nextLvl = false;
		short progress = 0;

		if (endGame)
		{
			l = 1;
			endGame = false;
			break;
		}

		if (l != 20)
		{
			totTimer = timer;
			fullTransition(tmpR, l);
		}

		else
		{
			startCutscene(1);
			changeObjectsColors(l);
		}
		
		mapInfo(mW, mH, l);
		loadLevel(l, mW, mH);

		control = true;
		face = 0;

		ClearInputBuffer();
		countdown = steady_clock::now();
	
		while (!nextLvl)
		{
			char Input = LastBufferedKey();

			pFrame += pMoving;
			eyeFrame++;

			drawMap(mW, mH, l);
			playerActions(control, Input, blinkWait, l);

			if (reset)
			{
				nextLvl = true;
				lostTime--;
				continue;
			}

			nextLvl = levelProgress(progress);
			drawUI(progress, lBoxes, l);

			drawDebug(dev);

			if ((Input == 'l' || Input == 'L') && dev)
			{
				nextLvl = true;
			}

			if (nextLvl)
			{
				if(l == 20)
					totTimer += FINALTIMER - timer;

				control = false;
				Wait(1000);
				updChrono();
			}
			
			updTimer(l, countdown, nextLvl);
			nextFrame();
		}

		tmpR = reset;

		if (l != 20)
		{
			l -= reset;
			reset = false;
			l++;
		}

		else
		{
			startCutscene(2);
			endGame = true;
		}
		
		clearMap(mW, mH);
	}

	mainMenu();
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
	Wait(FRAMETIME);
	updChrono();

	Clear(cBg);
}

void updTimer(short &l, auto countdown, bool &nextLvl)
{
	auto t = steady_clock::now();
	auto delta = duration<double>(t - countdown);
	float c = static_cast<float>(delta.count());

	if (l != 20)
	{
		timer = 1 + programTimer - startTimer - lostTime;
	}

	else
	{
		timer = FINALTIMER - c;
		shakeScreen(false, false);

		if (timer < 0)
		{
			gameOver();
			playerDeath = false;

			l--;
			nextLvl = true;
		}
	}
}

void gameOver()
{
	playerDeath = true;
	totTimer += FINALTIMER;
	short alpha = 0;

	while (alpha <= 255)
	{
		Color c = MakeColor(0, 0, 0, alpha);
		DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, c);
		Wait(FRAMETIME);
		alpha += 5;
	}
	
	face = 1;
	control = false;

	short c = 0;

	pAnimX = 480;
	pAnimY = 320;

	while (alpha > 0)
	{
		alpha -= 15;
		Clear();

		if (hat == 0)
		{
			drawPlayer(-1, pMoving, rif, 20);
		}

		else if (hat < 4 || (hat > 5 && hat < 14 && hat != 10) || (hat > 15 && hat < 19))
		{
			drawPlayer(-1, false, rif, -1);
			drawHat();
		}

		else
		{
			drawHat();
			drawPlayer(-1, pMoving, rif, 20);
		}

		Color c = MakeColor(0, 0, 0, alpha);
		DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, c);

		Wait(FRAMETIME);
	}
	
	if (hat == 0)
	{
		drawPlayer(-1, pMoving, rif, 20);
	}

	else if (hat < 4 || (hat > 5 && hat < 14 && hat != 10) || (hat > 15 && hat < 19))
	{
		drawPlayer(-1, false, rif, -1);
		drawHat();
	}

	else
	{
		drawHat();
		drawPlayer(-1, pMoving, rif, 20);
	}

	Wait(500);

	while(c < 250)
	{
		c += 5;
		Color g = MakeColor(c, c, c);

		DrawString(ScrCenterX, 20, "GAME OVER", txtFont.c_str(), 70, g, true);
		Wait(FRAMETIME);
	}

	c = 0;

	while (c < 250)
	{
		c += 5;
		Color g = MakeColor(c, c, c);

		DrawString(ScrCenterX, 630, "Press Space to continue", txtFont.c_str(), 60, g, true);
		Wait(FRAMETIME);
	}

	ClearInputBuffer();

	while (LastBufferedKey() != ' ')
	{
		Wait(FRAMETIME);
	}

	alpha = 0;

	while (alpha <= 255)
	{
		Color c = MakeColor(0, 0, 0, alpha);
		DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, c);
		Wait(FRAMETIME);
		alpha += 5;
	}

	face = 0;
	timer = FINALTIMER;
	updChrono();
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

	case 20:

		mW = 15;
		mH = 11;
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

	if (tilePos[0][MAXOBJECTS - 1] == pMapX && tilePos[1][MAXOBJECTS - 1] == pMapY && !buffer)
	{
		progress++;
	}

	bool end = (progress > lBoxes) ? true : false;
	return end;
}

void drawUI(short p, short tot, short lvl)
{	
	short pos = (pAnimY < 160) ? (160 - pAnimY) : 0;
	string levelNames[LEVELS] =
	{
		"Welcome",
		"Double Boxes",
		"Similar to last one",
		"The corridor",
		"Now there's 4 of them",
		"What's that thing?",
		"Corridor 2.0",
		"All faces",
		"Plus",
		"Make it happy!",
		"Symmetry",
		"Another Corridor",
		"G",
		"Another... corridor?",
		"All faces again",
		"Are they in order?",
		"Rectangle corridor",
		"Eighteen",
		"All... faces?",
		"THE SEVENTH FACE."
	};

	// UI OBJECTS

	short rOut = 3;
	short h = 100;
	short l = 25;

	Color c = (lvl == 20) ? MakeColor(255, 51, 51) : White;

	DrawRectangle(0, 0 - pos, IMM2D_WIDTH, h - pos, White);
	DrawRectangle(rOut, rOut - pos, IMM2D_WIDTH - (2 * rOut), h - (2 * rOut) - pos, Black);
	
	DrawLine((IMM2D_WIDTH / 3.0), 0, (IMM2D_WIDTH / 3.0), h - rOut - (2 * pos), rOut, White);
	DrawLine(2.0 * (IMM2D_WIDTH / 3.0), 0, 2.0 * (IMM2D_WIDTH / 3.0), h - rOut - (2 * pos), rOut, White);

	DrawRectangle(0, h - (2 * pos), (IMM2D_WIDTH * 0.4), 50, White);
	DrawRectangle(rOut, h + rOut - (2 * pos), (IMM2D_WIDTH * 0.4) - (2 * rOut), 50 - (2 * rOut), Black);

	// UI TIMER

	DrawArc(50 + shakeX, (h / 2.0) - (2 * pos) + shakeY, 38, 1.5 * rOut, White, 0, Tau);

	float lX = l * cos(Radians((6 * timer) - 90));
	float lY = l * sin(Radians((6 * timer) - 90));
	DrawLine(50 + shakeX, (h / 2) - (2 * pos) + shakeY, (lX + (h / 2.0)) + shakeX, (lY + (h / 2.0) - (2 * pos)) + shakeY, (0.75 * rOut), Yellow);

	lX = l * cos(Radians((360 * timer) - 90));
	lY = l * sin(Radians((360 * timer) - 90));
	DrawLine(50 + shakeX, (h / 2) - (2 * pos) + shakeY, (lX + (h / 2.0)) + shakeX, (lY + (h / 2.0) - (2 * pos)) + shakeY, (1.5 * rOut), White);

	string UItimer = "";

	if (timer < 1000.0)
	{
		int tmp1 = floor(timer * 100);
		int tmp2 = tmp1 - (floor(tmp1 / 100.0) * 100);
		int tmp3 = (tmp1 - tmp2) / 100;

		UItimer = to_string(tmp3) + "." + to_string(tmp2);
	}

	else
	{
		UItimer = "999.9 +";
	}
	
	DrawString(85 + shakeX, 15 - (2 * pos) + shakeY, UItimer.c_str(), txtFont.c_str(), 50, c);

	// UI BOXES

	DrawRectangle((IMM2D_WIDTH / 3.0) + 25, 12 - (2 * pos), 76, 76, White);

	DrawArc((IMM2D_WIDTH / 3.0) + 35, 22 - (2 * pos), 14, 6, Black, Tau / 2, 0.75 * Tau);
	DrawArc((IMM2D_WIDTH / 3.0) + 90, 22 - (2 * pos), 14, 6, Black, 0.75 * Tau, Tau);
	DrawArc((IMM2D_WIDTH / 3.0) + 90, 77 - (2 * pos), 14, 6, Black, 0, Tau / 4);
	DrawArc((IMM2D_WIDTH / 3.0) + 35, 77 - (2 * pos), 14, 6, Black, Tau / 4, Tau / 2);

	DrawCircle((IMM2D_WIDTH / 3.0) + 44, 31 - (2 * pos), 7, Black);
	DrawCircle((IMM2D_WIDTH / 3.0) + 82, 69 - (2 * pos), 7, Black);

	string UIboxes = to_string(p) + " / " + to_string(tot + 1);
	DrawString(ScrCenterX + 45, 12 - (2 * pos), UIboxes.c_str(), txtFont.c_str(), 51, White, true);

	// UI ROOMS

	DrawLine(2.0 * (IMM2D_WIDTH / 3.0) + 24, 14 - (2 * pos), 2.0 * (IMM2D_WIDTH / 3.0) + 24, 86 - (2 * pos), 6, White);
	DrawLine(2.0 * (IMM2D_WIDTH / 3.0) + 24, 14 - (2 * pos), 2.0 * (IMM2D_WIDTH / 3.0) + 79, 14 - (2 * pos), 6, White);
	DrawLine(2.0 * (IMM2D_WIDTH / 3.0) + 79, 14 - (2 * pos), 2.0 * (IMM2D_WIDTH / 3.0) + 79, 86 - (2 * pos), 6, White);
	DrawCircle(2.0 * (IMM2D_WIDTH / 3.0) + 64, 50 - (2 * pos), 5, White);

	string UIrooms = to_string(lvl) + " / " + to_string(LEVELS);
	DrawString(2.0 * (IMM2D_WIDTH / 3.0) + 103, 12 - (2 * pos), UIrooms.c_str(), txtFont.c_str(), 50, White);

	// UI LEVELNAME

	string UIlvlName = levelNames[lvl - 1];
	DrawString((0.2 * IMM2D_WIDTH) - shakeX, h + rOut - (2 * pos) - shakeY, UIlvlName.c_str(), txtFont.c_str(), 25, c, true);
}

void transition(short i, bool c, bool color)
{
	Color tmp = (color) ? Black : White;

	if (c)
	{
		DrawArc(ScrCenterX, ScrCenterY, i, 52, tmp, 0, Tau);
	}

	else
	{
		Clear(tmp);
		DrawCircle(ScrCenterX, ScrCenterY, i, cBg);
	}
	
	Wait(FRAMETIME);
	updChrono();
}

void fullTransition(bool reset, short l)
{
	auto tTstart = steady_clock::now();
	auto second = 1s;

	auto tmpS = steady_clock::now();
	short border = floor(dSCREEN);

	if (!reset)
	{
		control = false;

		while (border > 0)
		{
			border -= 50;
			transition(border, true, true);
		}

		auto tmpE = steady_clock::now();
		auto tmp = duration<double>(tmpE - tmpS);
		t1t = static_cast<double>(tmp.count());

		Clear(Black);
		changeObjectsColors(l);

		Wait(500);

		auto tmp2 = steady_clock::now();

		while (border < (dSCREEN / 2.0))
		{
			border += 50;
			transition(border, false, true);
		}

		auto tmp3 = steady_clock::now();
		auto j = duration<double>(tmp3 - tmp2);
		t2t = static_cast<double>(j.count());
		

		//border = floor();
		//trSize = floor(n);
	}

	pDir = -1;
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

void openGallery()
{
	ClearInputBuffer();

	const short PAGES = 20;
	short galleryPage = 0;
	bool mouseClick = false, changePage = false, exit = false;

	drawGallery(galleryPage, PAGES);

	while (!exit)
	{
		while (!changePage)
		{
			Wait(FRAMETIME);
			updChrono();

			short mX = MouseX(), mY = MouseY();
			char c = LastBufferedKey();

			if (c == Esc)
			{
				changePage = true;
				exit = true;
				continue;
			}

			if ((mX >= 10 && mX <= 110) || (mX >= IMM2D_WIDTH - 110 && mX <= IMM2D_WIDTH - 10))
				if (mY >= ScrCenterY - 25 && mY <= ScrCenterY + 25)
					if (LeftMousePressed())
					{
						if (!mouseClick)
						{
							galleryPage += (mX < 500) ? -1 : 1;

							mouseClick = true;
							changePage = true;
						}
					}

					else
					{
						mouseClick = false;
					}
		}

		changePage = false;
		drawGallery(galleryPage, PAGES);
	}

	Clear();
	mainMenu();
}

void drawGallery(short &g, short P)
{
	short imgBorder = 10;
	DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, DarkGray);

	DrawCircle(60, ScrCenterY, 50, LightGray);
	DrawCircle(IMM2D_WIDTH - 60, ScrCenterY, 50, LightGray);

	DrawString(60, ScrCenterY - 50, "<", "Arial", 65, White, true);
	DrawString(IMM2D_WIDTH - 60, ScrCenterY - 50, ">", "Arial", 65, White, true);

	if (g < 0)
		g = P - 1;

	if (g > (P - 1))
		g = 0;

	string imm = "./images/gallery/gallery" + to_string(g + 1) + ".png";
	Image gImg = LoadImage(imm.c_str());

	short offX = (IMM2D_WIDTH - ImageWidth(gImg)) / 2.0;
	short offY = (IMM2D_HEIGHT - ImageHeight(gImg)) / 2.0;

	DrawRectangle(offX - imgBorder, offY - imgBorder, ImageWidth(gImg) + (2 * imgBorder), ImageHeight(gImg) + (2 * imgBorder), Black);
	DrawImage(offX, offY, gImg);

	DrawString(0, 0, to_string(g).c_str(), "Arial", 50, White);
}

void changeObjectsColors(short l)
{
	short objHue = rand() % 360;
	bool objS = false, objB = false;
	switch (l)
	{
	case 19:

		objHue = 30;
		break;

	case 20:

		objS = true;
		objB = true;

		pColor = Black;
		pColor2 = White;
		pColor3 = White;

		break;
	}

	cObj = MakeColorHSB(objHue, (255 - (255 * objS)), (175 + (80 * objB)));
	cBg = MakeColorHSB(objHue, (255 - (255 * objS)), (50 - (50 * objB)));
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

		drawMapObj(l, 3, 7);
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

	case 20:

		drawMapObj(l, 7, 5);
		break;
	}
}

void drawMap(short w, short h, short l)
{
	pOffX = TILESIZE * w / 2.0;
	pOffY = TILESIZE * h / 2.0;

	DrawRectangle(ScrCenterX - pOffX, ScrCenterY - pOffY, TILESIZE * w, TILESIZE, cObj);
	DrawRectangle(ScrCenterX - pOffX, ScrCenterY + pOffY - TILESIZE, TILESIZE * w, TILESIZE, cObj);
	DrawRectangle(ScrCenterX - pOffX, ScrCenterY - pOffY, TILESIZE, TILESIZE * h, cObj);
	DrawRectangle(ScrCenterX + pOffX - TILESIZE, ScrCenterY - pOffY, TILESIZE, TILESIZE * h, cObj);

	drawTiles(w, h);

	pOffY -= (1.5 * TILESIZE);
	pOffX -= (1.5 * TILESIZE);

	drawBoxes(w, h, l);
}

void drawBoxes(short w, short h, short l)
{
	for (int i = 0; i < lBoxes; i++)
	{
		short x = ScrCenterX - (TILESIZE * w / 2.0) + (TILESIZE * objPos[0][i]) - (TILESIZE);
		short y = ScrCenterY - (TILESIZE * h / 2.0) + (TILESIZE * objPos[1][i]) - (TILESIZE);

		Color cBox = (l != 20) ? MakeColorHSB((45 * i), 255, 255) : Black;
		Color cBoxOut = (l != 20) ? MakeColorHSB((45 * i), 255, 55) : White;

		DrawRectangle(x, y, TILESIZE, TILESIZE, cBox, cBoxOut);
		drawBoxDots(x, y, i);
	}
}

void drawBoxDots(short x, short y, short i)
{
	short off = TILESIZE * 0.25, r = TILESIZE * 0.1;
	short newX = x + (TILESIZE * 0.5), newY = y + (TILESIZE * 0.5);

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

	for (int i = 1; i < (w - 1); i++)
	{
		for (int j = 1; j < (h - 1); j++)
		{
			switch (levelMap[i][j])
			{
			case '1':

				DrawRectangle(ScrCenterX - pOffX + (i * TILESIZE), ScrCenterY - pOffY + (j * TILESIZE), TILESIZE, TILESIZE, cObj);
				break;
			
			case 'a':
			case 'b':
			case 'c':
			case 'd':
			case 'e':
			case 'f':
			case 'g':
			case 'h':
			case '?':

				tmp = levelMap[i][j] - 96;
				txt = to_string(tmp);

				tileSpecial = false;

				if (levelMap[i][j] == '?')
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
					
				DrawRectangle(ScrCenterX - pOffX + (i * TILESIZE), ScrCenterY - pOffY + (j * TILESIZE), TILESIZE, TILESIZE, 0U, White);
				DrawString(ScrCenterX - pOffX + (i * TILESIZE) + (0.5 * TILESIZE), ScrCenterY - pOffY + (j * TILESIZE) - (0.1 * TILESIZE) + (0.3 * TILESIZE * tileSpecial), txt.c_str(), txtFont.c_str(), (0.8 * TILESIZE) * (0.5 + (0.5 * !tileSpecial)), White, true);
				break;

			case 'p':

				DrawCircle(ScrCenterX - pOffX + (powerPos[0] * TILESIZE) + (TILESIZE / 2.0), ScrCenterY - pOffY + (powerPos[1] * TILESIZE) + (TILESIZE / 2.0), 35, Black, White);
				DrawRectangle(ScrCenterX - pOffX + (powerPos[0] * TILESIZE) + (TILESIZE / 4.0), ScrCenterY - pOffY + (powerPos[1] * TILESIZE) + (TILESIZE / 4.0), TILESIZE / 2, TILESIZE / 2, White);

				DrawCircle(ScrCenterX - pOffX + (powerPos[0] * TILESIZE) + (TILESIZE / 2.0) - 13, ScrCenterY - pOffY + (powerPos[1] * TILESIZE) + (TILESIZE / 2.0), 4, Black);
				DrawCircle(ScrCenterX - pOffX + (powerPos[0] * TILESIZE) + (TILESIZE / 2.0) + 13, ScrCenterY - pOffY + (powerPos[1] * TILESIZE) + (TILESIZE / 2.0), 4, Black);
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
	bool loopCutscene = true;

	Color bg = cBg;
	Color cU = cBg;

	float x = -166.5;
	Image l = LoadImage("./images/cutscenes/loading.gif");

	float tmp = 0;
	long double tT = 0, r = 0, loopTime = 0;
	short win = -591;
	short credits = 0;

	Image g = LoadImage("./images/cutscenes/cutscene.gif");

	double tEvent = 0;
	auto cutClockS = steady_clock::now();

	short b = floor(dSCREEN);
	short a = 0;

	string cr = "A recreation of\nPatrick's Parabox\n\nDedicated to:\n\nPatrick Traynor\nMy teacher\nMy classmates\nand you <3\n\nProject realized with\nthe help of:\n\nVisual Studio\nimmediate2d\nFlipaClip\n\n\n\n\n\nThank you so much for playing,\nthis was a very fun project\nto make <3";

	switch (n)
	{
	case 1:

		while (t > R)
		{
			t -= R;
		}

		tmp = dSCREEN;
		tT = 1000.0 * (t1t + t2t);
		r = 500 + 1000.0 * abs(R - t);
		loopTime = r - tT;

		if (r > tT + 200)
		{
			while (tmp > 0)
			{
				tmp -= 50;
				transition(tmp, true, true);
			}

			loopTime -= t1t;

			while (loopTime >= t2t + 400)
			{
				DrawImage(-180, 60, l);
				DrawRectangle(0, 650, 100, 100, Black);

				Wait(200);
				loopTime -= 200;
			}

			Clear(bg);

			while (tmp < (dSCREEN / 2.0))
			{
				tmp += 50;
				transition(tmp, false, true);
			}
		}

		else
		{
			Wait(r);
		}

		tEvent = 0;
		cutClockS = steady_clock::now();

		while (loopCutscene)
		{
			auto cutClockE = steady_clock::now();
			auto delta = duration_cast<seconds>(cutClockE - cutClockS);
			tEvent = static_cast<double>(delta.count());

			drawUI = eventCutscene(tEvent, bg, cU, cx, cy, loopCutscene, wF);

			DrawImage((x + cx + shakeX), (cy + shakeY), g);
			DrawRectangle(0, 650, 100, 100, cU);

			if (drawUI)
			{
				DrawRectangle(0, 0, IMM2D_WIDTH, UIsize, Black);
				DrawRectangle(0, IMM2D_HEIGHT - UIsize, IMM2D_WIDTH, UIsize, Black);
			}

			else
			{
				DrawRectangle(0, IMM2D_HEIGHT - UIsize, 50, UIsize, Black);
			}

			Wait(wF);
			tEvent += wF;

			Clear(bg);
		}

		break;

	case 2:

		while (b > 0)
		{
			b -= 50;
			transition(b, true, false);
		}

		Clear(White);
		Wait(1000);
		updChrono();

		for (short i = 38; i > 0; i--)
		{
			win += i;
			Clear(White);

			DrawRectangle(win, 200, 700, 350, Black);
			DrawString(win + 350, 200, "GG!", txtFont.c_str(), 200, White, true);

			Wait(FRAMETIME);
			updChrono();
		}

		Wait(1000);

		while (credits < 2000)
		{
			Clear(White);

			DrawRectangle(win, 200 - credits, 700, 350, Black);
			DrawString(win + 350, 200 - credits, "GG!", txtFont.c_str(), 200, White, true);
			DrawString(ScrCenterX, IMM2D_HEIGHT - credits, cr.c_str(), txtFont.c_str(), 50, Black, true);

			DrawRectangle(100, IMM2D_HEIGHT - credits + 25, 100, 100, 0U, Black);
			DrawRectangle(800, IMM2D_HEIGHT - credits + 25, 100, 100, 0U, Black);
			DrawCircle(125, IMM2D_HEIGHT - credits + 75, 10, Black);
			DrawCircle(175, IMM2D_HEIGHT - credits + 75, 10, Black);
			DrawCircle(825, IMM2D_HEIGHT - credits + 75, 10, Black);
			DrawCircle(870, IMM2D_HEIGHT - credits + 75, 10, Black);

			Wait(FRAMETIME);
			credits += 5;
		}

		Wait(2000);

		while (a < 255)
		{
			Clear(White);

			Color c = MakeColor(0, 0, 0, a);
			a += 5;

			DrawString(ScrCenterX, IMM2D_HEIGHT - credits + 5, cr.c_str(), txtFont.c_str(), 50, Black, true);
			DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, c);

			Wait(FRAMETIME);
		}

		Clear();
		Wait(1000);
		updChrono();

		break;
	}
}

bool eventCutscene(short time, Color& bg, Color &c, short& cx, short &cy, bool &l, float frame)
{
	bool b = false;
	float f = (time * 13.0);

	if (f >= 350)
	{
		l = false;
		return false;
	}

	else if (f >= 286)
	{
		cx = 0;
		cy = 0;
		return false;
	}

	else if (f >= 169.3)
	{
		cx = -250;
		cy = -100;
		return false;
	}

	else if (f >= 112)
	{
		bg = Black;
		return false;
	}

	else if (f >= 80)
	{
		c = 0U;
	}

	else if (f >= 39 && f <= 71)
	{
		b = (f <= 55) ? true : false;
		shakeScreen(b, true);
	}

	else
	{
		shakeX = 0;
		shakeY = 0;
	}

	return true;
}

void shakeScreen(bool s, bool c)
{
	shake += (135 + (rand() % 91));
	shakeS = (c) ? (shakeS + (2 * s) - 1) : 2;
	
	shakeX = shakeS * cos(Radians(shake));
	shakeY = shakeS * sin(Radians(shake));
}

void drawDebug(bool show)
{
	if (show)
	{
		string debug;
		debug = "Pos: " + to_string(pMapX) + ", " + to_string(pMapY) + "\nTile: " + to_string((char)levelMap[pMapX][pMapY]);
		for (int i = 0; i < MAXOBJECTS; i++)
		{
			debug += "\nBox" + to_string(i + 1) + ": " + to_string(objPos[0][i]) + ", " + to_string(objPos[1][i]);
			debug += "\nTile" + to_string(i + 1) + ": " + to_string(tilePos[0][i]) + ", " + to_string(tilePos[1][i]);
		}
		
		debug += "\npL: " + to_string(pAnimX) + ", " + to_string(pAnimY);
		debug += "\n" + to_string(canPull) + to_string(pulling) + to_string(pulledBox) + " " + to_string(uniqueDir);
		debug += "\n" + to_string(programTimer) + " " + to_string(lostTime);

		DrawString(0, 0, debug.c_str(), "Arial", 15, White);
	}
}