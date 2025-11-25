#include "ShipManager.h"

ShipManager::ShipManager() = default;

ShipManager::ShipManager(const std::vector<int>& shipLengths) {
	Reset(shipLengths);
}

std::size_t ShipManager::GetShipCount() const {
	return _ships.size();
}

Ship& ShipManager::GetShip(std::size_t id) {
	if (id >= _ships.size()) {
		throw GameException("Ship id out of range");
	}
	return *(_ships[id]);
}

const Ship& ShipManager::GetShip(std::size_t id) const {
	if (id >= _ships.size()) {
		throw GameException("Ship id out of range");
	}
	return *(_ships[id]);
}

bool ShipManager::ApplyDamage(std::size_t shipId,
                              int segmentIndex,
                              int damageAmount) {
	Ship& ship = GetShip(shipId);
	bool wasDestroyed = ship.IsDestroyed();
	ship.ApplyDamageToSegment(segmentIndex, damageAmount);
	bool isDestroyed = ship.IsDestroyed();
	return !wasDestroyed && isDestroyed;
}

bool ShipManager::AreAllShipsDestroyed() const {
	for (const auto& shipPtr : _ships) {
		if (!shipPtr->IsDestroyed()) {
			return false;
		}
	}
	return true;
}

std::size_t ShipManager::GetRandomAliveShipIndex(std::mt19937& rng) const {
	std::vector<std::size_t> aliveIds;
	for (std::size_t i = 0; i < _ships.size(); ++i) {
		if (!_ships[i]->IsDestroyed()) {
			aliveIds.push_back(i);
		}
	}
	if (aliveIds.empty()) {
		throw GameException("No alive ships");
	}
	std::uniform_int_distribution<std::size_t> dist(0, aliveIds.size() - 1);
	return aliveIds[dist(rng)];
}

void ShipManager::Reset(const std::vector<int>& shipLengths) {
	_ships.clear();
	_ships.reserve(shipLengths.size());
	for (int length : shipLengths) {
		_ships.push_back(std::make_unique<Ship>(length));
	}
}

void ShipManager::ApplySegmentStates(const std::vector<std::vector<SegmentState>>& segmentsStates) {
	if (segmentsStates.size() != _ships.size()) {
		throw GameException("Mismatched ship count in loaded state");
	}
	for (std::size_t i = 0; i < _ships.size(); ++i) {
		_ships[i]->OverrideStates(segmentsStates[i]);
	}
}