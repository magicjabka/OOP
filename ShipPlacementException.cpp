#include "ShipPlacementException.h"

ShipPlacementException::ShipPlacementException(const std::string& message)
	: GameException(message) {}