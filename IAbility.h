#ifndef I_ABILITY_H
#define I_ABILITY_H

#include <string>
#include "Types.h"

class Game;

class IAbility {
public:
	virtual ~IAbility() = default;
	virtual void Apply(Game& game) = 0;
	virtual std::string GetName() const = 0;
	virtual AbilityKind GetKind() const = 0;
};

#endif // I_ABILITY_H