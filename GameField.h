#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include <vector>

#include "Types.h"
#include "AttackOutOfBoundsException.h"

class ShipManager;

class GameField {
public:
	struct Cell {
		CellStatus visibleStatus;
		int shipIndex;
		int segmentIndex;
	};

	GameField(int width, int height);
	GameField(const GameField& other);
	GameField(GameField&& other) noexcept;

	GameField& operator=(const GameField& other);
	GameField& operator=(GameField&& other) noexcept;

	int GetWidth() const;
	int GetHeight() const;

	CellStatus GetCellStatus(int x, int y) const;
	bool HasShipAt(int x, int y) const;

	void PlaceShip(ShipManager& manager,
	               std::size_t shipId,
	               int x,
	               int y,
	               Orientation orientation);

	bool AttackCell(ShipManager& manager,
	                int x,
	                int y,
	                int damage,
	                bool& outShipJustDestroyed);

	bool HasShipInArea(int x,
	                   int y,
	                   int areaWidth,
	                   int areaHeight) const;

	void ExportCells(std::vector<Cell>& out) const;
	void ImportCells(int width, int height, const std::vector<Cell>& cells);

private:
	int _width;
	int _height;
	std::vector<Cell> _cells;

	bool IsInside(int x, int y) const;

	Cell& At(int x, int y);
	const Cell& At(int x, int y) const;

	bool CanPlaceShip(int length,
	                  int x,
	                  int y,
	                  Orientation orientation) const;
};

#endif // GAME_FIELD_H