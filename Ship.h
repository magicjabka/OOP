#ifndef SHIP_H
#define SHIP_H

#include <vector>
#include "Types.h"
#include "GameException.h"

class Ship {
public:
	explicit Ship(int length);

	int GetLength() const;
	SegmentState GetSegmentState(int index) const;
	bool IsDestroyed() const;
	void ApplyDamageToSegment(int index, int damageAmount);
	void OverrideStates(const std::vector<SegmentState>& newStates);

private:
	std::vector<SegmentState> _segments;
	int _length;
};

#endif // SHIP_H