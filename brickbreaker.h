#ifndef BRICK_BREAKER_H
#define BRICK_BREAKER_H
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace sf;

// ===== GLOBAL CONSTANTS =====
int SCREEN_WIDTH = 800;
int SCREEN_HEIGHT = 600;

int STATE_MENU = 0;
int STATE_PLAYING = 1;
int STATE_PAUSED = 2;
int STATE_GAMEOVER = 3;

// ===== GLOBAL VARIABLES =====
double g_ball_x = 400.0;
double g_ball_y = 300.0;
double g_ball_vx = 200.0;
double g_ball_vy = -200.0;
double g_ball_radius = 8.0;

float g_paddle_x = 350.0f;
float g_paddle_y = 550.0f;
int g_paddle_width = 100;
int g_paddle_height = 20;
double g_paddle_speed = 300.0;

int g_score = 0;
int g_lives = 3;
int g_level = 1;

// ===== BRICK LEVEL DATA =====

// Level 1: full rectangle
int LEVEL_1[4][7] = {
    {1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1}
};

// Level 2: checker pattern
int LEVEL_2[4][7] = {
    {1,0,1,0,1,0,1},
    {0,1,0,1,0,1,0},
    {1,0,1,0,1,0,1},
    {0,1,0,1,0,1,0}
};

// Level 3: pyramid
int LEVEL_3[4][7] = {
    {0,0,0,1,0,0,0},
    {0,0,1,1,1,0,0},
    {0,1,1,1,1,1,0},
    {1,1,1,1,1,1,1}
};

// Level 4: edges only
int LEVEL_4[4][7] = {
    {1,1,1,1,1,1,1},
    {1,0,0,0,0,0,1},
    {1,0,0,0,0,0,1},
    {1,1,1,1,1,1,1}
};


// ===== UTILITY FUNCTIONS =====
int myAbs(int x) {
    if (x < 0) return -x;
    return x;
}

double myAbsDouble(double x) {
    if (x < 0.0) return -x;
    return x;
}

int myMin(int a, int b) {
    if (a < b) return a;
    return b;
}

double myMinDouble(double a, double b) {
    if (a < b) return a;
    return b;
}


void normalizeVelocity(double& dx, double& dy, double speed) {
    double len = sqrt(dx * dx + dy * dy);
    if (len > 0.0) {
        dx = (dx / len) * speed;
        dy = (dy / len) * speed;
    }
}

// ===== FILE I/O FUNCTIONS =====
int highscore() {
    ifstream inFile("highscore.txt");
    int hs = 0;
    if (inFile.is_open()) {
        inFile >> hs;
        inFile.close();
    }
    return hs;
}

void saveGameState(int score, int lives, int level, int state[4][7],
    float paddleX, float paddleY, float ballX, float ballY,
    double ballVX, double ballVY) {
    // Save high score
    int currentHighScore = highscore();
    if (score > currentHighScore) {
        ofstream outFile("highscore.txt");
        if (outFile.is_open()) {
            outFile << score;
            outFile.close();
        }
    }

    ofstream outFile("gamestate.txt");
    if (outFile.is_open()) {
        outFile << score << endl;
        outFile << lives << endl;
        outFile << level << endl;
        outFile.close();
    }


    ofstream posFile("positions.txt");
    if (posFile.is_open()) {
        posFile << paddleX << endl;
        posFile << paddleY << endl;
        posFile << ballX << endl;
        posFile << ballY << endl;
        posFile.close();
    }

    ofstream velFile("velocity.txt");
    if (velFile.is_open()) {
        velFile << ballVX << endl;
        velFile << ballVY << endl;
        velFile.close();
    }

    ofstream stateFile("state.txt");
    if (stateFile.is_open()) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 7; j++) {
                stateFile << state[i][j];
                if (j < 6) stateFile << " ";
            }
            stateFile << endl;
        }
        stateFile.close();
    }
}


bool loadGameState(int& score, int& lives, int& level, int state[4][7],
    float& paddleX, float& paddleY, float& ballX, float& ballY,
    double& ballVX, double& ballVY) {

    ifstream inFile("gamestate.txt");
    if (inFile.is_open()) {
        inFile >> score;
        inFile >> lives;
        inFile >> level;
        inFile.close();

        if (level < 1) level = 1;
        if (level > 4) level = 4;
        if (lives < 0) lives = 0;
        if (score < 0) score = 0;
    }
    else {
        return false;
    }

    ifstream posFile("positions.txt");
    if (posFile.is_open()) {
        posFile >> paddleX;
        posFile >> paddleY;
        posFile >> ballX;
        posFile >> ballY;
        posFile.close();
    }
    else {
        return false;
    }

    ifstream velFile("velocity.txt");
    if (velFile.is_open()) {
        velFile >> ballVX;
        velFile >> ballVY;
        velFile.close();
    }
    else {
        return false;
    }

    ifstream stateFile("state.txt");
    if (stateFile.is_open()) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 7; j++) {
                stateFile >> state[i][j];
            }
        }
        stateFile.close();
        return true;
    }

    return false;
}



