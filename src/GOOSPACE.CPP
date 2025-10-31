#include <iostream>
#include <cstdlib>
#include <ctime>
#include "GOOSPACE.H"

using namespace std;
namespace GooSpace{
//generate random number in range
int ranged_random(int int_min, int int_max){
return rand() % (int_min - int_max + 1) + int_min;
}

//allocate memory for world
void make_world(GameWorld& world, int rows, int cols){
for(int i = 0; i < rows; ++i){
    for(int j = 0; j < cols; ++j){
        //12% chance of being occupied
        world[i][j] = (ranged_random(1, 100) <= 12) ? OCCUPIED : SPACE;

    }
}
}

// PLACE PLAYER 2 SQUARES FROM CENTER
void place_player(GameWorld world, int rows, int cols, int& player_row, int& player_col){
int center_row = rows / 2;
int center_col = cols / 2;

//find a valid position 2 squares from center
while(true){
    int r = center_row + ranged_random(-2, 2);
    int c = center_col + ranged_random(-2, 2);

    //ensure position is valid and noot the center
    if(r >= && r < rows && c >= 0 && c < cols && !(r == center_row && c == center_col) && world[r][c] == SPACE){
        player_row = r;
        player_col = c;
        world[r][c] = PLAYER;
        return;
    }
}
}

//place goo in center
void place_goo(GameWorld world, int rows, int cols){
int center_row = rows / 2;
int center_col = cols / 2;
world[center_row][center_col] = GOO;

}

//display the game world
void show_world(GameWorld world, int rows, int cols){
for(int i = 0; i < rows; ++i){
    for(int j = 0; j < cols; ++j){
        switch(world[i][j]){
    case SPACE: cout << " "; break;
    case PLAYER: cout << "P"; break;
    case OCCUPIED: cout << "O"; break;
    case GOO: cout << "G"; break;


        }
        cout << " ";
    }
    cout << endl;
}
}

//free memory
void free_world(GameWorld& world, int rows){
for(int i = 0; i < rows; ++i){
    delete[] world[i];
}
delete[] world;
}

//check if player has won(reached edge
bool check_win_condition(int player_row, int player_col, int rows, int cols){
return (player_row == 0 || player_row == rows - 1 || player_col == 0 || player_col == cols - 1);

}

//main game loop
void process_game(GameWorld world, int rows, int cols, int& player_row, int& player_col, int& goo_pause){
char move;
bool gameOver = false;
 while(!gameOver){
    system("cls");
    cout << "grey goo simulation " << endl;
    show_world(world, rows, cols);

    //check win condition
    if(check_win_condition(player_row, player_col, rows, cols)){
        cout << "VICTORRY! YOU ESCAPED THE GREY GOO" << endl;
        return;
    }

    //player movement menu
    cout << "GOO GAME" << endl;
    cout << "W: UP" << endl;
    cout << "S: DOWN" << endl;
    cout << "A: LEFT" << endl;
    cout << "D: RIGHT" << endl;
    cout << "Q: QUIT" << endl;

    cin >> move;
    move = tolower(move);
    int new_row = player_row;
    int new_col = player_col;

    switch(move){
    case 'w': new_row--; break; //up
    case 's': new_row++; break; // down
    case 'a': new_col--; break; // left
    case 'd': new_col++; break; // right
    case 'q':
        cout << "game quit. the grey goo consuumes all..." << endl;
        return;
    default:
        cout << "invalid move" << endl;
        continue;
    }
    //check if move is valid
    if(new_row < 0 || new_row >= rows || new_col < 0 || new_col >= cols){
        cout << "can't move outside world" << endl;
        continue;

    }

    if(world[new_row][new_col] == OCCUPIED){
        cout << "can't move into an occupied square" << endl;
        continue;
    }

    if(world[new_row][new_col] == GOO){
        cout << "DEFEAT! the grey has consumed you" << endl;
        return;
    }

    //move player
    world[player_row][player_col] = SPACE;
    player_row = new_row;
    player_col = new_col;
    world[player_col][player_col] = PLAYER;

    //GOO SPREAD
    if(goo_pause > 0){
        goo_pause--;
        continue;
    }

    //check goo spread
    bool goo_spread = false;
    GameWorld new_Goo = nullptr;
    make_world(new_Goo, rows, cols);

    //copy current state
    for(int i = 0; i < rows; ++i){
        for(int j = 0; j < cols; ++j){
                new_Goo[i][j] = world[i][j];

        }
    }

    //spread goo to adjacent square with 20% chance
    for(int i = 0; i < rows; ++i){
        for(int j = 0; j < cols; ++j){
            if(world[i][j] == GOO){
                //check all 8 directions
                for(int dir = -1; dir <= 1; dir++){
                    for(int dj = - 1; dj <= 1; dj++){
                        if(dir == 0 && dj == 0) continue; // skip center

                        int ni = i + dir;
                        int nj = j + dj;

                        if(ni >= 0 && ni < rows && nj >= 0 && nj < cols){
                            if(world[ni][nj] != GOO && ranged_random(1, 100) <= 20){
                                if(world[ni][nj] != SPACE){
                                    //hit non empty square, pause goo
                                    goo_pause = ranged_random(1, 3);
                                    goo_spread = true;
                                }else{
                                new_Goo[ni][nj] = GOO;
                                goo_spread  = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    //update world if goo spread
    if(goo_spread){
       for(int i = 0; i < rows; ++i){
        for(int j = 0; j < cols; ++j){
            world[i][j] = new_Goo[i][j];
        }
       }

       //check if player was consumed by goo
       if(world[player_row][player_col] == GOO){
        cout<< "Defeat; the grey has consumed you" << endl;
        free_world(new_Goo, rows);
        return;
       }
    }
    free_world(new_Goo, rows);

 }


}


}
