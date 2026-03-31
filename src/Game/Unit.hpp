#pragma once

#include <cstdint>
#include <optional>

namespace sw {

class Map;
class EventLog;

class Unit {
public:
	Unit(uint32_t id, uint32_t x, uint32_t y, uint32_t hp);
	virtual ~Unit() = default;

	uint32_t id() const { return _id; }
	uint32_t x() const { return _x; }
	uint32_t y() const { return _y; }
	int32_t hp() const { return _hp; }
	bool isAlive() const { return _hp > 0; }

	virtual const char* typeName() const = 0;
	virtual bool act(Map& map, EventLog& log, uint64_t tick) = 0;

	void takeDamage(uint32_t damage);
	void setMarchTarget(uint32_t tx, uint32_t ty);
	bool hasMarchTarget() const;

protected:
	uint32_t _id;
	uint32_t _x;
	uint32_t _y;
	int32_t _hp;

	struct MarchTarget {
		uint32_t x;
		uint32_t y;
	};
	std::optional<MarchTarget> _marchTarget;

	bool hasAdjacentUnits(const Map& map) const;
	bool tryMeleeAttack(Map& map, EventLog& log, uint64_t tick, uint32_t damage);
	bool tryRangedAttack(Map& map, EventLog& log, uint64_t tick, uint32_t damage, uint32_t minRange, uint32_t maxRange);
	bool tryMoveTowardTarget(Map& map, EventLog& log, uint64_t tick);

private:
	void attackUnit(Unit* target, Map& map, EventLog& log, uint64_t tick, uint32_t damage);
	void moveTo(Map& map, EventLog& log, uint64_t tick, uint32_t newX, uint32_t newY);
};

} // namespace sw
