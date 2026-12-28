// DEFINIZIONI//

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

// Startup:

void intro(bool instant);
void introPlus(short offset, bool instant);
void fadeIntro();
void loadingBar();
void transition(short i);
void fullTransition();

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

void pAction();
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

void drawPlayer(char in);
void playerEyes(char in, short x, short y);

void drawDebug(bool show);

// Boxes:

void drawBoxes(short w, short h);
void createBox(short x, short y);
void drawTiles(short w, short h);

void drawBoxDots(short x, short y, short i);

bool checkBoxColl();
bool canBoxMove();

// Lobby:

void gameLobby();
void startGame();

void openOptions();

// UI:

void UIinputReq(string button, string txt, short border);
void drawUI(short progress, short tot);



// VARIABILI GLOBALI //

// Per lo schermo:

const int ScrCenterX = IMM2D_WIDTH / 2;
const int ScrCenterY = IMM2D_HEIGHT / 2;

const short lobbyX = 9, lobbyY = 9;
short prevMapSzX = lobbyX, prevMapSzY = lobbyY;

// Intro:

short colFade = 255;
short frameRate = 30;
short frameTime = floor(1000 / frameRate);

short bW, bH;

// Movimenti Player:

short pLx = floor(lobbyX / 2), pLy = floor(lobbyY / 2), tileSz = 80, pFrame = 0;
short movX = 0, movY = 0;
short pMapX = pLx, pMapY = pLy;
short movSpeed = 8;
short dir = -1;

int eyeFrame = 0;

short pOffX = 0, pOffY = 0;
short lBoxes = 0;

// Boxes:

bool bMoving = false;
short box = -1;

// UI:

short progress = 0;

bool buffer = false, pMoving = false, control = false, gameStart = false;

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

// Costanti:

const short MAXEL = 8;

// MAPPE (MATRICI) //

float objPos[2][MAXEL] = { 0 };
char levelMap[20][20] = { 0 };
short tilePos[2][MAXEL] = { 0 };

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
	drawMapObj(0, floor(lobbyX / 2), floor(lobbyY / 2));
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

	pLx = 80 * (pMapX - 1);
	pLy = 80 * (pMapY - 1);

	objPos[0][MAXEL - 1] = pLx / (10.0 * movSpeed);
	objPos[1][MAXEL - 1] = pLy / (10.0 * movSpeed);

	lBoxes = 0;

	switch (map)
	{
	case 0:

		addTile(2, 1, 1, 1, 'L');
		addTile(lobbyX - 3, 1, 1, 1, 'C');
		addTile(lobbyX / 2, 1, 1, 1, 'S');

		pLx = 0;
		pLy = 0;

		break;

	case 1:
		
		addTile(4, 4, 1, 1, '1');
		addTile(2, 1, 1, 1, 'a');
		addTile(1, 1, 1, 1, 'h');

		createBox(4, 1);

		break;

	case 2:

		addTile(3, 1, 5, 1, '1');
		addTile(9, 7, 1, 1, 'a');
		addTile(1, 7, 1, 1, 'b');

		createBox(3, 3);
		createBox(7, 3);

		break;
	}
}

void addTile(short x, short y, short w, short h, char tile)
{
	for (short i = x; i < (x + w); i++)
	{
		for (short j = y; j < (y + h); j++)
		{
			levelMap[i][j] = tile;
		}
	}

	short tmp = tile - 96;

	if (tmp > 0 && tmp < (MAXEL + 1))
	{
		tilePos[0][tmp - 1] = x;
		tilePos[1][tmp - 1] = y;
	}
}

void createBox(short x, short y)
{
	lBoxes++;

	objPos[0][lBoxes - 1] = (x + 1);
	objPos[1][lBoxes - 1] = (y + 1);
}

