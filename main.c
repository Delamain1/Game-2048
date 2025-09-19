#include <stdio.h>
#include <stdlib.h>
#include "k.h"
#include "hof.h"
#include "ui.h"

void render(const struct game game);
void add_random_tile(struct game *game);
bool is_game_won(const struct game game);
bool is_move_possible(const struct game game);
bool update(struct game *game, int dy, int dx);
int load(struct player list[]);
bool save(const struct player list[], const int size);
bool add_player(struct player list[], int *size, const struct player player);

int main(){

    struct game game = {
        .score = 8094,
        .board = {
            {'C', ' ', ' ', 'C'},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        }
    };
    bool result = update(&game, 1, 0);

    render(game);
    is_game_won(game);
    is_move_possible(game);
    add_random_tile(&game);

    if (result){}

    struct player players[10];
    load(players);

    struct player player = {.name = "Bill", .score = 898};
    int size = 7;
    struct player hof[10] = {
        {.score = 1926, .name = "Samuel"},
        {.score = 1610, .name = "John"},
        {.score = 1604, .name = "Jack"},
        {.score = 1523, .name = "Manager"},
        {.score = 1342, .name = "Jack"},
        {.score = 1333, .name = "Manager"},
        {.score = 1054, .name = "Manager"}
    };

    if (add_player(hof, &size, player) == 1){
        if (save(hof, size)){
        }
    }

    return 0;
}