#include "Game.h"

namespace
{
    constexpr float WINDOW_W = 900.f;
    constexpr float WINDOW_H = 700.f;
    constexpr float BTN_Y = 38.f;
    constexpr float BTN_W = 110.f;
    constexpr float BTN_H = 28.f;
    constexpr float BTN_X1 = 210.f;
    constexpr float BTN_X2 = BTN_X1 + 130.f;
    constexpr float BTN_X3 = BTN_X2 + 130.f;
    constexpr float ACT_BTN_Y = 38.f;
    constexpr float ACT_BTN_W = 110.f;
    constexpr float ACT_BTN_H = 28.f;
    constexpr float ACT_RESTART_X = 640.f;
    constexpr float ACT_QUIT_X = 770.f;

    bool PointInRect(const sf::Vector2i &p, float x, float y, float w, float h)
    {
        return p.x >= x && p.x <= (x + w) && p.y >= y && p.y <= (y + h);
    }

    int HitDifficultyButton(const sf::Vector2i &p)
    {
        if (PointInRect(p, BTN_X1, BTN_Y, BTN_W, BTN_H))
            return 1;
        if (PointInRect(p, BTN_X2, BTN_Y, BTN_W, BTN_H))
            return 2;
        if (PointInRect(p, BTN_X3, BTN_Y, BTN_W, BTN_H))
            return 3;
        return 0;
    }

    int HitActionButton(const sf::Vector2i &p)
    {
        if (PointInRect(p, ACT_RESTART_X, ACT_BTN_Y, ACT_BTN_W, ACT_BTN_H))
            return 1;
        if (PointInRect(p, ACT_QUIT_X, ACT_BTN_Y, ACT_BTN_W, ACT_BTN_H))
            return 2;
        return 0;
    }

    bool LoadUiFont(sf::Font &font)
    {
        // Windows 常见中文字体，按顺序尝试。
        return font.openFromFile("C:/Windows/Fonts/msyh.ttc") ||
               font.openFromFile("C:/Windows/Fonts/simhei.ttf") ||
               font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }
}

Game::Game()
    : isGameOver(false),
      isGameQuit(false),
      mouseDlbClkReady(false),
      RL_ClkJudge_flag(false),
      stageWidth(LVL2_WIDTH),
      stageHeight(LVL2_HEIGHT),
      mMineNum(LVL2_NUM),
      mFlagCalc(0),
      mouse_RL_ClkReady(0),
      gamelvl(2),
      mTime(0),
      isGameBegin(false),
      isMineSetBegin(false),
      gameOverState(ncNo),
      mCornPoint(0, 0),
      P1(0, 0),
      P2(0, 0),
      RL_Point(0, 0),
      gridSize(GRIDSIZE)
{
    const unsigned int style = sf::Style::Titlebar | sf::Style::Close;
    window.create(sf::VideoMode({static_cast<unsigned int>(WINDOW_W), static_cast<unsigned int>(WINDOW_H)}), L"MineSweeper", style);
    window.setFramerateLimit(60);
}

Game::~Game()
{
}

void Game::Initial()
{
    switch (gamelvl)
    {
    case 1:
        stageWidth = LVL1_WIDTH;
        stageHeight = LVL1_HEIGHT;
        mMineNum = LVL1_NUM;
        gridSize = static_cast<int>(GRIDSIZE * LVL2_WIDTH / LVL1_WIDTH);
        break;
    case 2:
        stageWidth = LVL2_WIDTH;
        stageHeight = LVL2_HEIGHT;
        mMineNum = LVL2_NUM;
        gridSize = GRIDSIZE;
        break;
    case 3:
        stageWidth = LVL3_WIDTH;
        stageHeight = LVL3_HEIGHT;
        mMineNum = LVL3_NUM;
        gridSize = GRIDSIZE;
        break;
    default:
        gamelvl = 2;
        stageWidth = LVL2_WIDTH;
        stageHeight = LVL2_HEIGHT;
        mMineNum = LVL2_NUM;
        gridSize = GRIDSIZE;
        break;
    }

    isGameOver = false;
    gameOverState = ncNo;
    mFlagCalc = 0;
    isGameBegin = false;
    isMineSetBegin = false;
    mTime = 0;
    mouseDlbClkReady = false;
    mouse_RL_ClkReady = 0;
    RL_ClkJudge_flag = false;

    mCornPoint.x = static_cast<int>((WINDOW_W - stageWidth * gridSize) / 2.f);
    mCornPoint.y = static_cast<int>((WINDOW_H - stageHeight * gridSize) / 2.f + 25.f);

    IniData();
    gameClock.restart();
    mouseClickTimer.restart();
}

