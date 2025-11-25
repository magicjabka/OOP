#ifndef SHIP_PLACEMENT_EXCEPTION_H
#define SHIP_PLACEMENT_EXCEPTION_H

#include <string>
#include "GameException.h"

class ShipPlacementException : public GameException {
public:
	explicit ShipPlacementException(const std::string& message);
};

#endif // SHIP_PLACEMENT_EXCEPTION_H