#include <stdlib.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "k.h"

void add_random_tile(struct game *game){
    int row, col;
    do{
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (game->board[row][col] != ' ');

    if (rand() % 2 == 0){
        game->board[row][col] = 'A';
    }
    else{
        game->board[row][col] = 'B';
    }
}

bool is_game_won(const struct game game){
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            if (game.board[i][j] == 75){
                return true;
            }
        }
    }
    return false;
}

bool is_move_possible(const struct game game){
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            if (game.board[i][j] == 32){
                return true;
            }
            if (game.board[i][j] == game.board[i][j + 1] && j != 3){
                printf("i = %d j = %d", i,j);
                return true;
            }
            if (game.board[i][j] == game.board[i + 1][j] && i != 3){
                return true;
            }
        }
    }
    return false;
}

bool update(struct game *game, int dy, int dx){
    if (dy != 0 && dx != 0){
        return false;
    }
    if (dx == 1){
        for (int i = 0; i < 4; i++){
            for (int j = 3; j > 0; j--){
                if (game->board[i][j] == 32 && game->board[i][j - 1] != 32){
                    game->board[i][j] = game->board[i][j - 1];
                    game->board[i][j - 1] = 32;
                    i = 0;
                }
            }
        }

        for (int i = 0; i < 4; i++){
            for (int j = 3; j > 0; j--){
                if (game->board[i][j] == game->board[i][j - 1] && game->board[i][j - 1] != 32){
                    game->board[i][j] = game->board[i][j - 1] + 1;
                    game->board[i][j - 1] = 32;
                    game->score += (int)pow(2, game->board[i][j] - 64);
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 3; j > 0; j--){
                if (game->board[i][j] == 32 && game->board[i][j - 1] != 32){
                    game->board[i][j] = game->board[i][j - 1];
                    game->board[i][j - 1] = 32;
                    // j--;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 3; j > 0; j--){
                if (game->board[i][j] == 32 && game->board[i][j - 1] != 32){
                    game->board[i][j] = game->board[i][j - 1];
                    game->board[i][j - 1] = 32;
                    // j--;
                }
            }
        }
        return true;
    }

    if (dx == -1){
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[i][j] == 32 && game->board[i][j + 1] != 32){
                    game->board[i][j] = game->board[i][j + 1];
                    game->board[i][j + 1] = 32;
                    i = 0;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[i][j] == game->board[i][j + 1] && game->board[i][j + 1] != 32){
                    game->board[i][j] = game->board[i][j + 1] + 1;
                    game->board[i][j + 1] = 32;
                    game->score += (int)pow(2, game->board[i][j] - 64);
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[i][j] == 32 && game->board[i][j + 1] != 32){
                    game->board[i][j] = game->board[i][j + 1];
                    game->board[i][j + 1] = 32;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[i][j] == 32 && game->board[i][j + 1] != 32){
                    game->board[i][j] = game->board[i][j + 1];
                    game->board[i][j + 1] = 32;
                }
            }
        }
        return true;
    }

    if (dy == -1){
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j][i] == 32 && game->board[j + 1][i] != 32){
                    game->board[j][i] = game->board[j + 1][i];
                    game->board[j + 1][i] = 32;
                    i = 0;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j][i] == game->board[j + 1][i] && game->board[j][i] != 32){
                    game->board[j][i] = game->board[j + 1][i] + 1;
                    game->board[j + 1][i] = 32;
                    game->score += (int)pow(2, game->board[j][i] - 64);
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j][i] == 32 && game->board[j + 1][i] != 32){
                    game->board[j][i] = game->board[j + 1][i];
                    game->board[j + 1][i] = 32;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j][i] == 32 && game->board[j + 1][i] != 32){
                    game->board[j][i] = game->board[j + 1][i];
                    game->board[j + 1][i] = 32;
                }
            }
        }
        return true;
    }

    if (dy == 1){
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j + 1][i] == 32 && game->board[j][i] != 32){
                    game->board[j + 1][i] = game->board[j][i];
                    game->board[j][i] = 32;
                    i = 0;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 3; j > 0; j--){
                if (game->board[j][i] == game->board[j - 1][i] && game->board[j - 1][i] != 32){
                    game->board[j][i] = game->board[j - 1][i] + 1;
                    game->board[j - 1][i] = 32;
                    game->score += (int)pow(2, game->board[j][i] - 64);
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j + 1][i] == 32 && game->board[j][i] != 32){
                    game->board[j + 1][i] = game->board[j][i];
                    game->board[j][i] = 32;
                }
            }
        }
        for (int i = 0; i < 4; i++){
            for (int j = 0; j < 3; j++){
                if (game->board[j + 1][i] == 32 && game->board[j][i] != 32){
                    game->board[j + 1][i] = game->board[j][i];
                    game->board[j][i] = 32;
                }
            }
        }
        return true;
    }

    return false;
}