#ifndef BOMBARDMENT_ABILITY_H
#define BOMBARDMENT_ABILITY_H

#include "IAbility.h"

class BombardmentAbility : public IAbility {
public:
	void Apply(Game& game) override;
	std::string GetName() const override;
	AbilityKind GetKind() const override;
};

#endif // BOMBARDMENT_ABILITY_H