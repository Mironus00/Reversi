#include "reversi.h"
#include <iostream>
#include <cstring>

using namespace std;

// Читаем строку и проверяем ее длину
bool readInput(char text[], int size) {
    while (true) {
        if (cin.getline(text, size)) {
            return true;
        }
        if (cin.eof() || cin.bad()) {
            return false;
        }
        cin.clear();
        char symbol;
        while (cin.get(symbol) && symbol != '\n') {
        }
        cout << "Слишком длинный ввод. Повторите: ";
    }
}

// Вводим имена двух игроков
bool enterNames(char blackName[], char whiteName[]) {
    char name[nameSize];
    while (true) {
        cout << "Имя первого игрока (X, 0 - выход): ";
        if (!readInput(name, nameSize) || strcmp(name, "0") == 0) {
            return false;
        }
        if (checkName(name)) {
            copyName(blackName, name);
            break;
        }
        cout << "Введите нормальное имя.\n";
    }
    while (true) {
        cout << "Имя второго игрока (O, 0 - выход): ";
        if (!readInput(name, nameSize) || strcmp(name, "0") == 0) {
            return false;
        }
        if (!checkName(name)) {
            cout << "Введите нормальное имя.\n";
        } else if (strcmp(name, blackName) == 0) {
            cout << "Имена игроков должны отличаться.\n";
        } else {
            copyName(whiteName, name);
            return true;
        }
    }
}

// Завершаем игру и записываем победителя
void finishGame(Game& game) {
    game.active = false;
    int blackCount = countPieces(game, blackPiece);
    int whiteCount = countPieces(game, whitePiece);
    cout << "\nИгра окончена.\n";
    showBoard(game, false);
    showScore(game);

    removeSavedGame(game);
    if (blackCount > whiteCount) {
        cout << "\nПобедил игрок " << game.blackName << "!\n";
        addWin(game.blackName);
    } else if (whiteCount > blackCount) {
        cout << "\nПобедил игрок " << game.whiteName << "!\n";
        addWin(game.whiteName);
    } else {
        cout << "\nНичья!\n";
    }
}

// Основной цикл партии. false означает выход из программы
bool playGame(Game& game) {
    char input[nameSize];
    while (game.active) {
        // Если ходов нет у обоих игроков, партия закончена
        if (!hasMoves(game, game.currentPlayer)) {
            if (!hasMoves(game, getOpponent(game.currentPlayer))) {
                finishGame(game);
                return true;
            }
            skipTurn(game);
        }
        showBoard(game, true);
        showScore(game);
        showPlayer(game);
        showMoves(game);
        cout << "\n1 - сохранить игру\n";
        cout << "2 - вернуться в меню\n";
        cout << "0 - выйти из игры\n";
        cout << "\nВведите координаты или команду: ";

        // При неправильном вводе не меняем игрока и поле
        while (true) {
            if (!readInput(input, nameSize) || strcmp(input, "0") == 0) {
                return false;
            }
            if (strcmp(input, "1") == 0) {
                saveGame(game);
            } else if (strcmp(input, "2") == 0) {
                return true;
            } else {
                int row = 0;
                int col = 0;
                if (!readMove(input, row, col)) {
                    cout << "Неверный ввод.\n";
                } else if (!checkMove(game, row, col, game.currentPlayer)) {
                    cout << "Сюда нельзя поставить фишку.\n";
                } else {
                    makeMove(game, row, col);
                    game.currentPlayer = getOpponent(game.currentPlayer);
                    break;
                }
            }
            cout << "Введите координаты или команду: ";
        }
    }
    return true;
}

// Выводим правила игры
void showRules() {
    cout << "\nПравила игры\n\n";
    cout << "Играют два человека на поле 8 на 8.\n";
    cout << "X - черные фишки, O - белые фишки.\n";
    cout << "Черные ходят первыми.\n";
    cout << "Фишку можно поставить только в пустую клетку,\n";
    cout << "если между ней и другой своей фишкой есть ряд фишек соперника.\n";
    cout << "Все зажатые фишки переворачиваются.\n";
    cout << "Ряды могут быть по горизонтали, вертикали и диагонали.\n";
    cout << "Если нет доступных ходов, игрок пропускает ход.\n";
    cout << "Игра заканчивается, когда оба игрока не могут ходить.\n";
    cout << "Побеждает игрок, у которого больше фишек.\n";
    cout << "При равном количестве фишек объявляется ничья.\n";
    cout << "Звездочками отмечены доступные ходы.\n";
    cout << "Для хода введите координаты, например D3.\n";
    cout << "Для выхода с сохранением сначала введите 1, потом 0.\n";
}

// Выводим пункт меню серым цветом, если он недоступен
void showMenuItem(const char text[], bool available) {
    if (available) {
        cout << text << '\n';
    } else {
        cout << "\033[90m" << text << "\033[0m\n";
    }
}

// Выводим главное меню
void showMenu(const Game& game, bool canLoad) {
    cout << "\nИгра Реверси\n\n";
    cout << "1. Начать новую игру\n";
    showMenuItem("2. Продолжить игру", game.active);
    showMenuItem("3. Загрузить игру из файла", canLoad);
    cout << "4. Таблица рекордов\n";
    cout << "5. Правила игры\n";
    cout << "0. Выход\n\n";
    cout << "Выберите действие: ";
}

// Спрашиваем, можно ли заменить текущую партию
int confirmReplace() {
    char input[nameSize];
    cout << "Текущая игра будет заменена. Продолжить?\n";
    cout << "1 - да, 2 - нет, 0 - выход: ";
    while (true) {
        if (!readInput(input, nameSize) || strcmp(input, "0") == 0) {
            return 0;
        }
        if (strcmp(input, "1") == 0) {
            return 1;
        }
        if (strcmp(input, "2") == 0) {
            return 2;
        }
        cout << "Выберите 1, 2 или 0: ";
    }
}

// Запускаем меню и обрабатываем выбранные действия
int main() {
    Game game = {};
    char blackName[nameSize];
    char whiteName[nameSize];
    char input[nameSize];
    bool running = true;

    while (running) {
        bool canLoad = hasSavedGame();
        showMenu(game, canLoad);
        if (!readInput(input, nameSize) || strcmp(input, "0") == 0) {
            break;
        }
        if (strcmp(input, "1") == 0 || strcmp(input, "3") == 0) {
            if (strcmp(input, "3") == 0 && !canLoad) {
                cout << "Нет доступного сохранения.\n";
                continue;
            }
            // Перед новой игрой или загрузкой проверяем текущую партию
            if (game.active) {
                int answer = confirmReplace();
                if (answer == 0) {
                    break;
                }
                if (answer == 2) {
                    continue;
                }
            }
            if (strcmp(input, "1") == 0) {
                if (!enterNames(blackName, whiteName)) {
                    break;
                }
                startGame(game, blackName, whiteName);
                running = playGame(game);
            } else if (loadGame(game)) {
                running = playGame(game);
            }
        } else if (strcmp(input, "2") == 0) {
            if (game.active) {
                running = playGame(game);
            } else {
                cout << "Нет текущей игры.\n";
            }
        } else if (strcmp(input, "4") == 0) {
            showRecords();
        } else if (strcmp(input, "5") == 0) {
            showRules();
        } else {
            cout << "Неверный пункт меню.\n";
        }
    }
    cout << "\nВыход из игры.\n";
    return 0;
}