void Game::IniData()
{
    for (int j = 0; j < stageHeight; j++)
    {
        for (int i = 0; i < stageWidth; i++)
        {
            mGameData[j][i].mState = ncUNDOWN;
            mGameData[j][i].mStateBackUp = ncUNDOWN;
            mGameData[j][i].isPress = false;
            mGameData[j][i].isPressBackUp = false;
        }
    }
}

void Game::MineSet(int Py, int Px)
{
    int mCount = 0;

    srand(static_cast<unsigned int>(time(nullptr)));

    while (mCount != mMineNum)
    {
        int k = rand() % stageHeight;
        int l = rand() % stageWidth;

        if (k >= Py - 1 && k <= Py + 1 && l >= Px - 1 && l <= Px + 1)
        {
            continue;
        }

        if (mGameData[k][l].mState == ncUNDOWN)
        {
            mGameData[k][l].mState = ncMINE;
            mGameData[k][l].mStateBackUp = ncMINE;
            mCount++;
        }
    }

    for (int i = 0; i < stageHeight; i++)
    {
        for (int j = 0; j < stageWidth; j++)
        {
            if (mGameData[i][j].mStateBackUp == ncMINE)
            {
                continue;
            }

            int around = 0;
            for (int k = i - 1; k <= i + 1; k++)
            {
                for (int l = j - 1; l <= j + 1; l++)
                {
                    if (k >= 0 && k < stageHeight && l >= 0 && l < stageWidth)
                    {
                        if (mGameData[k][l].mStateBackUp == ncMINE)
                        {
                            around++;
                        }
                    }
                }
            }

            mGameData[i][j].mStateBackUp = (around == 0) ? ncNULL : (ncONE + around - 1);
            if (mGameData[i][j].mState != ncFLAG)
            {
                mGameData[i][j].mState = mGameData[i][j].mStateBackUp;
            }
        }
    }
}

void Game::Input()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
            isGameQuit = true;
            return;
        }

        if (const auto *key = event->getIf<sf::Event::KeyReleased>())
        {
            if (key->scancode == sf::Keyboard::Scancode::Escape)
            {
                window.close();
                isGameQuit = true;
                return;
            }
            if (key->scancode == sf::Keyboard::Scancode::R)
            {
                Initial();
            }
        }

        if (const auto *mouse = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mouse->button == sf::Mouse::Button::Left)
            {
                Vector2i current(mouse->position.x, mouse->position.y);

                int action = HitActionButton(current);
                if (action == 1)
                {
                    Initial();
                    continue;
                }
                if (action == 2)
                {
                    window.close();
                    isGameQuit = true;
                    return;
                }

                int nextLevel = HitDifficultyButton(current);
                if (nextLevel > 0)
                {
                    if (gamelvl != nextLevel)
                    {
                        gamelvl = nextLevel;
                    }
                    Initial();
                    continue;
                }
            }

            if (gameOverState != ncNo && mouse->button == sf::Mouse::Button::Left)
            {
                Initial();
                continue;
            }

            if (mouse->button == sf::Mouse::Button::Right)
            {
                if (gameOverState == ncNo)
                {
                    Vector2i current(mouse->position.x, mouse->position.y);
                    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
                    {
                        RL_ButtonDown(current);
                    }
                    else
                    {
                        RButtonDown(current);
                    }
                }
                continue;
            }

            if (mouse->button == sf::Mouse::Button::Middle && gameOverState == ncNo)
            {
                RL_ButtonDown(Vector2i(mouse->position.x, mouse->position.y));
                continue;
            }

            if (mouse->button == sf::Mouse::Button::Left && gameOverState == ncNo)
            {
                Vector2i current(mouse->position.x, mouse->position.y);

                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
                {
                    RL_ButtonDown(current);
                    mouseDlbClkReady = false;
                    mouseClickTimer.restart();
                    continue;
                }

                int elapsed = mouseClickTimer.getElapsedTime().asMilliseconds();

                if (mouseDlbClkReady && elapsed > 80 && elapsed < 360)
                {
                    int dx = std::abs(current.x - P2.x);
                    int dy = std::abs(current.y - P2.y);
                    if (dx <= gridSize / 2 && dy <= gridSize / 2)
                    {
                        LButtonDblClk(P2);
                        mouseDlbClkReady = false;
                        mouseClickTimer.restart();
                        continue;
                    }
                }

                P2 = current;
                LButtonDown(P2);
                mouseDlbClkReady = true;
                mouseClickTimer.restart();
            }
        }
    }
}

