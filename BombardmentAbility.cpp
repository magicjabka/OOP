#include "BombardmentAbility.h"
#include "Game.h"

void BombardmentAbility::Apply(Game& game) {
	game.ApplyRandomBombardment();
}

std::string BombardmentAbility::GetName() const {
	return "Bombardment";
}

AbilityKind BombardmentAbility::GetKind() const {
	return AbilityKind::Bombardment;
}