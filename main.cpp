#include "Snake.h"
#include <string>

int main(int argc, char* argv[])
{
    Snake game;
    game.Main(argc == 2 && std::string(argv[1]) == "--record");
    return 0;
}
