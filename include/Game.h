#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <cmath>

#define GRIDSIZE 30
#define LVL1_WIDTH 9
#define LVL1_HEIGHT 9
#define LVL1_NUM 10
#define LVL2_WIDTH 16
#define LVL2_HEIGHT 16
#define LVL2_NUM 40
#define LVL3_WIDTH 30
#define LVL3_HEIGHT 16
#define LVL3_NUM 99

enum GRIDSTATE
{
    ncNULL,    // 空地
    ncUNDOWN,  // 未打开
    ncMINE,    // 地雷
    ncONE,     // 数字1
    ncTWO,     // 数字2
    ncTHREE,   // 数字3
    ncFOUR,    // 数字4
    ncFIVE,    // 数字5
    ncSIX,     // 数字6
    ncSEVEN,   // 数字7
    ncEIGHT,   // 数字8
    ncFLAG,    // 标记
    ncQ,       // 问号
    ncX,       // 备用
    ncBOMBING, // 爆炸的雷
    ncUNFOUND  // 未检测出来的雷
};

enum GAMEOVERSTATE
{
    ncNo = 0,
    ncWIN = 1,
    ncLOSE = 2
};

using namespace sf;

class MINE
{
public:
    int mState;
    int mStateBackUp;
    bool isPress;
    bool isPressBackUp;
};

class Game
{
public:
    sf::RenderWindow window;

    Game();
    ~Game();

    bool isGameOver, isGameQuit;
    bool mouseDlbClkReady, RL_ClkJudge_flag;
    int stageWidth, stageHeight, mMineNum, mFlagCalc, mouse_RL_ClkReady;
    int gamelvl, mTime;
    MINE mGameData[LVL3_HEIGHT][LVL3_WIDTH];
    bool isGameBegin, isMineSetBegin;
    int gameOverState;
    sf::Vector2i mCornPoint;
    Vector2i P1, P2, RL_Point;
    int gridSize;

    sf::Clock gameClock, mouseClickTimer;

    void Run();
    void Initial();
    void IniData();
    void MineSet(int Py, int Px);

    void Input();
    void RButtonDown(Vector2i mPoint);
    void LButtonDown(Vector2i mPoint);
    void LButtonDblClk(Vector2i mPoint);
    void RL_ButtonDown(Vector2i mPoint);
    void NullClick(int j, int i);

    void Logic();
    void RL_ClkJudge();
    void isWin();
    void unCover();
    void undownOpen();

    void Draw();
    void DrawGrid();
    void DrawHelp();
    void DrawScore();
    void DrawTimer();
    void DrawGameEnd();
};