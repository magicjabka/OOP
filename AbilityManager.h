#ifndef ABILITY_MANAGER_H
#define ABILITY_MANAGER_H

#include <memory>
#include <queue>
#include <random>
#include <vector>

#include "IAbility.h"

class AbilityManager {
public:
	AbilityManager();

	bool HasAbilities() const;

	void UseNextAbility(Game& game);

	void AddRandomAbility();

	void ResetToInitial();

	void ExportAbilityKinds(std::vector<AbilityKind>& outKinds);
	void ImportAbilityKinds(const std::vector<AbilityKind>& kinds);

private:
	std::queue<std::unique_ptr<IAbility>> _abilities;
	std::mt19937 _rng;

	std::unique_ptr<IAbility> CreateAbilityByKind(AbilityKind kind);
};

#endif // ABILITY_MANAGER_H