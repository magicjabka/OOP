#include <iostream>

#include "GameState.h"
#include "FileIOException.h"

GameState::GameState()
	: _round(1),
	  _isPlayerTurn(true),
	  _isNextAttackDoubleDamage(false),
	  _fieldWidth(0),
	  _fieldHeight(0),
	  _playerShipLengths(),
	  _playerShipSegmentStates(),
	  _enemyShipLengths(),
	  _enemyShipSegmentStates(),
	  _playerFieldCells(),
	  _enemyFieldCells(),
	  _abilityKinds() {}

int GameState::GetRound() const {
	return _round;
}

bool GameState::IsPlayerTurn() const {
	return _isPlayerTurn;
}

bool GameState::IsNextAttackDoubleDamage() const {
	return _isNextAttackDoubleDamage;
}

int GameState::GetFieldWidth() const {
	return _fieldWidth;
}

int GameState::GetFieldHeight() const {
	return _fieldHeight;
}

const std::vector<int>& GameState::GetPlayerShipLengths() const {
	return _playerShipLengths;
}

const std::vector<std::vector<SegmentState>>& GameState::GetPlayerShipSegmentStates() const {
	return _playerShipSegmentStates;
}

const std::vector<int>& GameState::GetEnemyShipLengths() const {
	return _enemyShipLengths;
}

const std::vector<std::vector<SegmentState>>& GameState::GetEnemyShipSegmentStates() const {
	return _enemyShipSegmentStates;
}

const std::vector<GameField::Cell>& GameState::GetPlayerFieldCells() const {
	return _playerFieldCells;
}

const std::vector<GameField::Cell>& GameState::GetEnemyFieldCells() const {
	return _enemyFieldCells;
}

const std::vector<AbilityKind>& GameState::GetAbilityKinds() const {
	return _abilityKinds;
}

void GameState::SetMeta(int round,
                        bool isPlayerTurn,
                        bool nextAttackDouble,
                        int fieldWidth,
                        int fieldHeight) {
	_round = round;
	_isPlayerTurn = isPlayerTurn;
	_isNextAttackDoubleDamage = nextAttackDouble;
	_fieldWidth = fieldWidth;
	_fieldHeight = fieldHeight;
}

void GameState::SetPlayerShips(const std::vector<int>& lengths,
                               const std::vector<std::vector<SegmentState>>& segments) {
	_playerShipLengths = lengths;
	_playerShipSegmentStates = segments;
}

void GameState::SetEnemyShips(const std::vector<int>& lengths,
                              const std::vector<std::vector<SegmentState>>& segments) {
	_enemyShipLengths = lengths;
	_enemyShipSegmentStates = segments;
}

void GameState::SetPlayerFieldCells(const std::vector<GameField::Cell>& cells) {
	_playerFieldCells = cells;
}

void GameState::SetEnemyFieldCells(const std::vector<GameField::Cell>& cells) {
	_enemyFieldCells = cells;
}

void GameState::SetAbilityKinds(const std::vector<AbilityKind>& kinds) {
	_abilityKinds = kinds;
}

void GameState::Save(std::ostream& os) const {
	os << _round << ' ' << _isPlayerTurn << ' ' << _isNextAttackDoubleDamage << '\n';
	os << _fieldWidth << ' ' << _fieldHeight << '\n';

	os << _playerShipLengths.size() << '\n';
	for (std::size_t i = 0; i < _playerShipLengths.size(); ++i) {
		os << _playerShipLengths[i] << ' ';
		const auto& segments = _playerShipSegmentStates[i];
		os << segments.size();
		for (SegmentState state : segments) {
			os << ' ' << static_cast<int>(state);
		}
		os << '\n';
	}

	os << _enemyShipLengths.size() << '\n';
	for (std::size_t i = 0; i < _enemyShipLengths.size(); ++i) {
		os << _enemyShipLengths[i] << ' ';
		const auto& segments = _enemyShipSegmentStates[i];
		os << segments.size();
		for (SegmentState state : segments) {
			os << ' ' << static_cast<int>(state);
		}
		os << '\n';
	}

	os << _playerFieldCells.size() << '\n';
	for (const auto& cell : _playerFieldCells) {
		os << static_cast<int>(cell.visibleStatus) << ' '
		   << cell.shipIndex << ' '
		   << cell.segmentIndex << '\n';
	}

	os << _enemyFieldCells.size() << '\n';
	for (const auto& cell : _enemyFieldCells) {
		os << static_cast<int>(cell.visibleStatus) << ' '
		   << cell.shipIndex << ' '
		   << cell.segmentIndex << '\n';
	}

	os << _abilityKinds.size() << '\n';
	for (AbilityKind kind : _abilityKinds) {
		os << static_cast<int>(kind) << ' ';
	}
	os << '\n';
}