void Game::RButtonDown(Vector2i mPoint)
{
    int i = (mPoint.x - mCornPoint.x) / gridSize;
    int j = (mPoint.y - mCornPoint.y) / gridSize;

    if (i < 0 || i >= stageWidth || j < 0 || j >= stageHeight)
    {
        return;
    }

    if (!isGameBegin)
    {
        isGameBegin = true;
        gameClock.restart();
    }

    if (!mGameData[j][i].isPress)
    {
        mGameData[j][i].isPress = true;
        mGameData[j][i].mState = ncFLAG;
        mFlagCalc++;
    }
    else if (mGameData[j][i].mState == ncFLAG)
    {
        mGameData[j][i].mState = ncQ;
        mFlagCalc--;
    }
    else if (mGameData[j][i].mState == ncQ)
    {
        mGameData[j][i].isPress = false;
        mGameData[j][i].mState = mGameData[j][i].mStateBackUp;
    }
}

void Game::LButtonDown(Vector2i mPoint)
{
    int i = (mPoint.x - mCornPoint.x) / gridSize;
    int j = (mPoint.y - mCornPoint.y) / gridSize;

    if (i < 0 || i >= stageWidth || j < 0 || j >= stageHeight)
    {
        return;
    }

    if (!isGameBegin)
    {
        isGameBegin = true;
        gameClock.restart();
    }

    if (!isMineSetBegin)
    {
        isMineSetBegin = true;
        MineSet(j, i);
    }

    if (mGameData[j][i].mState == ncFLAG || mGameData[j][i].isPress)
    {
        return;
    }

    mGameData[j][i].isPress = true;

    if (mGameData[j][i].mState == ncMINE)
    {
        gameOverState = ncLOSE;
        isGameBegin = false;
        mGameData[j][i].mState = ncBOMBING;
        unCover();
        return;
    }

    if (mGameData[j][i].mState == ncNULL)
    {
        NullClick(j, i);
    }
}

void Game::LButtonDblClk(Vector2i mPoint)
{
    int i = (mPoint.x - mCornPoint.x) / gridSize;
    int j = (mPoint.y - mCornPoint.y) / gridSize;

    if (i < 0 || i >= stageWidth || j < 0 || j >= stageHeight)
    {
        return;
    }

    if (!mGameData[j][i].isPress)
    {
        return;
    }

    int numState = mGameData[j][i].mState;
    if (numState < ncONE || numState > ncEIGHT)
    {
        return;
    }

    int needFlags = numState - ncONE + 1;
    int flagCount = 0;

    for (int y = j - 1; y <= j + 1; y++)
    {
        for (int x = i - 1; x <= i + 1; x++)
        {
            if (y >= 0 && y < stageHeight && x >= 0 && x < stageWidth)
            {
                if (mGameData[y][x].mState == ncFLAG)
                {
                    flagCount++;
                }
            }
        }
    }

    if (flagCount != needFlags)
    {
        return;
    }

    for (int y = j - 1; y <= j + 1; y++)
    {
        for (int x = i - 1; x <= i + 1; x++)
        {
            if (y >= 0 && y < stageHeight && x >= 0 && x < stageWidth)
            {
                if (!mGameData[y][x].isPress && mGameData[y][x].mState != ncFLAG)
                {
                    mGameData[y][x].isPress = true;

                    if (mGameData[y][x].mState == ncMINE)
                    {
                        gameOverState = ncLOSE;
                        isGameBegin = false;
                        mGameData[y][x].mState = ncBOMBING;
                        unCover();
                        return;
                    }

                    if (mGameData[y][x].mState == ncNULL)
                    {
                        NullClick(y, x);
                    }
                }
            }
        }
    }
}

void Game::RL_ButtonDown(Vector2i mPoint)
{
    RL_Point = mPoint;
    RL_ClkJudge_flag = true;
    // Simultaneous left+right click behaves like chord open around number.
    LButtonDblClk(mPoint);
}

void Game::NullClick(int j, int i)
{
    for (int y = j - 1; y <= j + 1; y++)
    {
        for (int x = i - 1; x <= i + 1; x++)
        {
            if (y >= 0 && y < stageHeight && x >= 0 && x < stageWidth)
            {
                if (!mGameData[y][x].isPress && mGameData[y][x].mState != ncFLAG)
                {
                    mGameData[y][x].isPress = true;
                    if (mGameData[y][x].mState == ncNULL)
                    {
                        NullClick(y, x);
                    }
                }
            }
        }
    }
}

void Game::Logic()
{
    if (RL_ClkJudge_flag)
    {
        RL_ClkJudge();
    }
    isWin();
}

void Game::RL_ClkJudge()
{
    RL_ClkJudge_flag = false;
}

