#include <exception>
#include <iostream>

#include "Game.h"

int main() {
	try {
		Game game;
		game.Run();
	} catch (const std::exception& ex) {
		std::cerr << "Fatal error: " << ex.what() << std::endl;
		return 1;
	}
	return 0;
}