#include "reversi.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>

using namespace std;

const int topSize = 10;
const char saveFile[] = "save.txt";
const char recordsFile[] = "records.txt";

// Данные игрока для таблицы рекордов
struct Record {
    char name[nameSize];
    int wins;
};

// Сохраняем имена, текущий ход и поле в файл
void saveGame(Game& game) {
    ofstream file(saveFile);
    if (!file) {
        cout << "Не удалось открыть файл сохранения.\n";
        return;
    }
    file << game.blackName << '\n';
    file << game.whiteName << '\n';
    file << game.currentPlayer << '\n';
    for (int row = 0; row < boardSize; row++) {
        for (int col = 0; col < boardSize; col++) {
            file << game.board[row][col];
        }
        file << '\n';
    }
    file.close();
    if (!file) {
        cout << "Не удалось сохранить игру.\n";
    } else {
        game.saved = true;
        cout << "Игра сохранена.\n";
    }
}

// Читаем данные игры из файла и проверяем их
bool readGame(ifstream& file, Game& game) {
    char turn[nameSize];
    char line[boardSize + 2];
    if (!file.getline(game.blackName, nameSize) ||
        !file.getline(game.whiteName, nameSize) ||
        !file.getline(turn, nameSize)) {
        return false;
    }
    if (!checkName(game.blackName) || !checkName(game.whiteName) ||
        strcmp(game.blackName, game.whiteName) == 0) {
        return false;
    }
    if (strlen(turn) != 1 || (turn[0] != blackPiece && turn[0] != whitePiece)) {
        return false;
    }
    game.currentPlayer = turn[0];
    for (int row = 0; row < boardSize; row++) {
        if (!file.getline(line, boardSize + 2) || strlen(line) != boardSize) {
            return false;
        }
        for (int col = 0; col < boardSize; col++) {
            char cell = line[col];
            if (cell != emptyCell && cell != blackPiece && cell != whitePiece) {
                return false;
            }
            game.board[row][col] = cell;
        }
    }
    // Центральные клетки не могут стать пустыми во время игры
    for (int row = 3; row <= 4; row++) {
        for (int col = 3; col <= 4; col++) {
            if (game.board[row][col] == emptyCell) {
                return false;
            }
        }
    }
    if (!hasMoves(game, blackPiece) && !hasMoves(game, whitePiece)) {
        return false;
    }
    return true;
}

// Загружаем игру, не меняя текущую при ошибке чтения
bool loadGame(Game& game) {
    ifstream file(saveFile);
    if (!file) {
        cout << "Файл сохранения не найден или недоступен.\n";
        return false;
    }
    Game loadedGame = {};
    if (!readGame(file, loadedGame)) {
        cout << "Ошибка в файле сохранения.\n";
        return false;
    }
    loadedGame.active = true;
    loadedGame.saved = true;
    game = loadedGame;
    cout << "Игра загружена.\n";
    return true;
}

// Записываем имя победителя в конец файла рекордов
void addWin(const char name[]) {
    ofstream file(recordsFile, ios::app);
    if (!file) {
        cout << "Не удалось открыть файл рекордов.\n";
        return;
    }
    file << name << '\n';
    file.close();
    if (file) {
        cout << "Результат записан в таблицу рекордов.\n";
    } else {
        cout << "Не удалось записать результат.\n";
    }
}

// Считаем, сколько раз имя встречается в файле
int countWins(const char name[]) {
    ifstream file(recordsFile);
    char line[nameSize];
    int wins = 0;
    while (file.getline(line, nameSize)) {
        if (strcmp(name, line) == 0) {
            wins++;
        }
    }
    return wins;
}

// Проверяем, есть ли игрок в текущем топе
bool inTop(const Record top[], int count, const char name[]) {
    for (int index = 0; index < count; index++) {
        if (strcmp(top[index].name, name) == 0) {
            return true;
        }
    }
    return false;
}

// Добавляем игрока в топ по количеству побед
void addToTop(Record top[], int& count, const char name[], int wins) {
    int place = 0;
    while (place < count && top[place].wins >= wins) {
        place++;
    }
    if (place >= topSize) {
        return;
    }
    if (count < topSize) {
        count++;
    }
    // Сдвигаем игроков ниже, чтобы освободить место
    for (int index = count - 1; index > place; index--) {
        top[index] = top[index - 1];
    }
    copyName(top[place].name, name);
    top[place].wins = wins;
}

// Выводим количество побед с нужным окончанием
void showWinCount(int wins) {
    cout << wins;
    if (wins % 100 >= 11 && wins % 100 <= 14) {
        cout << " побед";
    } else if (wins % 10 == 1) {
        cout << " победа";
    } else if (wins % 10 >= 2 && wins % 10 <= 4) {
        cout << " победы";
    } else {
        cout << " побед";
    }
}

// Собираем и выводим десять лучших игроков
void showRecords() {
    cout << "\nТаблица рекордов\n\n";
    ifstream file(recordsFile);
    Record top[topSize] = {};
    int count = 0;
    char name[nameSize];

    // Для каждого имени считаем все его победы
    while (file.getline(name, nameSize)) {
        if (checkName(name) && !inTop(top, count, name)) {
            int wins = countWins(name);
            addToTop(top, count, name, wins);
        }
    }
    if (count == 0) {
        cout << "Пока нет рекордов.\n";
    }
    for (int index = 0; index < count; index++) {
        cout << index + 1 << ". " << top[index].name << " - ";
        showWinCount(top[index].wins);
        cout << '\n';
    }
}

// Проверяем, есть ли сохраненная игра
bool hasSavedGame() {
    ifstream file(saveFile);
    if (!file) {
        return false;
    }
    Game savedGame = {};
    return readGame(file, savedGame);
}

// Удаляем сохранение законченной партии
void removeSavedGame(Game& game) {
    // Удаляем сохранение этой партии, чтобы не записать победу дважды
    if (game.saved) {
        if (remove(saveFile) != 0) {
            cout << "Не удалось удалить сохранение законченной игры.\n";
        }
        game.saved = false;
    }
}
