#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <Windows.h>
#include "Board.h"
#include "SaveManager.h"
#include "HighScoreManager.h"

using namespace std;

void fixConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

sf::Color getTileColor(int val) {
    switch (val) {
    case 0: return sf::Color(200, 190, 180);
    case 2: return sf::Color(238, 228, 218);
    case 4: return sf::Color(237, 224, 200);
    case 8: return sf::Color(242, 177, 121);
    case 16: return sf::Color(245, 149, 99);
    case 32: return sf::Color(246, 124, 95);
    case 64: return sf::Color(246, 94, 59);
    case 128: return sf::Color(237, 207, 114);
    case 256: return sf::Color(237, 204, 97);
    case 512: return sf::Color(237, 200, 80);
    case 1024: return sf::Color(237, 197, 63);
    case 2048: return sf::Color(237, 194, 46);
    default: return sf::Color(60, 58, 50);
    }
}

bool initFont(sf::Font& font) {
    string paths[] = {
        "C:\\Windows\\Fonts\\arial.ttf"
    };
    for (const auto& path : paths) {
        if (font.loadFromFile(path)) return true;
    }
    return false;
}

int main() {
    fixConsole();
    srand(static_cast<unsigned int>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(600, 700), "2048");
    window.setFramerateLimit(60);

    sf::Font font;
    bool fontLoaded = initFont(font);

    Board board;
    GameState saveState;
    HighScoreManager highScores;

    int best = 0;

    bool inMenu = true;
    bool gameOver = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Клавиши
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    if (inMenu) window.close();
                    else {
                        inMenu = true;
                        gameOver = false;
                    }
                }

                if (inMenu && event.key.code == sf::Keyboard::Enter) {
                    board.reset();
                    board.spawnTile();
                    board.spawnTile();
                    best = 0;
                    inMenu = false;
                    gameOver = false;
                }

                if (!inMenu && !gameOver) {
                    bool moved = false;
                    if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A)
                        moved = board.moveLeft();
                    if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D)
                        moved = board.moveRight();
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W)
                        moved = board.moveUp();
                    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S)
                        moved = board.moveDown();

                    if (moved) {
                        board.spawnTile();
                        if (board.getScore() > best) best = board.getScore();
                    }

                    // Проверка победы
                    bool win = false;
                    for (int r = 0; r < 4; r++)
                        for (int c = 0; c < 4; c++)
                            if (board.getTile(r, c) == 2048) win = true;

                    if (win) gameOver = true;

                    // Проверка поражения
                    if (!board.hasAvailableMoves()) gameOver = true;
                }

                if (gameOver && event.key.code == sf::Keyboard::Enter) {
                    inMenu = true;
                    gameOver = false;
                }
                // Сохранение по клавише F
                if (event.key.code == sf::Keyboard::F && !inMenu && !gameOver) {
                    saveState.score = board.getScore();
                    saveState.best = best;
                    saveState.moves = 0;
                    saveState.time = 0;
                    board.getGrid(saveState.grid);

                    if (SaveManager::save("save.txt", saveState)) {
                        cout << "Игра сохранена!" << endl;
                    }
                    else {
                        cout << "Ошибка сохранения!" << endl;
                    }
                }

                // Загрузка по клавише L
                if (event.key.code == sf::Keyboard::L && inMenu) {
                    if (SaveManager::load("save.txt", saveState)) {
                        board.setGrid(saveState.grid);
                        board.setScore(saveState.score);
                        best = saveState.best;
                        inMenu = false;
                        gameOver = false;
                        cout << "Игра загружена!" << endl;
                    }
                    else {
                        cout << "Нет сохранения!" << endl;
                    }
                }
            }

            // Клик мыши
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    float mx = static_cast<float>(event.mouseButton.x);
                    float my = static_cast<float>(event.mouseButton.y);

                    if (inMenu) {
                        // New Game (350-410)
                        if (mx >= 150 && mx <= 450 && my >= 350 && my <= 410) {
                            board.reset();
                            board.spawnTile();
                            board.spawnTile();
                            best = 0;
                            inMenu = false;
                            gameOver = false;
                        }
                        // Load Game (430-490)
                        if (mx >= 150 && mx <= 450 && my >= 430 && my <= 490) {
                            if (SaveManager::load("save.txt", saveState)) {
                                board.setGrid(saveState.grid);
                                board.setScore(saveState.score);
                                best = saveState.best;
                                inMenu = false;
                                gameOver = false;
                                cout << "Игра загружена!" << endl;
                            }
                            else {
                                cout << "Нет сохранения!" << endl;
                            }
                        }
                        // High Scores (510-570)
                        if (mx >= 150 && mx <= 450 && my >= 510 && my <= 570) {
                            const auto& top = highScores.getTopScores();
                            cout << "=== HIGH SCORES ===" << endl;
                            for (int i = 0; i < top.size(); i++) {
                                cout << i + 1 << ". Score: " << top[i].score
                                    << " | Tile: " << top[i].maxTile
                                    << " | Date: " << top[i].date << endl;
                            }
                            if (top.empty()) cout << "No records yet!" << endl;
                        }
                        // Exit (590-650)
                        if (mx >= 150 && mx <= 450 && my >= 590 && my <= 650) {
                            window.close();
                        }

                    }
                    if (gameOver) {
                        // Кнопка "Menu" (200-400, 450-500)
                        if (mx >= 200 && mx <= 400 && my >= 450 && my <= 500) {
                            inMenu = true;
                            gameOver = false;
                        }
                    }
                }
            }
        }
        window.clear(sf::Color(250, 248, 239));

        // ===== МЕНЮ =====
        if (inMenu) {
            sf::Text title("2048", font, 80);
            title.setFillColor(sf::Color(119, 110, 101));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(300, 150);
            window.draw(title);

            // Кнопка "New Game" (350-410)
            sf::RectangleShape btn1(sf::Vector2f(300, 60));
            btn1.setPosition(150, 350);
            btn1.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn1);

            sf::Text text1("New Game", font, 24);
            text1.setFillColor(sf::Color::White);
            tr = text1.getLocalBounds();
            text1.setOrigin(tr.width / 2, tr.height / 2);
            text1.setPosition(300, 380);
            window.draw(text1);

            // Кнопка "Load Game" (430-490)
            sf::RectangleShape btnLoad(sf::Vector2f(300, 60));
            btnLoad.setPosition(150, 430);
            btnLoad.setFillColor(sf::Color(143, 122, 102));
            window.draw(btnLoad);

            sf::Text textLoad("Load Game", font, 24);
            textLoad.setFillColor(sf::Color::White);
            tr = textLoad.getLocalBounds();
            textLoad.setOrigin(tr.width / 2, tr.height / 2);
            textLoad.setPosition(300, 460);
            window.draw(textLoad);

            // Кнопка "High Scores" (510-570)
            sf::RectangleShape btnHigh(sf::Vector2f(300, 60));
            btnHigh.setPosition(150, 510);
            btnHigh.setFillColor(sf::Color(143, 122, 102));
            window.draw(btnHigh);

            sf::Text textHigh("High Scores", font, 24);
            textHigh.setFillColor(sf::Color::White);
            tr = textHigh.getLocalBounds();
            textHigh.setOrigin(tr.width / 2, tr.height / 2);
            textHigh.setPosition(300, 540);
            window.draw(textHigh);

            // Кнопка "Exit" (590-650)
            sf::RectangleShape btn2(sf::Vector2f(300, 60));
            btn2.setPosition(150, 590);
            btn2.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn2);

            sf::Text text2("Exit", font, 24);
            text2.setFillColor(sf::Color::White);
            tr = text2.getLocalBounds();
            text2.setOrigin(tr.width / 2, tr.height / 2);
            text2.setPosition(300, 620);
            window.draw(text2);

            // Подсказка
            sf::Text help("Press Enter or click to start", font, 18);
            help.setFillColor(sf::Color(150, 150, 150));
            tr = help.getLocalBounds();
            help.setOrigin(tr.width / 2, tr.height / 2);
            help.setPosition(300, 660);
            window.draw(help);
        }

        // ===== ИГРА =====
        else if (!inMenu && !gameOver) {
            if (fontLoaded) {
                sf::Text scoreText("Score: " + to_string(board.getScore()), font, 28);
                scoreText.setFillColor(sf::Color(119, 110, 101));
                scoreText.setPosition(30, 20);
                window.draw(scoreText);

                sf::Text bestText("Best: " + to_string(best), font, 28);
                bestText.setFillColor(sf::Color(119, 110, 101));
                bestText.setPosition(30, 60);
                window.draw(bestText);

                sf::Text escText("ESC - menu", font, 16);
                escText.setFillColor(sf::Color(150, 150, 150));
                escText.setPosition(30, 650);
                window.draw(escText);

                sf::Text saveText("F - save, L - load", font, 16);
                saveText.setFillColor(sf::Color(150, 150, 150));
                saveText.setPosition(30, 670);
                window.draw(saveText);
            }

            // Поле
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    int val = board.getTile(r, c);
                    float x = 30 + c * 135;
                    float y = 100 + r * 135;

                    sf::RectangleShape tile(sf::Vector2f(120, 120));
                    tile.setPosition(x, y);
                    tile.setFillColor(getTileColor(val));
                    tile.setOutlineThickness(3);
                    tile.setOutlineColor(sf::Color(187, 173, 160));
                    window.draw(tile);

                    if (val != 0 && fontLoaded) {
                        sf::Text num(to_string(val), font, 36);
                        num.setFillColor(sf::Color(119, 110, 101));
                        num.setStyle(sf::Text::Bold);
                        sf::FloatRect r2 = num.getLocalBounds();
                        num.setOrigin(r2.width / 2, r2.height / 2);
                        num.setPosition(x + 60, y + 60);
                        window.draw(num);
                    }
                }
            }
        }

        // ===== GAME OVER =====
        if (gameOver) {
            int maxTile = 0;
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++)
                    if (board.getTile(r, c) > maxTile)
                        maxTile = board.getTile(r, c);

            highScores.addScore(board.getScore(), maxTile);

            sf::RectangleShape overlay(sf::Vector2f(600, 700));
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window.draw(overlay);

            sf::Text title("GAME OVER", font, 60);
            title.setFillColor(sf::Color(219, 68, 85));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(300, 250);
            window.draw(title);

            sf::Text scoreText("Score: " + to_string(board.getScore()), font, 32);
            scoreText.setFillColor(sf::Color::White);
            tr = scoreText.getLocalBounds();
            scoreText.setOrigin(tr.width / 2, tr.height / 2);
            scoreText.setPosition(300, 350);
            window.draw(scoreText);

            sf::RectangleShape btn(sf::Vector2f(200, 50));
            btn.setPosition(200, 450);
            btn.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn);

            sf::Text btnText("Menu", font, 24);
            btnText.setFillColor(sf::Color::White);
            tr = btnText.getLocalBounds();
            btnText.setOrigin(tr.width / 2, tr.height / 2);
            btnText.setPosition(300, 475);
            window.draw(btnText);

            sf::Text pressText("Press Enter or click", font, 18);
            pressText.setFillColor(sf::Color(200, 200, 200));
            tr = pressText.getLocalBounds();
            pressText.setOrigin(tr.width / 2, tr.height / 2);
            pressText.setPosition(300, 540);
            window.draw(pressText);
        }

        window.display();
    }

    return 0;
}