#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <windows.h>

#define HEIGHT 30
#define WIDTH HEIGHT*2

#define ALIVE 1
#define DEAD 0

int grid[HEIGHT][WIDTH] = {0};

void display_grid(){
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == ALIVE) printf("█");
            else printf("░");
        }
        printf("\n");
    }
}

void seed_grid(){
    float value;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++){
            value = (float)rand() / (float)RAND_MAX;
            if (value < 0.5) grid[i][j] = 0;
            else grid[i][j] = 1;
        }
    }
}

int imod(int a, int b){
    return (a % b + b) % b;
}

void calculate_next_grid(){
    int next_grid[HEIGHT][WIDTH] = {0};
    int alive_counter;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            alive_counter = 0;

            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    if (grid[imod(i + k, HEIGHT)][imod(j + l, WIDTH)] == ALIVE && !(k == 0 && l == 0)) alive_counter++;
                }
            }

            if (grid[i][j] == DEAD){
                if (alive_counter == 3) next_grid[i][j] = ALIVE;
                else next_grid[i][j] = DEAD;
            }
            if (grid[i][j] == ALIVE){
                if (alive_counter < 2 || alive_counter > 3) next_grid[i][j] = DEAD;
                else next_grid[i][j] = ALIVE;
            }

        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = next_grid[i][j];
        }
    }
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    srand(time(NULL));
    seed_grid();
    display_grid();

    printf("\033[2J");

    for (;;){
        usleep(25000);
        calculate_next_grid();
        printf("\033[H");
        display_grid();
        fflush(stdout);
    }

    return 0;
}
