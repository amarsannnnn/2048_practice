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
    string paths[] = { "C:\\Windows\\Fonts\\arial.ttf" };
    for (const auto& path : paths) {
        if (font.loadFromFile(path)) return true;
    }
    return false;
}

int main() {
    fixConsole();
    srand(static_cast<unsigned int>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(700, 800), "2048");
    window.setFramerateLimit(60);

    sf::Font font;
    bool fontLoaded = initFont(font);

    Board board;
    GameState saveState;
    HighScoreManager highScores;
    bool isRecordAdded = false;

    int best = 0;
    bool showHint = false;

    enum State { MENU, PLAYING, GAMEOVER, HIGHSCORES };
    State state = MENU;

    struct UndoState {
        int grid[4][4];
        int score;
        int best;
    };
    vector<UndoState> undoHistory;
    const int MAX_UNDO = 10;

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

    auto undoMove = [&]() {
        if (undoHistory.empty()) return;
        UndoState state = undoHistory.back();
        undoHistory.pop_back();
        board.setGrid(state.grid);
        board.setScore(state.score);
        best = state.best;
        };

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    if (state == MENU) window.close();
                    else if (state == PLAYING) state = MENU;
                    else if (state == HIGHSCORES) state = MENU;
                    else if (state == GAMEOVER) state = MENU;
                }

                if (state == MENU && event.key.code == sf::Keyboard::Enter) {
                    board.reset();
                    board.spawnTile();
                    board.spawnTile();
                    best = 0;
                    undoHistory.clear();
                    isRecordAdded = false;
                    state = PLAYING;
                }

                if (event.key.code == sf::Keyboard::H && state == PLAYING) {
                    showHint = !showHint;
                }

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

                    if (event.key.code == sf::Keyboard::U) {
                        undoMove();
                        moved = false;
                    }

                    if (moved) {
                        board.spawnTile();
                        if (board.getScore() > best) best = board.getScore();
                    }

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

                if (state == GAMEOVER && event.key.code == sf::Keyboard::Enter) {
                    state = MENU;
                }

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

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    float mx = static_cast<float>(event.mouseButton.x);
                    float my = static_cast<float>(event.mouseButton.y);

                    if (state == MENU) {
                        if (mx >= 150 && mx <= 550 && my >= 350 && my <= 410) {
                            board.reset();
                            board.spawnTile();
                            board.spawnTile();
                            best = 0;
                            undoHistory.clear();
                            isRecordAdded = false;
                            state = PLAYING;
                        }
                        if (mx >= 150 && mx <= 550 && my >= 430 && my <= 490) {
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
                        if (mx >= 150 && mx <= 550 && my >= 510 && my <= 570) {
                            state = HIGHSCORES;
                        }
                        if (mx >= 150 && mx <= 550 && my >= 590 && my <= 650) {
                            window.close();
                        }
                    }

                    if (state == GAMEOVER) {
                        if (mx >= 240 && mx <= 460 && my >= 480 && my <= 535) {
                            state = MENU;
                        }
                    }

                    if (state == HIGHSCORES) {
                        if (mx >= 240 && mx <= 460 && my >= 610 && my <= 665) {
                            state = MENU;
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(250, 248, 239));

        if (state == MENU) {
            sf::Text title("2048", font, 90);
            title.setFillColor(sf::Color(119, 110, 101));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(350, 150);
            window.draw(title);

            sf::RectangleShape btn1(sf::Vector2f(400, 60));
            btn1.setPosition(150, 350);
            btn1.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn1);
            sf::Text text1("New Game", font, 24);
            text1.setFillColor(sf::Color::White);
            tr = text1.getLocalBounds();
            text1.setOrigin(tr.width / 2, tr.height / 2);
            text1.setPosition(350, 380);
            window.draw(text1);

            sf::RectangleShape btnLoad(sf::Vector2f(400, 60));
            btnLoad.setPosition(150, 430);
            btnLoad.setFillColor(sf::Color(143, 122, 102));
            window.draw(btnLoad);
            sf::Text textLoad("Load Game", font, 24);
            textLoad.setFillColor(sf::Color::White);
            tr = textLoad.getLocalBounds();
            textLoad.setOrigin(tr.width / 2, tr.height / 2);
            textLoad.setPosition(350, 460);
            window.draw(textLoad);

            sf::RectangleShape btnHigh(sf::Vector2f(400, 60));
            btnHigh.setPosition(150, 510);
            btnHigh.setFillColor(sf::Color(143, 122, 102));
            window.draw(btnHigh);
            sf::Text textHigh("High Scores", font, 24);
            textHigh.setFillColor(sf::Color::White);
            tr = textHigh.getLocalBounds();
            textHigh.setOrigin(tr.width / 2, tr.height / 2);
            textHigh.setPosition(350, 540);
            window.draw(textHigh);

            sf::RectangleShape btn2(sf::Vector2f(400, 60));
            btn2.setPosition(150, 590);
            btn2.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn2);
            sf::Text text2("Exit", font, 24);
            text2.setFillColor(sf::Color::White);
            tr = text2.getLocalBounds();
            text2.setOrigin(tr.width / 2, tr.height / 2);
            text2.setPosition(350, 620);
            window.draw(text2);

            sf::Text help("Press Enter or click to start", font, 18);
            help.setFillColor(sf::Color(150, 150, 150));
            tr = help.getLocalBounds();
            help.setOrigin(tr.width / 2, tr.height / 2);
            help.setPosition(350, 670);
            window.draw(help);
        }

        else if (state == PLAYING) {
            if (fontLoaded) {
                sf::Text scoreText("Score: " + to_string(board.getScore()), font, 30);
                scoreText.setFillColor(sf::Color(119, 110, 101));
                scoreText.setPosition(40, 20);
                window.draw(scoreText);

                sf::Text bestText("Best: " + to_string(best), font, 30);
                bestText.setFillColor(sf::Color(119, 110, 101));
                bestText.setPosition(40, 60);
                window.draw(bestText);

                sf::Text escText("ESC - menu", font, 16);
                escText.setFillColor(sf::Color(150, 150, 150));
                escText.setPosition(40, 740);
                window.draw(escText);

                sf::Text saveText("F - save, L - load", font, 16);
                saveText.setFillColor(sf::Color(150, 150, 150));
                saveText.setPosition(40, 760);
                window.draw(saveText);

                sf::Text undoText("U - undo (" + to_string(undoHistory.size()) + ")", font, 16);
                undoText.setFillColor(sf::Color(150, 150, 150));
                undoText.setPosition(40, 780);
                window.draw(undoText);

                sf::Text hintText("H - hint " + string(showHint ? "[ON]" : "[OFF]"), font, 16);
                hintText.setFillColor(showHint ? sf::Color(46, 139, 87) : sf::Color(150, 150, 150));
                hintText.setPosition(300, 780);
                window.draw(hintText);

                if (showHint) {
                    string arrow = "?";
                    int bestScore = -1;

                    Board temp1 = board;
                    if (temp1.moveUp()) {
                        int s = temp1.getEmptyCellsCount();
                        if (s > bestScore) { bestScore = s; arrow = "UP"; }
                    }
                    Board temp2 = board;
                    if (temp2.moveDown()) {
                        int s = temp2.getEmptyCellsCount();
                        if (s > bestScore) { bestScore = s; arrow = "DOWN"; }
                    }
                    Board temp3 = board;
                    if (temp3.moveLeft()) {
                        int s = temp3.getEmptyCellsCount();
                        if (s > bestScore) { bestScore = s; arrow = "LEFT"; }
                    }
                    Board temp4 = board;
                    if (temp4.moveRight()) {
                        int s = temp4.getEmptyCellsCount();
                        if (s > bestScore) { bestScore = s; arrow = "RIGHT"; }
                    }

                    sf::Text arrowText(arrow, font, 30);
                    arrowText.setFillColor(sf::Color(255, 0, 0, 180));
                    arrowText.setStyle(sf::Text::Bold);
                    arrowText.setPosition(600, 20);
                    window.draw(arrowText);
                }
            }

            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    int val = board.getTile(r, c);
                    float x = 50 + c * 155;
                    float y = 120 + r * 155;

                    sf::RectangleShape tile(sf::Vector2f(140, 140));
                    tile.setPosition(x, y);
                    tile.setFillColor(getTileColor(val));
                    tile.setOutlineThickness(4);
                    tile.setOutlineColor(sf::Color(187, 173, 160));
                    window.draw(tile);

                    if (val != 0 && fontLoaded) {
                        sf::Text num(to_string(val), font, 42);
                        num.setFillColor(sf::Color(119, 110, 101));
                        num.setStyle(sf::Text::Bold);
                        sf::FloatRect r2 = num.getLocalBounds();
                        num.setOrigin(r2.width / 2, r2.height / 2);
                        num.setPosition(x + 70, y + 70);
                        window.draw(num);
                    }
                }
            }
        }

        else if (state == GAMEOVER) {
            int maxTile = 0;
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    if (board.getTile(r, c) > maxTile) maxTile = board.getTile(r, c);
                }
            }
            highScores.addScore(board.getScore(), maxTile);
            isRecordAdded = true;

            sf::RectangleShape overlay(sf::Vector2f(700, 800));
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window.draw(overlay);

            sf::Text title("GAME OVER", font, 70);
            title.setFillColor(sf::Color(219, 68, 85));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(350, 280);
            window.draw(title);

            sf::Text scoreText("Score: " + to_string(board.getScore()), font, 36);
            scoreText.setFillColor(sf::Color::White);
            tr = scoreText.getLocalBounds();
            scoreText.setOrigin(tr.width / 2, tr.height / 2);
            scoreText.setPosition(350, 380);
            window.draw(scoreText);

            sf::RectangleShape btn(sf::Vector2f(220, 55));
            btn.setPosition(240, 480);
            btn.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn);

            sf::Text btnText("Menu", font, 26);
            btnText.setFillColor(sf::Color::White);
            tr = btnText.getLocalBounds();
            btnText.setOrigin(tr.width / 2, tr.height / 2);
            btnText.setPosition(350, 507);
            window.draw(btnText);

            sf::Text pressText("Press Enter or click", font, 18);
            pressText.setFillColor(sf::Color(200, 200, 200));
            tr = pressText.getLocalBounds();
            pressText.setOrigin(tr.width / 2, tr.height / 2);
            pressText.setPosition(350, 560);
            window.draw(pressText);
        }

        else if (state == HIGHSCORES) {
            sf::Text title("HIGH SCORES", font, 50);
            title.setFillColor(sf::Color(119, 110, 101));
            title.setStyle(sf::Text::Bold);
            sf::FloatRect tr = title.getLocalBounds();
            title.setOrigin(tr.width / 2, tr.height / 2);
            title.setPosition(350, 90);
            window.draw(title);

            const auto& top = highScores.getTopScores();
            float y = 200;
            for (int i = 0; i < 5; i++) {
                sf::RectangleShape bg(sf::Vector2f(500, 55));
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
                entry.setCharacterSize(22);
                entry.setFillColor(sf::Color(119, 110, 101));
                entry.setPosition(120, y + 14);
                window.draw(entry);

                y += 70;
            }

            sf::RectangleShape btn(sf::Vector2f(220, 55));
            btn.setPosition(240, 610);
            btn.setFillColor(sf::Color(143, 122, 102));
            window.draw(btn);

            sf::Text btnText("Back", font, 26);
            btnText.setFillColor(sf::Color::White);
            tr = btnText.getLocalBounds();
            btnText.setOrigin(tr.width / 2, tr.height / 2);
            btnText.setPosition(350, 637);
            window.draw(btnText);

            sf::Text escHelp("Press ESC to return", font, 16);
            escHelp.setFillColor(sf::Color(150, 150, 150));
            tr = escHelp.getLocalBounds();
            escHelp.setOrigin(tr.width / 2, tr.height / 2);
            escHelp.setPosition(350, 690);
            window.draw(escHelp);
        }

        window.display();
    }

    return 0;
}