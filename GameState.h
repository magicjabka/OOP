#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <iosfwd>
#include <vector>

#include "Types.h"
#include "GameField.h"

class GameState {
public:
	GameState();

	int GetRound() const;
	bool IsPlayerTurn() const;
	bool IsNextAttackDoubleDamage() const;
	int GetFieldWidth() const;
	int GetFieldHeight() const;

	const std::vector<int>& GetPlayerShipLengths() const;
	const std::vector<std::vector<SegmentState>>& GetPlayerShipSegmentStates() const;

	const std::vector<int>& GetEnemyShipLengths() const;
	const std::vector<std::vector<SegmentState>>& GetEnemyShipSegmentStates() const;

	const std::vector<GameField::Cell>& GetPlayerFieldCells() const;
	const std::vector<GameField::Cell>& GetEnemyFieldCells() const;

	const std::vector<AbilityKind>& GetAbilityKinds() const;

	void SetMeta(int round,
	             bool isPlayerTurn,
	             bool nextAttackDouble,
	             int fieldWidth,
	             int fieldHeight);

	void SetPlayerShips(const std::vector<int>& lengths,
	                    const std::vector<std::vector<SegmentState>>& segments);

	void SetEnemyShips(const std::vector<int>& lengths,
	                   const std::vector<std::vector<SegmentState>>& segments);

	void SetPlayerFieldCells(const std::vector<GameField::Cell>& cells);
	void SetEnemyFieldCells(const std::vector<GameField::Cell>& cells);

	void SetAbilityKinds(const std::vector<AbilityKind>& kinds);

	void Save(std::ostream& os) const;
	void Load(std::istream& is);

private:
	int _round;
	bool _isPlayerTurn;
	bool _isNextAttackDoubleDamage;
	int _fieldWidth;
	int _fieldHeight;

	std::vector<int> _playerShipLengths;
	std::vector<std::vector<SegmentState>> _playerShipSegmentStates;

	std::vector<int> _enemyShipLengths;
	std::vector<std::vector<SegmentState>> _enemyShipSegmentStates;

	std::vector<GameField::Cell> _playerFieldCells;
	std::vector<GameField::Cell> _enemyFieldCells;

	std::vector<AbilityKind> _abilityKinds;

	static SegmentState SegmentStateFromInt(int value);
	static CellStatus CellStatusFromInt(int value);
	static AbilityKind AbilityKindFromInt(int value);
};

std::ostream& operator<<(std::ostream& os, const GameState& state);
std::istream& operator>>(std::istream& is, GameState& state);

#endif // GAME_STATE_H