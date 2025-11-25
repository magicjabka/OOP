#include "GameField.h"

#include "ShipManager.h"
#include "ShipPlacementException.h"
#include "GameException.h"

GameField::GameField(int width, int height)
	: _width(width), _height(height), _cells() {
	if (width <= 0 || height <= 0) {
		throw GameException("Field dimensions must be positive");
	}
	_cells.assign(static_cast<std::size_t>(width * height),
	              Cell{CellStatus::Unknown, -1, -1});
}

GameField::GameField(const GameField& other)
	: _width(other._width),
	  _height(other._height),
	  _cells(other._cells) {}

GameField::GameField(GameField&& other) noexcept
	: _width(other._width),
	  _height(other._height),
	  _cells(std::move(other._cells)) {
	other._width = 0;
	other._height = 0;
}

GameField& GameField::operator=(const GameField& other) {
	if (this != &other) {
		_width = other._width;
		_height = other._height;
		_cells = other._cells;
	}
	return *this;
}

GameField& GameField::operator=(GameField&& other) noexcept {
	if (this != &other) {
		_width = other._width;
		_height = other._height;
		_cells = std::move(other._cells);
		other._width = 0;
		other._height = 0;
	}
	return *this;
}

int GameField::GetWidth() const {
	return _width;
}

int GameField::GetHeight() const {
	return _height;
}

CellStatus GameField::GetCellStatus(int x, int y) const {
	const Cell& cell = At(x, y);
	return cell.visibleStatus;
}

bool GameField::HasShipAt(int x, int y) const {
	const Cell& cell = At(x, y);
	return cell.shipIndex >= 0;
}

void GameField::PlaceShip(ShipManager& manager,
                          std::size_t shipId,
                          int x,
                          int y,
                          Orientation orientation) {
	const Ship& ship = manager.GetShip(shipId);
	const int length = ship.GetLength();

	if (!CanPlaceShip(length, x, y, orientation)) {
		throw ShipPlacementException(
			"Cannot place ship: overlapping or adjacent to another");
	}

	for (int i = 0; i < length; ++i) {
		const int cellX = x + (orientation == Orientation::Horizontal ? i : 0);
		const int cellY = y + (orientation == Orientation::Vertical ? i : 0);
		Cell& cell = At(cellX, cellY);
		cell.shipIndex = static_cast<int>(shipId);
		cell.segmentIndex = i;
	}
}

bool GameField::AttackCell(ShipManager& manager,
                           int x,
                           int y,
                           int damage,
                           bool& outShipJustDestroyed) {
	if (!IsInside(x, y)) {
		throw AttackOutOfBoundsException();
	}
	Cell& cell = At(x, y);
	outShipJustDestroyed = false;

	if (cell.shipIndex >= 0) {
		outShipJustDestroyed = manager.ApplyDamage(
			static_cast<std::size_t>(cell.shipIndex),
			cell.segmentIndex,
			damage);
		cell.visibleStatus = CellStatus::Ship;
		return true;
	}

	cell.visibleStatus = CellStatus::Empty;
	return false;
}

bool GameField::HasShipInArea(int x,
                              int y,
                              int areaWidth,
                              int areaHeight) const {
	for (int dy = 0; dy < areaHeight; ++dy) {
		for (int dx = 0; dx < areaWidth; ++dx) {
			int cx = x + dx;
			int cy = y + dy;
			if (IsInside(cx, cy)) {
				const Cell& cell = At(cx, cy);
				if (cell.shipIndex >= 0) {
					return true;
				}
			}
		}
	}
	return false;
}

void GameField::ExportCells(std::vector<Cell>& out) const {
	out = _cells;
}

void GameField::ImportCells(int width,
                            int height,
                            const std::vector<Cell>& cells) {
	if (width <= 0 || height <= 0) {
		throw GameException("Field dimensions must be positive");
	}
	if (static_cast<int>(cells.size()) != width * height) {
		throw GameException("Invalid cell data size in loaded state");
	}
	_width = width;
	_height = height;
	_cells = cells;
}

bool GameField::IsInside(int x, int y) const {
	return x >= 0 && y >= 0 && x < _width && y < _height;
}

GameField::Cell& GameField::At(int x, int y) {
	if (!IsInside(x, y)) {
		throw AttackOutOfBoundsException();
	}
	return _cells[static_cast<std::size_t>(y * _width + x)];
}

const GameField::Cell& GameField::At(int x, int y) const {
	if (!IsInside(x, y)) {
		throw AttackOutOfBoundsException();
	}
	return _cells[static_cast<std::size_t>(y * _width + x)];
}

bool GameField::CanPlaceShip(int length,
                             int x,
                             int y,
                             Orientation orientation) const {
	for (int i = 0; i < length; ++i) {
		const int cellX = x + (orientation == Orientation::Horizontal ? i : 0);
		const int cellY = y + (orientation == Orientation::Vertical ? i : 0);
		if (!IsInside(cellX, cellY)) {
			return false;
		}
	}

	for (int i = 0; i < length; ++i) {
		const int cellX = x + (orientation == Orientation::Horizontal ? i : 0);
		const int cellY = y + (orientation == Orientation::Vertical ? i : 0);
		for (int dy = -1; dy <= 1; ++dy) {
			for (int dx = -1; dx <= 1; ++dx) {
				const int nx = cellX + dx;
				const int ny = cellY + dy;
				if (IsInside(nx, ny)) {
					const Cell& neighbor = At(nx, ny);
					if (neighbor.shipIndex >= 0) {
						return false;
					}
				}
			}
		}
	}
	return true;
}