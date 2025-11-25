#ifndef TYPES_H
#define TYPES_H

enum class SegmentState {
	Intact = 0,
	Damaged = 1,
	Destroyed = 2
};

enum class Orientation {
	Horizontal = 0,
	Vertical = 1
};

enum class CellStatus {
	Unknown = 0,
	Empty = 1,
	Ship = 2
};

enum class AbilityKind {
	DoubleDamage = 0,
	Scanner = 1,
	Bombardment = 2
};

#endif // TYPES_H