#ifndef GOOSPACE_H_INCLUDED
#define GOOSPACE_H_INCLUDED

#include <cstdlib>

namespace GooSpace{
//define types for game rows and world
typedef int* GameRow;
typedef GameRow* GameWorld;

//Enumeration for different entities in the game
enum GameEntity{
SPACE, // ' ' - Empty space
PLAYER, // 'P' - player charecter
OCCUPIED, // 'O' - Occupied square
GOO // 'G' - Grey goo
};

//Enumeration for status
enum StatusCode{
SUCCESS,
ERROR_CAPACITY,
ERROR_CONVERSION,
ERROR_CMD_ARG_COUNT
};

//FUNCTION DECLARATION
int ranged_random(int int_min, int int_max);
void make_world(GameWorld& world, int rows, int cols);
void initialize_world(GameWorld world, int rows, int cols);
void place_player(GameWorld world, int rows, int cols, int& player_row, int& player_col);
void place_goo(GameWorld world, int rows, int cols);
void show_world(GameWorld world, int rows, int cols);
void free_world(GameWorld& world, int rows);
void process_game(GameWorld world, int rows, int cols, int& player_row, int& player_col, int& goo_pause);
bool check_win_condition(int player_row, int player_col, int rows, int cols);



}



#endif // GOOSPACE_H_INCLUDED
