#pragma once

#include <Game/Unit.hpp>

namespace sw {

class Swordsman : public Unit {
public:
	Swordsman(uint32_t id, uint32_t x, uint32_t y, uint32_t hp, uint32_t strength)
		: Unit(id, x, y, hp)
		, _strength(strength)
	{
	}

	const char* typeName() const override { return "Swordsman"; }

	bool act(Map& map, EventLog& log, uint64_t tick) override
	{
		if (tryMeleeAttack(map, log, tick, _strength))
			return true;
		return tryMoveTowardTarget(map, log, tick);
	}

private:
	uint32_t _strength;
};

} // namespace sw
