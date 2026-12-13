#include "reversi.h"
#include <iostream>
#include <cstring>

using namespace std;

// Копируем имя в другой массив
void copyName(char result[], const char name[]) {
    int index = 0;
    while (name[index] != '\0') {
        result[index] = name[index];
        index++;
    }
    result[index] = '\0';
}

// Проверяем, что имя не пустое и без пробелов по краям
bool checkName(const char name[]) {
    if (name[0] == '\0' || strcmp(name, "0") == 0) {
        return false;
    }
    int length = static_cast<int>(strlen(name));
    if (name[0] == ' ' || name[length - 1] == ' ') {
        return false;
    }
    for (int index = 0; index < length; index++) {
        if (name[index] == '\t') {
            return false;
        }
    }
    return true;
}

// Возвращаем фишку соперника
char getOpponent(char player) {
    if (player == blackPiece) {
        return whitePiece;
    }
    return blackPiece;
}

// Проверяем границы поля
bool insideBoard(int row, int col) {
    return row >= 0 && row < boardSize && col >= 0 && col < boardSize;
}

// Расставляем фишки для новой игры
void startGame(Game& game, const char blackName[], const char whiteName[]) {
    for (int row = 0; row < boardSize; row++) {
        for (int col = 0; col < boardSize; col++) {
            game.board[row][col] = emptyCell;
        }
    }
    game.board[3][3] = whitePiece;
    game.board[3][4] = blackPiece;
    game.board[4][3] = blackPiece;
    game.board[4][4] = whitePiece;
    copyName(game.blackName, blackName);
    copyName(game.whiteName, whiteName);
    game.currentPlayer = blackPiece;
    game.active = true;
    game.saved = false;
}

// Считаем фишки, которые можно перевернуть в одном направлении
int countDirection(const Game& game, int row, int col, char player,
                   int rowStep, int colStep) {
    int nextRow = row + rowStep;
    int nextCol = col + colStep;
    int count = 0;
    char opponent = getOpponent(player);

    // Идем по фишкам соперника до конца ряда
    while (insideBoard(nextRow, nextCol) &&
           game.board[nextRow][nextCol] == opponent) {
        count++;
        nextRow += rowStep;
        nextCol += colStep;
    }

    // Ряд должен заканчиваться нашей фишкой
    if (insideBoard(nextRow, nextCol) &&
        game.board[nextRow][nextCol] == player) {
        return count;
    }
    return 0;
}

// Проверяем, можно ли поставить фишку в клетку
bool checkMove(const Game& game, int row, int col, char player) {
    if (!insideBoard(row, col) || game.board[row][col] != emptyCell) {
        return false;
    }

    // Перебираем восемь направлений от клетки
    for (int rowStep = -1; rowStep <= 1; rowStep++) {
        for (int colStep = -1; colStep <= 1; colStep++) {
            if (rowStep != 0 || colStep != 0) {
                if (countDirection(game, row, col, player, rowStep, colStep) > 0) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Ставим фишку и переворачиваем фишки соперника
void makeMove(Game& game, int row, int col) {
    char player = game.currentPlayer;
    game.board[row][col] = player;

    // Проверяем все направления, а не только первое подходящее
    for (int rowStep = -1; rowStep <= 1; rowStep++) {
        for (int colStep = -1; colStep <= 1; colStep++) {
            if (rowStep != 0 || colStep != 0) {
                int count = countDirection(game, row, col, player, rowStep, colStep);
                for (int step = 1; step <= count; step++) {
                    game.board[row + step * rowStep][col + step * colStep] = player;
                }
            }
        }
    }
}

// Проверяем, есть ли у игрока хотя бы один ход
bool hasMoves(const Game& game, char player) {
    for (int row = 0; row < boardSize; row++) {
        for (int col = 0; col < boardSize; col++) {
            if (checkMove(game, row, col, player)) {
                return true;
            }
        }
    }
    return false;
}

// Считаем фишки одного цвета
int countPieces(const Game& game, char player) {
    int count = 0;
    for (int row = 0; row < boardSize; row++) {
        for (int col = 0; col < boardSize; col++) {
            if (game.board[row][col] == player) {
                count++;
            }
        }
    }
    return count;
}

// Выводим количество фишек с нужным окончанием
void showPieceCount(int count) {
    cout << count;
    if (count % 100 >= 11 && count % 100 <= 14) {
        cout << " фишек";
    } else if (count % 10 == 1) {
        cout << " фишка";
    } else if (count % 10 >= 2 && count % 10 <= 4) {
        cout << " фишки";
    } else {
        cout << " фишек";
    }
}

// Выводим горизонтальную границу поля
void showLine() {
    cout << "\033[32m   +";
    for (int col = 0; col < boardSize; col++) {
        cout << "---+";
    }
    cout << "\033[0m\n";
}

// Выводим игровое поле
void showBoard(const Game& game, bool showMoves) {
    cout << "\n\033[93m     A   B   C   D   E   F   G   H\033[0m\n";
    showLine();
    for (int row = 0; row < boardSize; row++) {
        cout << "\033[93m " << row + 1 << "\033[32m |";
        for (int col = 0; col < boardSize; col++) {
            char cell = game.board[row][col];
            if (cell == emptyCell) {
                cell = ' ';
                if (showMoves && checkMove(game, row, col, game.currentPlayer)) {
                    cell = '*';
                }
            }
            cout << "\033[97m " << cell << " \033[32m|";
        }
        cout << "\033[0m\n";
        showLine();
    }
}

// Выводим имена и счет игроков
void showScore(const Game& game) {
    cout << '\n' << game.blackName << " (X - черный): ";
    showPieceCount(countPieces(game, blackPiece));
    cout << '\n' << game.whiteName << " (O - белый): ";
    showPieceCount(countPieces(game, whitePiece));
    cout << '\n';
}

// Выводим имя игрока, который сейчас ходит
void showPlayer(const Game& game) {
    cout << "\nХод игрока ";
    if (game.currentPlayer == blackPiece) {
        cout << game.blackName;
    } else {
        cout << game.whiteName;
    }
    cout << '\n';
}

// Выводим координаты доступных ходов
void showMoves(const Game& game) {
    cout << "Доступные ходы:";
    for (int row = 0; row < boardSize; row++) {
        for (int col = 0; col < boardSize; col++) {
            if (checkMove(game, row, col, game.currentPlayer)) {
                cout << ' ' << static_cast<char>('A' + col) << row + 1;
            }
        }
    }
    cout << '\n';
}

// Переводим координаты в индексы массива
bool readMove(const char text[], int& row, int& col) {
    if (strlen(text) != 2) {
        return false;
    }
    if (text[0] >= 'A' && text[0] <= 'H') {
        col = text[0] - 'A';
    } else if (text[0] >= 'a' && text[0] <= 'h') {
        col = text[0] - 'a';
    } else {
        return false;
    }
    if (text[1] < '1' || text[1] > '8') {
        return false;
    }
    row = text[1] - '1';
    return true;
}

// Пропускаем ход, если игрок не может поставить фишку
void skipTurn(Game& game) {
    cout << '\n';
    if (game.currentPlayer == blackPiece) {
        cout << game.blackName;
    } else {
        cout << game.whiteName;
    }
    cout << " пропускает ход, так как нет доступных ходов.\n";
    game.currentPlayer = getOpponent(game.currentPlayer);
}
