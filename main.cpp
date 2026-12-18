/* I feel very sorry if you have to read
 * through this code. In truth i have no fucking
 * idea what im doing, I am coding this shit
 * based on vibes and hope. have fun mate :D
 */

#include <iostream>
#include "source/Game/Game.h"

int main() {
    std::cout << "Starting SchoolLads" << std::endl;
    std::cout << "Version: 0.0.14" << std::endl;
    std::cout << "Initialize game..." << std::endl;

    Game* game = new Game();

    game->run();

    return 0;
}