// ===== BRICK FUNCTIONS =====
void loadLevel(int levelIndex, int arr[4][7], RectangleShape bricks[4][7],
    int BrickX1[4][7], int BrickY1[4][7], int BrickWidth, int Brickheight,
    int& bricksRemaining)
{
    bricksRemaining = 0;

    // Select the appropriate level data using a pointer
    int (*levelData)[7] = nullptr;

    if (levelIndex == 0) levelData = LEVEL_1;
    else if (levelIndex == 1) levelData = LEVEL_2;
    else if (levelIndex == 2) levelData = LEVEL_3;
    else levelData = LEVEL_4;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 7; j++) {
            arr[i][j] = levelData[i][j];

            bricks[i][j].setSize(Vector2f((float)BrickWidth, (float)Brickheight));
            bricks[i][j].setPosition(Vector2f((float)BrickX1[i][j], (float)BrickY1[i][j]));

            if (arr[i][j] == 1) {
                bricksRemaining++;

                if (levelIndex == 0) bricks[i][j].setFillColor(Color::Blue);
                else if (levelIndex == 1) bricks[i][j].setFillColor(Color::Yellow);
                else if (levelIndex == 2) bricks[i][j].setFillColor(Color::Magenta);
                else bricks[i][j].setFillColor(Color::Cyan);
            }
            else {
                bricks[i][j].setFillColor(Color::Transparent);
            }
        }
    }
}


// ===== COLLISION FUNCTIONS =====
void paddleAngle(int Ballx, int paddleWidth, int paddleX, double& dx, double& dy,
    double Ballspeed, double BallRadius)
{
    double maxAngle = 60.0;
    double centre = paddleX + (paddleWidth / 2.0);
    double hitpoint = Ballx - centre;
    double normalized = hitpoint / (paddleWidth / 2.0);
    if (normalized < -1.0) normalized = -1.0;
    if (normalized > 1.0) normalized = 1.0;
    double angle = normalized * maxAngle;
    double PI = 3.141592653589793;
    double radianAngle = angle * (PI / 180.0);

    double cosAngle = cos(radianAngle);
    double sinAngle = sin(radianAngle);

    dx = Ballspeed * sinAngle;
    dy = -myAbsDouble(Ballspeed * cosAngle);

    if (dy > 0.0) dy = -dy;

    normalizeVelocity(dx, dy, Ballspeed);
}

void BrickManagement(double& dx, double& dy, float Ballx, float Bally, float BallRadius,
    int states[4][7], int BrickX1[][7], int BrickX2[][7], int BrickY1[][7], int BrickY2[][7],
    int& score, double ballSpeed, int& bricksRemaining)
{
    int flipXcounts = 0;
    int flipYcounts = 0;
    double cornerThreshold = 3.0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 7; j++) {
            if (states[i][j] != 1) continue;

            bool overlapX = (Ballx + BallRadius >= BrickX1[i][j]) &&
                (Ballx - BallRadius <= BrickX2[i][j]);
            bool overlapY = (Bally + BallRadius >= BrickY1[i][j]) &&
                (Bally - BallRadius <= BrickY2[i][j]);

            if (!overlapX || !overlapY) continue;

            double distLeft = myAbsDouble(Ballx - BrickX1[i][j]);
            double distRight = myAbsDouble(Ballx - BrickX2[i][j]);
            double distTop = myAbsDouble(Bally - BrickY1[i][j]);
            double distBottom = myAbsDouble(Bally - BrickY2[i][j]);

            double minXDist = myMinDouble(distLeft, distRight);
            double minYDist = myMinDouble(distTop, distBottom);

            if (minXDist <= cornerThreshold && minYDist <= cornerThreshold) {
                flipXcounts++;
                flipYcounts++;
            }
            else if (minXDist < minYDist) {
                flipXcounts++;
            }
            else {
                flipYcounts++;
            }

            states[i][j] = 0;
            score += 10;
            bricksRemaining--;
        }
    }

    if ((flipXcounts % 2) != 0) dx = -dx;
    if ((flipYcounts % 2) != 0) dy = -dy;

    normalizeVelocity(dx, dy, ballSpeed);
}

