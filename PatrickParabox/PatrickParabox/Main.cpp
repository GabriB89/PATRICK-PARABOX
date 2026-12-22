// DEFINIZIONI //

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1

#include "immediate2d.h"
#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;
using Image = int;

// PROTOTIPI DI FUNZIONI //

void intro(bool instant);
void introPlus(short offset, bool instant);
void fadeIntro();

void loadingBar();

void transition(short i);
void fullTransition();

void loadLevel(short level);

void mainMenu();
void pAction();
short openMenu(short menu);
void drawButton(short x, short y, string button);
short checkInputButton();
void globalBSize(Image b);

void drawMap(short w, short h);

void drawObjects();
void drawBoxes(short w, short h);
void drawTiles();

void updateMap(bool update, short dir);

void createBox(short x, short y, short num);
void checkCollBox(bool &canMove);

void gameLobby();
void startGame();

void openOptions();

void drawPerimeterMap(short x, short y);
void drawMapObj(short map, short pSpawnX, short pSpawnY);

void gameLoop();

void playerActions(bool control, char input);
void pMovement(char movement);
void checkTile();
bool checkColl();

void drawPlayer(char in);
void playerEyes(char in);

void UIinputReq(string button, string txt, short border);

void drawDebug(bool show);

// VARIABILI GLOBALI //

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;

const short lobbyX = 11, lobbyY = 9;
short prevMapSzX = lobbyX, prevMapSzY = lobbyY;

short colFade = 255;
short frameRate = 30;
short frameTime = floor(1000 / frameRate);

short bW, bH;

short pLx = floor(lobbyX / 2), pLy = floor(lobbyY / 2), tileSz = 80, pFrame = 0;
short movX = 0, movY = 0;
short pMapX = pLx, pMapY = pLy;
short movSpeed = 8;
short dir = -1;
short pOffX = 0, pOffY = 0;
short lBoxes = 0;

bool buffer = false, pMoving = false, bMoving = false, control = false, gameStart = false;

short menu = 0;
short records[10] = { 0 };
short border = IMM2D_HEIGHT;
short trSize = IMM2D_HEIGHT;

short pHue = 324, pSat = 100, pBright = 75;

Color

c1 = MakeColor(223, 248, 206),
c2 = MakeColor(134, 192, 108),
c3 = MakeColor(49, 105, 80),
c4 = MakeColor(7, 24, 34),

cAnim = MakeColor(colFade, colFade, colFade),

pColor = MakeColorHSB(pHue, pSat, pBright),
pColor2 = MakeColorHSB(pHue, pSat, (pBright - 50));


// MAPPE (MATRICI) //

float objPos[2][1] = { -99 };
char levelMap[20][20] = { 0 };

void run()
{
	srand(time(NULL));

	/*intro(false);
	fadeIntro();
	loadingBar();*/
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
		rot -= 4;

		Wait(frameTime * !(inst) * 0.5);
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
		y -= 4;
		Wait(frameTime * !(inst) * 0.5);
	}

	x = -40;
	y = 0;

	while (x <= 40)
	{
		DrawCircle(x + offX + ScrCenterX, y + ScrCenterY, 5, cAnim);
		x += 4;
		Wait(frameTime * !(inst) * 0.5);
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

void loadingBar()
{
	const short M = 3;
	string tips[M] = { 0 };

	short n = rand() % M;

	DrawString(ScrCenterX, ScrCenterY, tips[n].c_str(), "Courier", 40, White, true);
	Wait(2000);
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
	drawPerimeterMap(lobbyX, lobbyY);
	drawMapObj(0, pLx, pLy);
	gameLoop();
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

	pLx = 0;
	pLy = 0;

	switch (map)
	{
	case 0:

		levelMap[(lobbyX / 2)][(lobbyY / 2)] = '0';
		levelMap[2][1] = 'L';
		levelMap[lobbyX - 3][1] = 'C';
		levelMap[lobbyX / 2][1] = 'S';

		break;

	case 1:

		createBox(4, 4, 1);
		createBox(5, 4, 2);
	}
}

void createBox(short x, short y, short n)
{
	lBoxes++;
	levelMap[x - 1][y - 1] = (char)(96 + n);

	objPos[0][n - 1] = x;
	objPos[1][n - 1] = y;
}

void gameLoop()
{
	while (!gameStart)
	{
		char Input = LastKey();
		pFrame += pMoving;
		playerActions(control, Input);


		Wait(frameTime);
		Clear(c4);
	}

	startGame();
}

void playerActions(bool c, char in)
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

		if (pFrame < movSpeed && pMoving)
		{	
			pLx += (tileSz * movX) / movSpeed;
			pLy += (tileSz * movY) / movSpeed;

			objPos[0][0] += bMoving * movX * (1.0 / movSpeed);
			objPos[1][0] += bMoving * movY * (1.0 / movSpeed);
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

	drawPlayer(in);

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

void updateMap(bool upd, short dir)
{
	if (upd)
	{
		short boxX = objPos[0][0];
		short boxY = objPos[1][0];

		short updX = cos(Radians(dir));
		short updY = sin(Radians(dir));

		levelMap[boxX][boxY] = ' ';
		levelMap[boxX + updX][boxY + updY] = 'a';

		objPos[0][boxX] += updX;
		objPos[1][boxY] += updY;
	}
}

void drawPlayer(char dir)
{
	DrawRectangle(ScrCenterX + pLx - (tileSz / 2) - pOffX, ScrCenterY + pLy - (tileSz / 2) - pOffY, tileSz, tileSz, pColor);
	playerEyes(dir);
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

			updateMap(bMoving, dir);
		}
	}

	checkTile();
}