void gameLoop()
{
	while (!gameStart)
	{
		char Input = LastKey();
		pFrame += pMoving;
		eyeFrame++;

		playerActions(control, Input);

		drawDebug(true);
		Wait(frameTime);
		Clear(c4);
	}

	startGame();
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
	bool move = (levelMap[tmpX][tmpY] == '1') ? false : true;
	bMoving = move;

	return move;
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

			objPos[0][box] += ((float)bMoving * movX / movSpeed);
			objPos[1][box] += ((float)bMoving * movY / movSpeed);

			objPos[0][MAXEL - 1] = pLx / (10.0 * movSpeed);
			objPos[1][MAXEL - 1] = pLy / (10.0 * movSpeed);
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

void drawPlayer(char dir)
{
	short x = ScrCenterX + pLx - (tileSz / 2) - pOffX;
	short y = ScrCenterY + pLy - (tileSz / 2) - pOffY;

	DrawRectangle(x, y, tileSz, tileSz, pColor);
	playerEyes(dir, x, y);
}

void playerEyes(char in, short x, short y)
{
	short offx = 6 * cos(Radians(dir));
	short offy = 6 * sin(Radians(dir));

	short eyeX = x + (tileSz / 2.0), eyeY = y + (tileSz / 2.0);
	short blinkWait = 70;

	if (dir < 0)
	{
		offx = 0;
		offy = 0;
	}

	if (eyeFrame > blinkWait)
	{
		DrawLine(eyeX + offx - 28, eyeY + offy, eyeX + offx - 16, eyeY + offy, 7, pColor2);
		DrawLine(eyeX + offx + 28, eyeY + offy, eyeX + offx + 16, eyeY + offy, 7, pColor2);

		if (eyeFrame > blinkWait + 7)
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
	short l = 1;
	short mW = 0, mH = 0;

	bool nextLvl = false;

	while (true)
	{
		nextLvl = false;
		short progress = 0;

		fullTransition();
		mapInfo(mW, mH, l);
		loadLevel(l, mW, mH);
		
		while (!nextLvl)
		{
			char Input = LastKey();

			pFrame += pMoving;
			eyeFrame++;

			drawMap(mW, mH);
			playerActions(control, Input);

			nextLvl = levelProgress(progress);
			drawUI(progress, lBoxes);
			drawDebug(true);

			if (nextLvl)
				Wait(1000);

			nextFrame();
		}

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
	Wait(frameTime);
	Clear(c4);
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

		mW = 9;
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

void drawUI(short p, short tot)
{
	string UI1 = to_string(p) + "/" + to_string(tot + 1);
	DrawString(ScrCenterX, 50, UI1.c_str(), "Courier", 50, White, true);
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

void loadLevel(short l, short mW, short mH)
{
	switch (l)
	{
	case 0:

		drawPerimeterMap(lobbyX, lobbyY);
		drawMapObj(0, floor(lobbyX / 2), floor(lobbyY / 2));
		break;

	case 1:

		drawPerimeterMap(7, 7);
		drawMapObj(1, 3, 3);
		break;

	case 2:

		drawPerimeterMap(mW, mH);
		drawMapObj(2, 5, 5);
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

		DrawRectangle(x, y, tileSz, tileSz, Yellow);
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
	for (int i = 1; i < (w - 1); i++)
	{
		for (int j = 1; j < (h - 1); j++)
		{
			switch (levelMap[i][j])
			{
			case '1':

				DrawRectangle(ScrCenterX - pOffX + (i * tileSz), ScrCenterY - pOffY + (j * tileSz), tileSz, tileSz, c2);
				break;
			
			case 'a':
			case 'b':
			case 'c':
			case 'd':
			case 'e':
			case 'f':
			case 'g':
			case 'h':

				short tmp = levelMap[i][j] - 96;
				string txt = to_string(tmp);

				bool tileSpecial = false;

				if (levelMap[i][j] == 'g')
				{
					txt = "???";
					tileSpecial = true;
				}

				else if (levelMap[i][j] == 'h')
				{
					txt = "°   °";
					tileSpecial = true;
				}

				else
					tileSpecial = false;
					
				DrawRectangle(ScrCenterX - pOffX + (i * tileSz), ScrCenterY - pOffY + (j * tileSz), tileSz, tileSz, 0U, White);
				DrawString(ScrCenterX - pOffX + (i * tileSz) + (0.5 * tileSz), ScrCenterY - pOffY + (j * tileSz) - (0.1 * tileSz) + (0.3 * tileSz * tileSpecial), txt.c_str(), "Courier", (0.8 * tileSz) * (0.5 + (0.5 * !tileSpecial)), White, true);
				break;
			}
		}
	}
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
			debug += "\nTile" + to_string(i + 1) + ": " + to_string(tilePos[0][i]) + ", " + to_string(tilePos[1][i]) + "\n";
		}

		
		debug += "\npL: " + to_string(pLx) + ", " + to_string(pLy);
		
		DrawString(0, 0, debug.c_str(), "Arial", 15, c1);
	}
}
