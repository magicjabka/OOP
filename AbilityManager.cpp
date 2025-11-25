#include "AbilityManager.h"

#include <algorithm>

#include "BombardmentAbility.h"
#include "DoubleDamageAbility.h"
#include "ScannerAbility.h"
#include "NoAbilitiesException.h"

AbilityManager::AbilityManager()
	: _abilities(), _rng(std::random_device{}()) {
	ResetToInitial();
}

bool AbilityManager::HasAbilities() const {
	return !_abilities.empty();
}

void AbilityManager::UseNextAbility(Game& game) {
	if (_abilities.empty()) {
		throw NoAbilitiesException();
	}
	std::unique_ptr<IAbility> ability = std::move(_abilities.front());
	_abilities.pop();
	ability->Apply(game);
}

void AbilityManager::AddRandomAbility() {
	std::uniform_int_distribution<int> dist(0, 2);
	const int value = dist(_rng);
	AbilityKind kind = AbilityKind::DoubleDamage;
	if (value == 1) {
		kind = AbilityKind::Scanner;
	} else if (value == 2) {
		kind = AbilityKind::Bombardment;
	}
	_abilities.push(CreateAbilityByKind(kind));
}

void AbilityManager::ResetToInitial() {
	while (!_abilities.empty()) {
		_abilities.pop();
	}
	std::vector<AbilityKind> kinds = {
		AbilityKind::DoubleDamage,
		AbilityKind::Scanner,
		AbilityKind::Bombardment
	};
	std::shuffle(kinds.begin(), kinds.end(), _rng);
	for (AbilityKind kind : kinds) {
		_abilities.push(CreateAbilityByKind(kind));
	}
}

void AbilityManager::ExportAbilityKinds(std::vector<AbilityKind>& outKinds) {
	outKinds.clear();
	std::queue<std::unique_ptr<IAbility>> buffer;
	while (!_abilities.empty()) {
		outKinds.push_back(_abilities.front()->GetKind());
		buffer.push(std::move(_abilities.front()));
		_abilities.pop();
	}
	while (!buffer.empty()) {
		_abilities.push(std::move(buffer.front()));
		buffer.pop();
	}
}

void AbilityManager::ImportAbilityKinds(const std::vector<AbilityKind>& kinds) {
	while (!_abilities.empty()) {
		_abilities.pop();
	}
	for (AbilityKind kind : kinds) {
		_abilities.push(CreateAbilityByKind(kind));
	}
}

std::unique_ptr<IAbility> AbilityManager::CreateAbilityByKind(AbilityKind kind) {
	switch (kind) {
		case AbilityKind::DoubleDamage:
			return std::make_unique<DoubleDamageAbility>();
		case AbilityKind::Scanner:
			return std::make_unique<ScannerAbility>();
		case AbilityKind::Bombardment:
		default:
			return std::make_unique<BombardmentAbility>();
	}
}