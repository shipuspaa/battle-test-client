#pragma once

#include <Game/Unit.hpp>

namespace sw {

class Hunter : public Unit {
public:
	Hunter(uint32_t id, uint32_t x, uint32_t y, uint32_t hp,
		   uint32_t agility, uint32_t strength, uint32_t range)
		: Unit(id, x, y, hp)
		, _agility(agility)
		, _strength(strength)
		, _range(range)
	{
	}

	const char* typeName() const override { return "Hunter"; }

	bool act(Map& map, EventLog& log, uint64_t tick) override
	{
		if (!hasAdjacentUnits(map))
		{
			if (tryRangedAttack(map, log, tick, _agility, 2, _range))
				return true;
		}
		if (tryMeleeAttack(map, log, tick, _strength))
			return true;
		return tryMoveTowardTarget(map, log, tick);
	}

private:
	uint32_t _agility;
	uint32_t _strength;
	uint32_t _range;
};

} // namespace sw
