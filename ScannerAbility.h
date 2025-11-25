#ifndef SCANNER_ABILITY_H
#define SCANNER_ABILITY_H

#include "IAbility.h"

class ScannerAbility : public IAbility {
public:
	void Apply(Game& game) override;
	std::string GetName() const override;
	AbilityKind GetKind() const override;
};

#endif // SCANNER_ABILITY_H