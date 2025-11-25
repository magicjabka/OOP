#ifndef SHIP_MANAGER_H
#define SHIP_MANAGER_H

#include <memory>
#include <random>
#include <vector>

#include "Ship.h"
#include "GameException.h"

class ShipManager {
public:
	ShipManager();
	explicit ShipManager(const std::vector<int>& shipLengths);

	std::size_t GetShipCount() const;

	Ship& GetShip(std::size_t id);
	const Ship& GetShip(std::size_t id) const;

	bool ApplyDamage(std::size_t shipId, int segmentIndex, int damageAmount);

	bool AreAllShipsDestroyed() const;

	std::size_t GetRandomAliveShipIndex(std::mt19937& rng) const;

	void Reset(const std::vector<int>& shipLengths);

	void ApplySegmentStates(const std::vector<std::vector<SegmentState>>& segmentsStates);

private:
	std::vector<std::unique_ptr<Ship>> _ships;
};

#endif // SHIP_MANAGER_H