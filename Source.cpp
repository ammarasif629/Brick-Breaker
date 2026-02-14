#include <iostream>
#include <SFML/Graphics.hpp>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "brickbreaker.h"

using namespace std;
using namespace sf;

 //===== MAIN FUNCTION =====
int main()
{
    int window_x = SCREEN_WIDTH;
    int window_y = SCREEN_HEIGHT;

    const char* menuOptions[3] = { "Load Game", "New Game", "End Game" };
    int menuIndex = 0;
    int MENU_ITEMS = 3;

    RenderWindow window(VideoMode({ (unsigned)window_x, (unsigned)window_y }), "Brick Breaker");
    window.setFramerateLimit(60);

    bool gameOver = false;
    bool won = false;
    bool paused = true;

    RectangleShape paddleShape(Vector2f((float)g_paddle_width, (float)g_paddle_height));
    paddleShape.setFillColor(Color::Green);
    paddleShape.setOrigin(Vector2f(g_paddle_width / 2.0f, g_paddle_height / 2.0f));

    CircleShape ballShape((float)g_ball_radius);
    ballShape.setFillColor(Color::Red);
    ballShape.setOrigin(Vector2f((float)g_ball_radius, (float)g_ball_radius));

    Font font;
    font.openFromFile("C:/Windows/Fonts/arial.ttf");

    Text hudText(font);
    hudText.setCharacterSize(20);
    hudText.setFillColor(Color::White);
    hudText.setPosition(Vector2f(10.0f, 10.0f));

    srand(static_cast<unsigned int>(time(0)));


    double ballspeed = 6.0 + (g_level - 1) * 1.0; // Adjust speed based on level
    double dx = (rand() % 2 == 0 ? -1.0 : 1.0) * ballspeed;
    double dy = -ballspeed;
    normalizeVelocity(dx, dy, ballspeed);

    float Ballx = static_cast<float>(g_ball_x);
    float Bally = static_cast<float>(g_ball_y);
    float BallRadius = static_cast<float>(g_ball_radius);

    int paddleWidth = g_paddle_width;
    int paddleHeight = g_paddle_height;
    int paddleX = (int)g_paddle_x;
    int paddleY = (int)g_paddle_y;
    int lives = g_lives;

    int arr[4][7] = { 0 };
    int BrickX1[4][7] = { 0 };
    int BrickY1[4][7] = { 0 };
    int BrickX2[4][7] = { 0 };
    int BrickY2[4][7] = { 0 };
    int gap = 5;
    int startx = 50;
    int starty = 50;
    int BrickWidth = 95;
    int Brickheight = 25;

     //Try to load saved game state
    int savedScore = 0;
    int savedLives = 3;
    int savedLevel = 1;
    float savedPaddleX = 0, savedPaddleY = 0;
    float savedBallX = 0, savedBallY = 0;
    double savedBallVX = 0, savedBallVY = 0;


    bool loaded = loadGameState(savedScore, savedLives, savedLevel, arr,
        savedPaddleX, savedPaddleY, savedBallX, savedBallY,
        savedBallVX, savedBallVY);

    if (loaded) {
        g_score = savedScore;
        g_lives = savedLives;
        lives = savedLives;
        g_level = savedLevel;
        paddleX = (int)savedPaddleX;
        paddleY = (int)savedPaddleY;
        Ballx = savedBallX;
        Bally = savedBallY;
        dx = savedBallVX;
        dy = savedBallVY;
    }


    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 7; ++j) {
            BrickX1[i][j] = startx + j * (BrickWidth + gap);
            BrickX2[i][j] = BrickX1[i][j] + BrickWidth;
            BrickY1[i][j] = starty + i * (Brickheight + gap);
            BrickY2[i][j] = BrickY1[i][j] + Brickheight;
        }
    }

    RectangleShape bricksShapes[4][7];
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 7; ++j) {
            bricksShapes[i][j].setSize(Vector2f((float)BrickWidth, (float)Brickheight));
            bricksShapes[i][j].setPosition(Vector2f((float)BrickX1[i][j], (float)BrickY1[i][j]));
            bricksShapes[i][j].setFillColor(Color::Blue);
        }
    }

    int bricksRemaining = 0;
    loadLevel(g_level - 1, arr, bricksShapes, BrickX1, BrickY1, BrickWidth, Brickheight, bricksRemaining);

     //MAIN GAME LOOP
    while (window.isOpen()) {
        while (true) {
            auto optEvent = window.pollEvent();
            if (!optEvent) break;
            auto& event = *optEvent;

            if (event.is<Event::Closed>()) {
                saveGameState(g_score, lives, g_level, arr,
                    (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                window.close();
            }


            if (event.is<Event::KeyPressed>()) {
                if (auto keyEv = event.getIf<Event::KeyPressed>()) {
                    auto key = keyEv->code;

                    if (key == Keyboard::Key::M && !gameOver) {
                        paused = !paused;
                        if (paused) {
                            saveGameState(g_score, lives, g_level, arr,
                                (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                        }
                    }


                    if (paused) {
                        if (key == Keyboard::Key::Up) {
                            menuIndex = menuIndex - 1;
                            if (menuIndex < 0) menuIndex = MENU_ITEMS - 1;
                        }
                        else if (key == Keyboard::Key::Down) {
                            menuIndex = menuIndex + 1;
                            if (menuIndex >= MENU_ITEMS) menuIndex = 0;
                        }
                        else if (key == Keyboard::Key::Enter) {
                            if (menuIndex == 0) {
                                float tempPaddleX, tempPaddleY, tempBallX, tempBallY;
                                double tempBallVX, tempBallVY;

                                if (loadGameState(savedScore, savedLives, savedLevel, arr,
                                    tempPaddleX, tempPaddleY, tempBallX, tempBallY,
                                    tempBallVX, tempBallVY)) {
                                    g_score = savedScore;
                                    g_lives = savedLives;
                                    lives = savedLives;
                                    g_level = savedLevel;
                                    paddleX = (int)tempPaddleX;
                                    paddleY = (int)tempPaddleY;
                                    Ballx = tempBallX;
                                    Bally = tempBallY;
                                    dx = tempBallVX;
                                    dy = tempBallVY;
                                }
                                paused = false;
                                menuOptions[0] = "Resume";
                            }

                            else if (menuIndex == 1) {
                                g_score = 0;
                                g_level = 1;
                                lives = 3;
                                ballspeed = 6.0;
                                paddleX = window_x / 2 - paddleWidth / 2;
                                paddleY = 550;
                                Ballx = static_cast<float>(window_x / 2);
                                Bally = 300.0f;
                                dx = (rand() % 2 == 0 ? -1.0 : 1.0) * ballspeed;
                                dy = -ballspeed;
                                normalizeVelocity(dx, dy, ballspeed);
                                loadLevel(g_level - 1, arr, bricksShapes, BrickX1, BrickY1, BrickWidth, Brickheight, bricksRemaining);
                                paused = false;
                                gameOver = false;
                                won = false;
                                saveGameState(g_score, lives, g_level, arr,
                                    (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                                menuOptions[0] = "Resume";
                            }

                            else if (menuIndex == 2) {
                                saveGameState(g_score, lives, g_level, arr,
                                    (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                                window.close();
                            }

                        }
                    }

                    if (gameOver && key == Keyboard::Key::Space) {
                        g_score = 0;
                        g_level = 1;
                        lives = 3;
                        ballspeed = 6.0;
                        paddleX = window_x / 2 - paddleWidth / 2;
                        paddleY = 550;
                        Ballx = static_cast<float>(window_x / 2);
                        Bally = 300.0f;
                        dx = (rand() % 2 == 0 ? -1.0 : 1.0) * ballspeed;
                        dy = -ballspeed;
                        normalizeVelocity(dx, dy, ballspeed);
                        loadLevel(g_level - 1, arr, bricksShapes, BrickX1, BrickY1, BrickWidth, Brickheight, bricksRemaining);
                        gameOver = false;
                        won = false;
                        saveGameState(g_score, lives, g_level, arr,
                            (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                    }

                }
            }
        }

        if (!paused && !gameOver) {
            if (Keyboard::isKeyPressed(Keyboard::Key::Left)) {
                paddleX -= 5;
                if (paddleX < 0) paddleX = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Key::Right)) {
                paddleX += 5;
                if (paddleX + paddleWidth > window_x) paddleX = window_x - paddleWidth;
            }

            BallMotion(Ballx, Bally, dx, dy, BallRadius, paddleX, paddleY,
                paddleWidth, paddleHeight, ballspeed, arr, BrickX1, BrickX2,
                BrickY1, BrickY2, SCREEN_WIDTH, SCREEN_HEIGHT, lives, g_score, bricksRemaining);

            if (bricksRemaining == 0) {
                g_level++;
                lives = 3;

                if (g_level > 4) {
                    saveGameState(g_score, lives, g_level, arr,
                        (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                    gameOver = true;
                    won = true;
                }

                else {
                    ballspeed += 1.0;
                    normalizeVelocity(dx, dy, ballspeed);

                    paddleX = window_x / 2 - paddleWidth / 2;
                    paddleY = 550;
                    Ballx = static_cast<float>(window_x / 2);
                    Bally = 300.0f;
                    dx = (rand() % 2 == 0 ? -1.0 : 1.0) * ballspeed;
                    dy = -ballspeed;
                    normalizeVelocity(dx, dy, ballspeed);
                }
                loadLevel(g_level - 1, arr, bricksShapes, BrickX1, BrickY1, BrickWidth, Brickheight, bricksRemaining);
            }

            if (lives <= 0) {
                saveGameState(g_score, lives, g_level, arr,
                    (float)paddleX, (float)paddleY, Ballx, Bally, dx, dy);
                gameOver = true;
                won = false;
            }

        }

        paddleShape.setPosition(Vector2f(static_cast<float>(paddleX + paddleWidth / 2),static_cast<float>(paddleY + paddleHeight / 2)));
        ballShape.setPosition(Vector2f(Ballx, Bally));

         //Build HUD text
        {
            char buffer[150] = "Lives: ";
            char temp[20];
            intToString(lives, temp, 20);
            concatenate(buffer, temp, 150);
            concatenate(buffer, "  Level: ", 150);
            intToString(g_level, temp, 20);
            concatenate(buffer, temp, 150);
            concatenate(buffer, "  Score: ", 150);
            intToString(g_score, temp, 20);
            concatenate(buffer, temp, 150);
            concatenate(buffer, "  High Score: ", 150);
            intToString(highscore(), temp, 20);
            concatenate(buffer, temp, 150);
            hudText.setString(buffer);
        }

        window.clear();

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 7; ++j) {
                if (arr[i][j] == 1) {
                    window.draw(bricksShapes[i][j]);
                }
            }
        }

        window.draw(paddleShape);
        window.draw(ballShape);
        window.draw(hudText);

        if (gameOver) {
            Text gameOverText(font);
            gameOverText.setCharacterSize(50);

            if (won) {
                gameOverText.setString("YOU WIN!");
                gameOverText.setFillColor(Color::Green);
                g_level = 1;
            }
            else {
                gameOverText.setString("GAME OVER");
                gameOverText.setFillColor(Color::Red);
            }

            FloatRect bounds = gameOverText.getLocalBounds();
            gameOverText.setOrigin(Vector2f(bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f));
            gameOverText.setPosition(Vector2f(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f));
            window.draw(gameOverText);

            Text restartText(font);
            restartText.setCharacterSize(20);
            restartText.setFillColor(Color::White);
            restartText.setString("Press SPACE to restart");
            bounds = restartText.getLocalBounds();
            restartText.setOrigin(Vector2f(bounds.position.x + bounds.size.x / 2.0f,bounds.position.y + bounds.size.y / 2.0f));
            restartText.setPosition(Vector2f(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f + 60.0f));
            window.draw(restartText);
        }

        if (paused) {
            RectangleShape overlay(Vector2f(static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)));
            overlay.setFillColor(Color(1023));
            window.draw(overlay);

            Text title(font);
            title.setCharacterSize(48);
            title.setString("Main Menu");
            title.setFillColor(Color::White);
            {
                FloatRect tb = title.getLocalBounds();
                title.setOrigin(Vector2f(tb.position.x + tb.size.x / 2.0f,tb.position.y + tb.size.y / 2.0f));
                title.setPosition(Vector2f(static_cast<float>(SCREEN_WIDTH) / 2.0f,static_cast<float>(SCREEN_HEIGHT) / 2.0f - 100.0f));
            }
            window.draw(title);

            for (int m = 0; m < MENU_ITEMS; ++m) {
                Text opt(font);
                opt.setCharacterSize(28);
                opt.setString(menuOptions[m]);
                opt.setFillColor(m == menuIndex ? Color::Yellow : Color::White);

                FloatRect ob = opt.getLocalBounds();
                opt.setOrigin(Vector2f(ob.position.x + ob.size.x / 2.0f,
                    ob.position.y + ob.size.y / 2.0f));
                opt.setPosition(Vector2f(static_cast<float>(SCREEN_WIDTH) / 2.0f,
                    static_cast<float>(SCREEN_HEIGHT) / 2.0f - 20.0f + m * 40.0f));
                window.draw(opt);
            }

            Text hint(font);
            hint.setCharacterSize(14);
            hint.setString("Use Up/Down to choose, Enter to select, Press M to access menu during game");
            hint.setFillColor(Color::White);
            {
                FloatRect hb = hint.getLocalBounds();
                hint.setOrigin(Vector2f(hb.position.x + hb.size.x / 2.0, hb.position.y + hb.size.y / 2.0f));
                hint.setPosition(Vector2f(static_cast<float>(SCREEN_WIDTH) / 2.0f, static_cast<float>(SCREEN_HEIGHT) / 2.0f + 140.0f));
            }
            window.draw(hint);
        }

        window.display();
    }
    return 0;
}