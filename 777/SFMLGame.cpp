#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <Windows.h>
#include <vector>
#include "Board.h"
#include "SaveManager.h"
#include "HighScoreManager.h"

using namespace std;

// Русский язык в консоли
void fixConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

// Цвета плиток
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

// Загрузка шрифта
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

    // Окно
    sf::RenderWindow window(sf::VideoMode(700, 800), "2048");
    window.setFramerateLimit(60);

    // Шрифт
    sf::Font font;
    bool fontLoaded = initFont(font);

    // Игровые объекты
    Board board;
    GameState saveState;
    HighScoreManager highScores;

    int best = 0;

    // Состояния игры
    enum State { MENU, PLAYING, GAMEOVER, HIGHSCORES };
    State state = MENU;

    // Структура для Undo
    struct UndoState {
        int grid[4][4];
        int score;
        int best;
    };
    vector<UndoState> undoHistory;
    const int MAX_UNDO = 10;

    // Сохранение состояния для Undo
    auto saveUndoState = [&]() {
        UndoState state;
        board.getGrid(state.grid);
        state.score = board.getScore();
        state.best = best;
        undoHistory.push_back(state);
        if (undoHistory.size() > MAX_UNDO) {
            undoHistory.erase(undoHistory.begin());
        }
        };

    // Отмена хода
    auto undoMove = [&]() {
        if (undoHistory.empty()) return;
        UndoState state = undoHistory.back();
        undoHistory.pop_back();
        board.setGrid(state.grid);
        board.setScore(state.score);
        best = state.best;
        };

    // Главный цикл
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Обработка клавиш
            if (event.type == sf::Event::KeyPressed) {
                // ESC
                if (event.key.code == sf::Keyboard::Escape) {
                    if (state == MENU) window.close();
                    else if (state == PLAYING) state = MENU;
                    else if (state == HIGHSCORES) state = MENU;
                    else if (state == GAMEOVER) state = MENU;
                }

                // ENTER в меню
                if (state == MENU && event.key.code == sf::Keyboard::Enter) {
                    board.reset();
                    board.spawnTile();
                    board.spawnTile();
                    best = 0;
                    undoHistory.clear();
                    state = PLAYING;
                }

                // Управление в игре
                if (state == PLAYING) {
                    bool moved = false;

                    if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A) {
                        saveUndoState();
                        moved = board.moveLeft();
                    }
                    if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D) {
                        saveUndoState();
                        moved = board.moveRight();
                    }
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
                        saveUndoState();
                        moved = board.moveUp();
                    }
                    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
                        saveUndoState();
                        moved = board.moveDown();
                    }

                    // Отмена хода U
                    if (event.key.code == sf::Keyboard::U) {
                        undoMove();
                        moved = false;
                    }

                    if (moved) {
                        board.spawnTile();
                        if (board.getScore() > best) best = board.getScore();
                    }

                    // Проверка победы и поражения
                    bool win = false;
                    for (int r = 0; r < 4; r++) {
                        for (int c = 0; c < 4; c++) {
                            if (board.getTile(r, c) == 2048) win = true;
                        }
                    }

                    if (win || !board.hasAvailableMoves()) {
                        state = GAMEOVER;
                    }
                }

                // ENTER на GAME OVER
                if (state == GAMEOVER && event.key.code == sf::Keyboard::Enter) {
                    state = MENU;
                }

                // Сохранение F
                if (event.key.code == sf::Keyboard::F && state == PLAYING) {
                    saveState.score = board.getScore();
                    saveState.best = best;
                    saveState.moves = 0;
                    saveState.time = 0;
                    board.getGrid(saveState.grid);
                    if (SaveManager::save("save.txt", saveState)) {
                        cout << "Игра сохранена!" << endl;
                    }
                }

                // Загрузка L
                if (event.key.code == sf::Keyboard::L && state == MENU) {
                    if (SaveManager::load("save.txt", saveState)) {
                        board.setGrid(saveState.grid);
                        board.setScore(saveState.score);
                        best = saveState.best;
                        undoHistory.clear();
                        state = PLAYING;
                        cout << "Игра загружена!" << endl;
                    }
                    else {
                        cout << "Нет сохранения!" << endl;
                    }
                }
            }

            // Обработка кликов мыши
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    float mx = static_cast<float>(event.mouseButton.x);
                    float my = static_cast<float>(event.mouseButton.y);

                    if (state == MENU) {
                        // New Game
                        if (mx >= 150 && mx <= 450 && my >= 350 && my <= 410) {
                            board.reset();
                            board.spawnTile();
                            board.spawnTile();
                            best = 0;
                            undoHistory.clear();
                            state = PLAYING;
                        }
                        // Load Game
                        if (mx >= 150 && mx <= 450 && my >= 430 && my <= 490) {
                            if (SaveManager::load("save.txt", saveState)) {
                                board.setGrid(saveState.grid);
                                board.setScore(saveState.score);
                                best = saveState.best;
                                undoHistory.clear();
                                state = PLAYING;
                                cout << "Игра загружена!" << endl;
                            }
                            else {
                                cout << "Нет сохранения!" << endl;
                            }
                        }
                        // High Scores
                        if (mx >= 150 && mx <= 450 && my >= 510 && my <= 570) {
                            state = HIGHSCORES;
                        }
                        // Exit
                        if (mx >= 150 && mx <= 450 && my >= 590 && my <= 650) {
                            window.close();
                        }
                    }

                    if (state == GAMEOVER) {
                        if (mx >= 200 && mx <= 400 && my >= 450 && my <= 500) {
                            state = MENU;
                        }
                    }

                    if (state == HIGHSCORES) {
                        if (mx >= 200 && mx <= 400 && my >= 600 && my <= 650) {
                            state = MENU;
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(250, 248, 239));

        // Отрисовка меню
        if (state == MENU) {
            sf::Text title("2048", font, 80);
            title.setFillColor(sf::Color(119, 110, 101));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(300, 150);
            window.draw(title);

            // New Game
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

            // Load Game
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

            // High Scores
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

            // Exit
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

            sf::Text help("Press Enter or click to start", font, 18);
            help.setFillColor(sf::Color(150, 150, 150));
            tr = help.getLocalBounds();
            help.setOrigin(tr.width / 2, tr.height / 2);
            help.setPosition(300, 660);
            window.draw(help);
        }

        // Отрисовка игры
        else if (state == PLAYING) {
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

                sf::Text undoText("U - undo (" + to_string(undoHistory.size()) + ")", font, 16);
                undoText.setFillColor(sf::Color(150, 150, 150));
                undoText.setPosition(30, 690);
                window.draw(undoText);
            }

            // Игровое поле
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

        // Отрисовка GAME OVER
        else if (state == GAMEOVER) {
            int maxTile = 0;
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    if (board.getTile(r, c) > maxTile) maxTile = board.getTile(r, c);
                }
            }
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

        // Отрисовка HIGH SCORES
        else if (state == HIGHSCORES) {
            sf::Text title("HIGH SCORES", font, 48);
            title.setFillColor(sf::Color(119, 110, 101));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(300, 80);
            window.draw(title);

            const auto& top = highScores.getTopScores();
            float y = 180;
            for (int i = 0; i < 5; i++) {
                sf::RectangleShape bg(sf::Vector2f(400, 50));
                bg.setPosition(100, y);
                bg.setFillColor(i % 2 == 0 ? sf::Color(238, 228, 218) : sf::Color(237, 224, 200));
                window.draw(bg);

                sf::Text entry;
                entry.setFont(font);
                if (i < top.size()) {
                    entry.setString(to_string(i + 1) + ". Score: " + to_string(top[i].score) +
                        " | Tile: " + to_string(top[i].maxTile));
                }
                else {
                    entry.setString(to_string(i + 1) + ". --- Empty ---");
                }
                entry.setCharacterSize(20);
                entry.setFillColor(sf::Color(119, 110, 101));
                entry.setPosition(120, y + 12);
                window.draw(entry);

                y += 65;
            }

            sf::RectangleShape btn(sf::Vector2f(200, 50));
            btn.setPosition(200, 600);
            btn.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn);

            sf::Text btnText("Back", font, 24);
            btnText.setFillColor(sf::Color::White);
            tr = btnText.getLocalBounds();
            btnText.setOrigin(tr.width / 2, tr.height / 2);
            btnText.setPosition(300, 625);
            window.draw(btnText);

            sf::Text escHelp("Press ESC to return", font, 16);
            escHelp.setFillColor(sf::Color(150, 150, 150));
            tr = escHelp.getLocalBounds();
            escHelp.setOrigin(tr.width / 2, tr.height / 2);
            escHelp.setPosition(300, 665);
            window.draw(escHelp);
        }

        window.display();
    }

    return 0;
}