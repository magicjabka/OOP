#include "ScannerAbility.h"
#include "Game.h"

void ScannerAbility::Apply(Game& game) {
	game.UseScanner();
}

std::string ScannerAbility::GetName() const {
	return "Scanner";
}

AbilityKind ScannerAbility::GetKind() const {
	return AbilityKind::Scanner;
}