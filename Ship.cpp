#include "Ship.h"

Ship::Ship(int length)
	: _segments(), _length(length) {
	if (length < 1 || length > 4) {
		throw GameException("Ship length must be between 1 and 4");
	}
	_segments.assign(static_cast<std::size_t>(length),
	                 SegmentState::Intact);
}

int Ship::GetLength() const {
	return _length;
}

SegmentState Ship::GetSegmentState(int index) const {
	if (index < 0 || index >= _length) {
		throw GameException("Segment index out of range");
	}
	return _segments[static_cast<std::size_t>(index)];
}

bool Ship::IsDestroyed() const {
	for (SegmentState state : _segments) {
		if (state != SegmentState::Destroyed) {
			return false;
		}
	}
	return true;
}

void Ship::ApplyDamageToSegment(int index, int damageAmount) {
	if (index < 0 || index >= _length) {
		throw GameException("Segment index out of range");
	}
	if (damageAmount <= 0) {
		throw GameException("Damage amount must be positive");
	}

	SegmentState& state = _segments[static_cast<std::size_t>(index)];
	if (state == SegmentState::Destroyed) {
		return;
	}

	if (damageAmount >= 2) {
		state = SegmentState::Destroyed;
	} else {
		if (state == SegmentState::Intact) {
			state = SegmentState::Damaged;
		} else if (state == SegmentState::Damaged) {
			state = SegmentState::Destroyed;
		}
	}
}

void Ship::OverrideStates(const std::vector<SegmentState>& newStates) {
	if (static_cast<int>(newStates.size()) != _length) {
		throw GameException("Invalid ship segment states size");
	}
	_segments = newStates;
}