#ifndef DOUBLE_DAMAGE_ABILITY_H
#define DOUBLE_DAMAGE_ABILITY_H

#include "IAbility.h"

class DoubleDamageAbility : public IAbility {
public:
	void Apply(Game& game) override;
	std::string GetName() const override;
	AbilityKind GetKind() const override;
};

#endif // DOUBLE_DAMAGE_ABILITY_H