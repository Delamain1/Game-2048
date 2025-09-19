#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "hof.h"

int load(struct player list[]){
    FILE *file = fopen("score", "r+");

    if (file == NULL){
        return -1;
    }
    int length = 0;
    char for_name[30];

    while (length < 10 && fscanf(file, "%s %d", list[length].name, &list[length].score) == 2){
        length++;
    }
    int tmp = length;

    for (int i = tmp - 1; i >= 0; i--){
        for (int j = 0; j < i; j++){
            if (list[j + 1].score > list[j].score){

                tmp = list[j].score;
                strcpy(for_name, list[j].name);

                list[j].score = list[j + 1].score;
                strcpy(list[j].name, list[j + 1].name);

                list[j + 1].score = tmp;
                strcpy(list[j + 1].name, for_name);
            }
        }
    }
    fclose(file);
    return length;
}

bool save(const struct player list[], const int size){
    FILE *file = fopen("score", "r+");
    if (!file){
        return false;
    }

    int tmp = size;
    for (int i = 0; i < tmp; i++){
        fprintf(file, "%s %d\n", list[i].name, list[i].score);
    }

    fclose(file);
    return true;
}

bool add_player(struct player list[], int *size, const struct player player){
    int tmp = *size;

    for (int i = 0; i < *size; i++){
        if (player.score >= list[i].score){
            tmp = i;
            break;
        }
    }

    if (tmp == 10){
        return false;
    }

    if (*size < 10){
        *size += 1;
    }
    for (int i = *size - 1; i > tmp; i--){
        strcpy(list[i].name, list[i - 1].name);
        list[i].score = list[i - 1].score;
    }
    strcpy(list[tmp].name, player.name);
    list[tmp].score = player.score;

    return true;
}