#include "DoubleDamageAbility.h"
#include "Game.h"

void DoubleDamageAbility::Apply(Game& game) {
	game.EnableDoubleDamageForNextAttack();
}

std::string DoubleDamageAbility::GetName() const {
	return "Double damage";
}

AbilityKind DoubleDamageAbility::GetKind() const {
	return AbilityKind::DoubleDamage;
}