void Game::isWin()
{
    if (gameOverState == ncLOSE)
    {
        return;
    }

    for (int i = 0; i < stageWidth; i++)
    {
        for (int j = 0; j < stageHeight; j++)
        {
            if (mGameData[j][i].mStateBackUp != ncMINE)
            {
                if (!mGameData[j][i].isPress || mGameData[j][i].mState == ncFLAG || mGameData[j][i].mState == ncX)
                {
                    return;
                }
            }
        }
    }

    isGameBegin = false;
    mFlagCalc = mMineNum;
    undownOpen();
    gameOverState = ncWIN;
}

void Game::undownOpen()
{
    for (int j = 0; j < stageHeight; j++)
    {
        for (int i = 0; i < stageWidth; i++)
        {
            if (!mGameData[j][i].isPress)
            {
                mGameData[j][i].isPress = true;
                if (mGameData[j][i].mState == ncMINE)
                {
                    mGameData[j][i].mState = ncFLAG;
                }
            }
        }
    }
}

void Game::unCover()
{
    for (int j = 0; j < stageHeight; j++)
    {
        for (int i = 0; i < stageWidth; i++)
        {
            if (mGameData[j][i].mState == ncFLAG && mGameData[j][i].mStateBackUp != ncMINE)
            {
                mGameData[j][i].isPress = true;
                mGameData[j][i].mState = ncX;
                continue;
            }

            if (!mGameData[j][i].isPress && mGameData[j][i].mStateBackUp == ncMINE)
            {
                mGameData[j][i].isPress = true;
                mGameData[j][i].mState = ncUNFOUND;
            }
        }
    }
}

void Game::Draw()
{
    window.clear(sf::Color(245, 245, 245));
    DrawHelp();
    DrawGrid();
    DrawScore();
    DrawTimer();
    DrawGameEnd();
    window.display();
}

void Game::DrawHelp()
{
    sf::RectangleShape topBar({WINDOW_W, 70.f});
    topBar.setPosition({0.f, 0.f});
    topBar.setFillColor(sf::Color(230, 233, 240));
    window.draw(topBar);

    static sf::Font font;
    static bool loaded = LoadUiFont(font);
    if (!loaded)
    {
        return;
    }

    sf::Text title(font, "MineSweeper  |  Left: Open  Right: Flag  L+R/Middle: Chord", 20);
    title.setFillColor(sf::Color(30, 30, 30));
    title.setPosition({18.f, 14.f});
    window.draw(title);

    std::string diff = "Difficulty: ";
    if (gamelvl == 1)
        diff += "Easy";
    else if (gamelvl == 2)
        diff += "Normal";
    else
        diff += "Hard";

    sf::Text d(font, diff, 18);
    d.setFillColor(sf::Color(20, 20, 20));
    d.setPosition({18.f, 42.f});
    window.draw(d);

    struct BtnInfo
    {
        float x;
        const char *label;
        int level;
    };

    const BtnInfo btns[3] = {
        {BTN_X1, "Easy", 1},
        {BTN_X2, "Normal", 2},
        {BTN_X3, "Hard", 3},
    };

    for (const auto &b : btns)
    {
        sf::RectangleShape rect({BTN_W, BTN_H});
        rect.setPosition({b.x, BTN_Y});
        rect.setOutlineThickness(1.5f);
        rect.setOutlineColor(sf::Color(60, 60, 60));
        rect.setFillColor(gamelvl == b.level ? sf::Color(160, 200, 255) : sf::Color(250, 250, 250));
        window.draw(rect);

        sf::Text label(font, b.label, 17);
        label.setFillColor(sf::Color(25, 25, 25));
        label.setPosition({b.x + 28.f, BTN_Y + 4.f});
        window.draw(label);
    }

    struct ActBtn
    {
        float x;
        const char *label;
        sf::Color color;
    };

    const ActBtn actions[2] = {
        {ACT_RESTART_X, "Restart", sf::Color(220, 245, 220)},
        {ACT_QUIT_X, "Quit", sf::Color(245, 220, 220)},
    };

    for (const auto &a : actions)
    {
        sf::RectangleShape rect({ACT_BTN_W, ACT_BTN_H});
        rect.setPosition({a.x, ACT_BTN_Y});
        rect.setOutlineThickness(1.5f);
        rect.setOutlineColor(sf::Color(60, 60, 60));
        rect.setFillColor(a.color);
        window.draw(rect);

        sf::Text label(font, a.label, 17);
        label.setFillColor(sf::Color(25, 25, 25));
        label.setPosition({a.x + 18.f, ACT_BTN_Y + 4.f});
        window.draw(label);
    }
}