bool checkColl()
{
	char nextTile = levelMap[pMapX + movX][pMapY + movY];
	bool canMove = true;

	short nextTileX = pMapX + movX;
	short nextTileY = pMapY + movY;

	short boxMapX = objPos[0][0], boxMapY = objPos[1][0];

	short box = ((short)nextTile) - 97;

		switch (nextTile)
		{
		case '1':

			canMove = false;
			break;

		default:

			if (nextTileX + 1 == boxMapX && nextTileY + 1 == boxMapY)
			{
				checkCollBox(canMove);
				break;
			}

			else
			{
				canMove = true;
				break;
			}
		}

	return canMove;
}

void checkCollBox(bool &canMove)
{
	canMove = (levelMap[pMapX + (2 * movX)][pMapY + (2 * movY)] == '1') ? false : true;
	bMoving = canMove;
}

void playerEyes(char in)
{
	short offx = 6 * cos(Radians(dir));
	short offy = 6 * sin(Radians(dir));

	if (dir < 0)
	{
		offx = 0;
		offy = 0;
	}

	DrawCircle(ScrCenterX + pLx - pOffX + offx - 22, ScrCenterY + pLy - pOffY + offy, 8, pColor2);
	DrawCircle(ScrCenterX + pLx - pOffX + offx + 22, ScrCenterY + pLy - pOffY + offy, 8, pColor2);
}

void checkTile()
{
	if (levelMap[pMapX][pMapY] == 'L')
	{
		UIinputReq("E", "Open Leaderboards", 200);
	}

	else if (levelMap[pMapX][pMapY] == 'C')
	{
		UIinputReq("E", "Open Credits", 200);
	}

	else if (levelMap[pMapX][pMapY] == 'S')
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
	if (levelMap[pMapX][pMapY] == 'L')
	{
		menu = openMenu(1);
	}

	else if (levelMap[pMapX][pMapY] == 'C')
	{
		menu = openMenu(2);
	}

	else if (levelMap[pMapX][pMapY] == 'S')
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
	loadLevel(1);

	while (true)
	{
		char Input = LastKey();
		pFrame += pMoving;

		drawMap(7, 7);
		playerActions(control, Input);

		drawDebug(true);

		Wait(frameTime);
		Clear(c4);
	}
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

void openOptions()
{

}

void loadLevel(short l)
{
	switch (l)
	{
	case 1:

		drawPerimeterMap(7, 7);
		drawMapObj(1, 1, 1);
		break;
	}
}

void drawMap(short w, short h)
{
	pOffX = tileSz * w / 2.0;
	pOffY = tileSz * h / 2.0;

	DrawRectangle(ScrCenterX - pOffX, ScrCenterY - pOffY, tileSz * w, tileSz, c2);
	DrawRectangle(ScrCenterX - pOffX, ScrCenterY + pOffY - tileSz, tileSz * w, tileSz, c2);
	DrawRectangle(ScrCenterX - pOffX, ScrCenterY - pOffY, tileSz, tileSz * h, c2);
	DrawRectangle(ScrCenterX + pOffX - tileSz, ScrCenterY - pOffY, tileSz, tileSz * h, c2);

	pOffY -= (1.5 * tileSz);
	pOffX -= (1.5 * tileSz);

	drawBoxes(w, h);
	//drawTiles();
}

void drawBoxes(short w, short h)
{
	//int i = 0;
	for (int i = 0; i < lBoxes; i++)
	{
		DrawRectangle(ScrCenterX - (tileSz * w / 2.0) + (tileSz * objPos[i][0]) - (tileSz), ScrCenterY - (tileSz * h / 2.0) + (tileSz * objPos[i][1]) - (tileSz), tileSz, tileSz, Yellow);
	}
}

void drawTiles()
{

}

void drawDebug(bool show)
{
	if (show)
	{
		string coords;
		coords = "Pos: " + to_string(pMapX) + ", " + to_string(pMapY) + "\nTile: " + to_string((char)levelMap[pMapX][pMapY]);
		coords += "\nBox: " + to_string(objPos[0][0]) + ", " + to_string(objPos[1][0]);
		DrawString(0, 0, coords.c_str(), "Arial", 30, c1);
	}
}
