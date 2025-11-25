#ifndef ATTACK_OUT_OF_BOUNDS_EXCEPTION_H
#define ATTACK_OUT_OF_BOUNDS_EXCEPTION_H

#include "GameException.h"

class AttackOutOfBoundsException : public GameException {
public:
	AttackOutOfBoundsException();
};

#endif // ATTACK_OUT_OF_BOUNDS_EXCEPTION_H