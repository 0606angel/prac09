#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include "GOOSPACE.H"

using namespace std;
using namespace GooSpace;

int main(int argc, char* argv[])
{
    //check command line arguments
    if(argc != 3){
        cout << "usage: " << argv[0] << "<rows> <rows>" << endl;
        return ERROR_CMD_ARG_COUNT;
    }

    //Convert arguments to integers
    int rows = atoi(argv[1]);
    int cols = atoi(argv[2]);
    if(rows <= 0 || cols <= 0){
        cerr << "Error: dimensions must be positive int" << endl;
        return ERROR_CONVERSION;
    }

    //validate input
    //const MAX_SIZE = 50;
    if(rows > 50 || cols > 50){
        cout << "number" << endl;
        return ERROR_CAPACITY;

    }

    //initialize random number generator
    srand(time(0));

    //create game world
    GameWorld world = nullptr;
    make_world(world, rows, cols);
    initialize_world(world, rows, cols);

    //initialize world
    //initialize_world(world, rows, cols);
    initialize_world( world, rows,  cols);

    //place palyer
    int player_row, player_col;
    place_player(world, rows, cols, player_row, player_col );

    //place goo
    place_goo(world, rows, cols);

    //initialize goo pause counter
    int goo_pause = 0;

    // start game
    process_game(world, rows, cols, player_row, player_col, goo_pause);

    //clean up
    free_world(world, rows);

    return SUCCESS;
}
