#include "lab_m1/Tema1/Tema1.h"

#include <vector>
#include <iostream>
#include <string>

#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/creator.h"

using namespace std;
using namespace m1;

// Checks if the current build ship is valid
bool Tema1::ValidateShip() {
    int total_count = p1_count + p2_count + p3_count + p4_count + 4;
    if (total_count <= 0 || p3_count >= 0 || p4_count >= 0) {
        return false;
    }
    for (int i = 0; i < 17; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (placedPieces[i][j]) {
                bool isVisited[17][10] = { false };
                if (dfs(i, j, isVisited) == total_count) {
                    return true;
                }
                else {
                    return false;
                }
            }
        }
    }
}

// DFS for ship validation
int Tema1::dfs(int i, int j, bool isVisited[17][10]) {
    //printf("%d %d\n", i, j);
    isVisited[i][j] = true;
    int count = 1;
    if (i > 0 && placedPieces[i - 1][j] && !isVisited[i - 1][j]) {
        count += dfs(i - 1, j, isVisited);
    }
    if (j > 0 && placedPieces[i][j - 1] && !isVisited[i][j - 1]) {
        count += dfs(i, j - 1, isVisited);
    }
    if (i < 16 && placedPieces[i + 1][j] && !isVisited[i + 1][j]) {
        count += dfs(i + 1, j, isVisited);
    }
    if (j < 9 && placedPieces[i][j + 1] && !isVisited[i][j + 1]) {
        count += dfs(i, j + 1, isVisited);
    }
    return count;
}

// "Deletes" a piece 
void Tema1::DeletePiece(int pos, Piece p[]) {
    p[pos].pos.x = -50;
    p[pos].pos.y = -50;
    p[pos].x = -50;
    p[pos].y = -50;
    p[pos].isPlaced = false;
}

// Checks on what grid square the mouse is positioned
glm::vec2 Tema1::GetMouseOnGrid(int mouse_x, int mouse_y) {
    int pos_i = -1, pos_j = -1;

    float grid_space_x = (p1.width - grid.sq.x) / 2;
    float grid_space_y = (p1.height - grid.sq.y) / 2;
    for (float i = grid.start.x + grid.sq.x - grid_space_x; i <= logicSpace.width; i += p1.width) {
        if (i <= mouse_x) {
            pos_i++;
            if (pos_i == 17) {
                break;
            }
        }
        else {
            break;
        }
    }
    for (float j = grid.start.y + grid.sq.y - grid_space_y; j <= logicSpace.height; j += p1.height) {
        if (j <= mouse_y) {
            pos_j++;
            if (pos_j == 9) {
                break;
            }
        }
        else {
            break;
        }
    }
    return glm::vec2(pos_i, pos_j);
}

// Checks if the piece can be deleted
void Tema1::CheckPiece(int pos_x, int pos_y, Piece p[], int& count, int type) {
    if (pos_x > -1 && pos_y > -1 && pos_x < 17 && pos_y < 9 && isOccupied[pos_x][pos_y]) {
        for (int i = 0; i <= count; ++i) {
            if (p[i].pos.x == pos_x && p[i].pos.y == pos_y) {
                isOccupied[pos_x][pos_y] = false;
                placedPieces[pos_x][pos_y] = 0;
                if (type == 2) {
                    isOccupied[pos_x][pos_y - 1] = false;
                }
                if (type == 3) {
                    isOccupied[pos_x][pos_y + 1] = false;
                    isOccupied[pos_x][pos_y + 2] = false;
                }
                if (type == 4) {
                    isOccupied[pos_x][pos_y + 1] = false;
                    isOccupied[pos_x + 1][pos_y + 1] = false;
                    isOccupied[pos_x - 1][pos_y + 1] = false;
                }
                DeletePiece(i, p);
                for (int j = i + 1; j <= count; ++j) {
                    p[j - 1] = p[j];
                }
                DeletePiece(count, p);
                count--;
                break;
            }

        }
    }
}

// Places piece
void Tema1::placePiece(int mouse_x, int mouse_y, Piece p[], int& count, int type) {
    bool condition = false;
    glm::vec2 pos = GetMouseOnGrid(mouse_x, mouse_y);
    int pos_i = pos.x;
    int pos_j = pos.y;
    count++;

    switch (type) {
    case 1:
        isSelected1 = false;
        break;
    case 2:
        condition = pos_j == 0 || isOccupied[pos_i][pos_j - 1];
        isSelected2 = false;
        break;
    case 3:
        isSelected3 = false;
        condition = pos_j >= 7 || isOccupied[pos_i][pos_j + 1] || isOccupied[pos_i][pos_j + 2];
        break;
    case 4:
        condition = pos_i == 0 || pos_i == 16 || pos_j == 8 ||
            isOccupied[pos_i][pos_j + 1] || isOccupied[pos_i + 1][pos_j + 1] || isOccupied[pos_i - 1][pos_j + 1];
        isSelected4 = false;
        break;
    default:
        break;
    }
    p[count].isPlaced = true;
    p[count].isSelected = false;


    if (pos_i == -1 || pos_j == -1 || pos_i == 17 || pos_j == 9 || isOccupied[pos_i][pos_j] || condition) {
        DeletePiece(count, p);
        count--;
        return;
    }
    p[count].pos.x = pos_i;
    p[count].pos.y = pos_j;
    isOccupied[pos_i][pos_j] = true;
    switch (type) {
    case 2:
        isOccupied[pos_i][pos_j - 1] = true;
        break;
    case 3:
        isOccupied[pos_i][pos_j + 1] = true;
        isOccupied[pos_i][pos_j + 2] = true;
        break;
    case 4:
        isOccupied[pos_i][pos_j + 1] = true;
        isOccupied[pos_i + 1][pos_j + 1] = true;
        isOccupied[pos_i - 1][pos_j + 1] = true;
        break;
    default:
        break;
    }
    placedPieces[pos_i][pos_j] = type;
    
}