void GameState::Load(std::istream& is) {
	int round = 0;
	bool isPlayerTurn = true;
	bool nextAttackDouble = false;
	if (!(is >> round >> isPlayerTurn >> nextAttackDouble)) {
		throw FileIOException("Corrupted save file (meta)");
	}
	int width = 0;
	int height = 0;
	if (!(is >> width >> height)) {
		throw FileIOException("Corrupted save file (field size)");
	}
	_round = round;
	_isPlayerTurn = isPlayerTurn;
	_isNextAttackDoubleDamage = nextAttackDouble;
	_fieldWidth = width;
	_fieldHeight = height;

	std::size_t playerShipCount = 0;
	if (!(is >> playerShipCount)) {
		throw FileIOException("Corrupted save file (player ship count)");
	}
	_playerShipLengths.assign(playerShipCount, 0);
	_playerShipSegmentStates.assign(playerShipCount, std::vector<SegmentState>());
	for (std::size_t i = 0; i < playerShipCount; ++i) {
		int length = 0;
		std::size_t segCount = 0;
		if (!(is >> length >> segCount)) {
			throw FileIOException("Corrupted save file (player ship)");
		}
		_playerShipLengths[i] = length;
		_playerShipSegmentStates[i].resize(segCount);
		for (std::size_t j = 0; j < segCount; ++j) {
			int stateInt = 0;
			if (!(is >> stateInt)) {
				throw FileIOException("Corrupted save file (player ship segment)");
			}
			_playerShipSegmentStates[i][j] = SegmentStateFromInt(stateInt);
		}
	}

	std::size_t enemyShipCount = 0;
	if (!(is >> enemyShipCount)) {
		throw FileIOException("Corrupted save file (enemy ship count)");
	}
	_enemyShipLengths.assign(enemyShipCount, 0);
	_enemyShipSegmentStates.assign(enemyShipCount, std::vector<SegmentState>());
	for (std::size_t i = 0; i < enemyShipCount; ++i) {
		int length = 0;
		std::size_t segCount = 0;
		if (!(is >> length >> segCount)) {
			throw FileIOException("Corrupted save file (enemy ship)");
		}
		_enemyShipLengths[i] = length;
		_enemyShipSegmentStates[i].resize(segCount);
		for (std::size_t j = 0; j < segCount; ++j) {
			int stateInt = 0;
			if (!(is >> stateInt)) {
				throw FileIOException("Corrupted save file (enemy ship segment)");
			}
			_enemyShipSegmentStates[i][j] = SegmentStateFromInt(stateInt);
		}
	}

	std::size_t playerCellCount = 0;
	if (!(is >> playerCellCount)) {
		throw FileIOException("Corrupted save file (player field size)");
	}
	_playerFieldCells.clear();
	_playerFieldCells.resize(playerCellCount);
	for (std::size_t i = 0; i < playerCellCount; ++i) {
		int statusInt = 0;
		int shipIndex = 0;
		int segmentIndex = 0;
		if (!(is >> statusInt >> shipIndex >> segmentIndex)) {
			throw FileIOException("Corrupted save file (player field cell)");
		}
		CellStatus status = CellStatusFromInt(statusInt);
		_playerFieldCells[i] = GameField::Cell{status, shipIndex, segmentIndex};
	}

	std::size_t enemyCellCount = 0;
	if (!(is >> enemyCellCount)) {
		throw FileIOException("Corrupted save file (enemy field size)");
	}
	_enemyFieldCells.clear();
	_enemyFieldCells.resize(enemyCellCount);
	for (std::size_t i = 0; i < enemyCellCount; ++i) {
		int statusInt = 0;
		int shipIndex = 0;
		int segmentIndex = 0;
		if (!(is >> statusInt >> shipIndex >> segmentIndex)) {
			throw FileIOException("Corrupted save file (enemy field cell)");
		}
		CellStatus status = CellStatusFromInt(statusInt);
		_enemyFieldCells[i] = GameField::Cell{status, shipIndex, segmentIndex};
	}

	std::size_t abilityCount = 0;
	if (!(is >> abilityCount)) {
		throw FileIOException("Corrupted save file (abilities count)");
	}
	_abilityKinds.clear();
	_abilityKinds.reserve(abilityCount);
	for (std::size_t i = 0; i < abilityCount; ++i) {
		int kindInt = 0;
		if (!(is >> kindInt)) {
			throw FileIOException("Corrupted save file (ability entry)");
		}
		_abilityKinds.push_back(AbilityKindFromInt(kindInt));
	}
}

SegmentState GameState::SegmentStateFromInt(int value) {
	switch (value) {
		case 0: return SegmentState::Intact;
		case 1: return SegmentState::Damaged;
		case 2: return SegmentState::Destroyed;
		default:
			throw FileIOException("Invalid segment state value");
	}
}

CellStatus GameState::CellStatusFromInt(int value) {
	switch (value) {
		case 0: return CellStatus::Unknown;
		case 1: return CellStatus::Empty;
		case 2: return CellStatus::Ship;
		default:
			throw FileIOException("Invalid cell status value");
	}
}

AbilityKind GameState::AbilityKindFromInt(int value) {
	switch (value) {
		case 0: return AbilityKind::DoubleDamage;
		case 1: return AbilityKind::Scanner;
		case 2: return AbilityKind::Bombardment;
		default:
			throw FileIOException("Invalid ability kind value");
	}
}

std::ostream& operator<<(std::ostream& os, const GameState& state) {
	state.Save(os);
	return os;
}

std::istream& operator>>(std::istream& is, GameState& state) {
	state.Load(is);
	return is;
}