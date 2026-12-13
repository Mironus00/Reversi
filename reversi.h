#pragma once

const int boardSize = 8;
const int nameSize = 80;
const char emptyCell = '.';
const char blackPiece = 'X';
const char whitePiece = 'O';

// Данные текущей игры
struct Game {
    char board[boardSize][boardSize];
    char blackName[nameSize];
    char whiteName[nameSize];
    char currentPlayer;
    bool active;
    bool saved;
};

// Функции поля и правил игры
void copyName(char result[], const char name[]);
bool checkName(const char name[]);
char getOpponent(char player);
void startGame(Game& game, const char blackName[], const char whiteName[]);
bool checkMove(const Game& game, int row, int col, char player);
void makeMove(Game& game, int row, int col);
bool hasMoves(const Game& game, char player);
int countPieces(const Game& game, char player);
void showBoard(const Game& game, bool showMoves);
void showScore(const Game& game);
void showPlayer(const Game& game);
void showMoves(const Game& game);
bool readMove(const char text[], int& row, int& col);
void skipTurn(Game& game);

// Функции сохранения и рекордов
void saveGame(Game& game);
bool loadGame(Game& game);
bool hasSavedGame();
void removeSavedGame(Game& game);
void addWin(const char name[]);
void showRecords();