bool LifeLost(float Bally, double& dy, double& dx, double radius, int& lives,
    int paddleY, int paddleHeight, double ballSpeed, int& paddleX,
    int windowWidth, int windowHeight, float& Ballx, float& BallyPos)
{
    if (Bally + radius > paddleY + paddleHeight + 2) {
        lives--;
        paddleX = windowWidth / 2 - (int)(g_paddle_width / 2);
        Ballx = (float)(windowWidth / 2);
        BallyPos = (float)(paddleY - 20);
        int r = rand() % 2;
        if (r == 0) dx = -ballSpeed;
        else dx = ballSpeed;
        dy = -ballSpeed;
        normalizeVelocity(dx, dy, ballSpeed);
        return true;
    }
    return false;
}

bool WallCollisionDetection(int Ballx, int Bally) {
    return (Ballx <= 8 || Ballx >= 792 || Bally <= 8);
}

void WhichCollision(int Ballx, int Bally, bool& hitRight, bool& hitLeft, bool& hitTop) {
    hitRight = (Ballx >= 792);
    hitLeft = (Ballx <= 8);
    hitTop = (Bally <= 8);
}

void BallMotion(float& Ballx, float& Bally, double& dx, double& dy, float BallRadius,
    int paddleX, int paddleY, int paddleWidth, int paddleHeight, double BallSpeed,
    int states[4][7], int BrickX1[][7], int BrickX2[][7], int BrickY1[][7], int BrickY2[][7],
    int windowWidth, int windowHeight, int& lives, int& score, int& bricksRemaining)
{
    Ballx += static_cast<float>(dx);
    Bally += static_cast<float>(dy);

    bool hitRight = false, hitLeft = false, hitTop = false;
    WhichCollision((int)Ballx, (int)Bally, hitRight, hitLeft, hitTop);

    if (hitLeft || hitRight) {
        dx = -dx;
    }
    if (hitTop) {
        dy = -dy;
    }
    if (hitLeft || hitRight || hitTop) {
        normalizeVelocity(dx, dy, BallSpeed);
    }

    BrickManagement(dx, dy, Ballx, Bally, BallRadius, states, BrickX1, BrickX2, BrickY1, BrickY2, score, BallSpeed, bricksRemaining);

    bool overlapX = (Ballx + BallRadius >= paddleX) && (Ballx - BallRadius <= paddleX + paddleWidth);
    bool overlapY = (Bally + BallRadius >= paddleY) && (Bally + BallRadius <= paddleY + paddleHeight);

    if (overlapX && overlapY && dy > 0.0) {
        paddleAngle((int)Ballx, paddleWidth, paddleX, dx, dy, BallSpeed, BallRadius);
        Bally = (float)(paddleY - BallRadius - 1);
    }

    LifeLost(Bally, dy, dx, BallRadius, lives, paddleY, paddleHeight, BallSpeed,
        paddleX, windowWidth, windowHeight, Ballx, Bally);
}

// ===== STRING CONVERSION HELPER =====
void intToString(int value, char* buffer, int bufferSize) {
    int i = bufferSize - 1;
    buffer[i] = '\0';
    i--;

    if (value == 0) {
        buffer[i] = '0';
        int j = 0;
        while (buffer[i + j] != '\0') {
            buffer[j] = buffer[i + j];
            j++;
        }
        buffer[j] = '\0';
        return;
    }

    bool negative = false;
    if (value < 0) {
        negative = true;
        value = -value;
    }

    while (value > 0 && i >= 0) {
        buffer[i] = '0' + (value % 10);
        value /= 10;
        i--;
    }

    if (negative && i >= 0) {
        buffer[i] = '-';
        i--;
    }

    int j = 0;
    i++;
    while (buffer[i + j] != '\0') {
        buffer[j] = buffer[i + j];
        j++;
    }
    buffer[j] = '\0';
}

void concatenate(char* dest, const char* src, int destSize) {
    int destLen = 0;
    while (dest[destLen] != '\0' && destLen < destSize - 1) {
        destLen++;
    }

    int i = 0;
    while (src[i] != '\0' && destLen < destSize - 1) {
        dest[destLen] = src[i];
        destLen++;
        i++;
    }
    dest[destLen] = '\0';
}

#endif