void Game::DrawGrid()
{
    for (int j = 0; j < stageHeight; j++)
    {
        for (int i = 0; i < stageWidth; i++)
        {
            float x = static_cast<float>(mCornPoint.x + i * gridSize);
            float y = static_cast<float>(mCornPoint.y + j * gridSize);

            sf::RectangleShape cell({static_cast<float>(gridSize - 1), static_cast<float>(gridSize - 1)});
            cell.setPosition({x, y});
            cell.setOutlineThickness(1.f);
            cell.setOutlineColor(sf::Color(140, 140, 140));
            cell.setFillColor(mGameData[j][i].isPress ? sf::Color(210, 210, 210) : sf::Color(165, 165, 165));
            window.draw(cell);

            if (!mGameData[j][i].isPress)
            {
                continue;
            }

            int state = mGameData[j][i].mState;
            if (state == ncMINE || state == ncBOMBING || state == ncUNFOUND)
            {
                sf::CircleShape mine(static_cast<float>(gridSize) * 0.22f);
                mine.setPosition({x + static_cast<float>(gridSize) * 0.28f, y + static_cast<float>(gridSize) * 0.28f});
                mine.setFillColor(state == ncBOMBING ? sf::Color::Red : sf::Color::Black);
                window.draw(mine);
            }
            else if (state == ncFLAG)
            {
                sf::ConvexShape flag(3);
                flag.setPoint(0, {0.f, 0.f});
                flag.setPoint(1, {static_cast<float>(gridSize) * 0.42f, static_cast<float>(gridSize) * 0.2f});
                flag.setPoint(2, {0.f, static_cast<float>(gridSize) * 0.4f});
                flag.setPosition({x + static_cast<float>(gridSize) * 0.35f, y + static_cast<float>(gridSize) * 0.26f});
                flag.setFillColor(sf::Color(220, 20, 60));
                window.draw(flag);
            }
            else if (state >= ncONE && state <= ncEIGHT)
            {
                static sf::Font font;
                static bool loaded = LoadUiFont(font);
                if (loaded)
                {
                    int num = state - ncONE + 1;
                    sf::Text n(font, std::to_string(num), static_cast<unsigned int>(gridSize * 0.62f));
                    n.setFillColor(num <= 2 ? sf::Color(50, 90, 220) : sf::Color(190, 30, 30));
                    n.setPosition({x + static_cast<float>(gridSize) * 0.24f, y + static_cast<float>(gridSize) * 0.05f});
                    window.draw(n);
                }
            }
        }
    }
}

void Game::DrawScore()
{
    static sf::Font font;
    static bool loaded = LoadUiFont(font);
    if (!loaded)
    {
        return;
    }

    int remainMines = mMineNum - mFlagCalc;
    if (remainMines < 0)
    {
        remainMines = 0;
    }

    sf::Text score(font, "Mines left: " + std::to_string(remainMines), 20);
    score.setFillColor(sf::Color(20, 20, 20));
    score.setPosition({620.f, 18.f});
    window.draw(score);
}

void Game::DrawTimer()
{
    static sf::Font font;
    static bool loaded = LoadUiFont(font);
    if (!loaded)
    {
        return;
    }

    if (isGameBegin)
    {
        mTime = static_cast<int>(gameClock.getElapsedTime().asSeconds());
    }
    if (mTime > 999)
    {
        mTime = 999;
    }

    sf::Text t(font, "Time: " + std::to_string(mTime) + "s", 20);
    t.setFillColor(sf::Color(20, 20, 20));
    t.setPosition({760.f, 18.f});
    window.draw(t);
}

void Game::DrawGameEnd()
{
    if (gameOverState == ncNo)
    {
        return;
    }

    sf::RectangleShape mask({WINDOW_W, WINDOW_H});
    mask.setPosition({0.f, 0.f});
    mask.setFillColor(gameOverState == ncWIN ? sf::Color(200, 255, 200, 120) : sf::Color(255, 200, 200, 130));
    window.draw(mask);

    static sf::Font font;
    static bool loaded = LoadUiFont(font);
    if (!loaded)
    {
        return;
    }

    std::string msg = (gameOverState == ncWIN) ? "You Win! Click left button to restart" : "Boom! Click left button to restart";
    sf::Text end(font, msg, 34);
    end.setFillColor(sf::Color(30, 30, 30));
    end.setPosition({180.f, 300.f});
    window.draw(end);
}

void Game::Run()
{
    Initial();
    while (window.isOpen() && !isGameQuit)
    {
        Input();
        Logic();
        Draw();
    }
}
