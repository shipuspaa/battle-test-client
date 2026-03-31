#include "Unit.hpp"
#include "Map.hpp"

#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/UnitAttacked.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/Events/UnitMoved.hpp>
#include <IO/System/EventLog.hpp>

#include <random>

namespace sw {

namespace {
	std::mt19937& rng()
	{
		static std::mt19937 gen(std::random_device{}());
		return gen;
	}

	Unit* pickRandom(std::vector<Unit*>& vec)
	{
		std::uniform_int_distribution<size_t> dist(0, vec.size() - 1);
		return vec[dist(rng())];
	}

	int sign(int val)
	{
		if (val > 0) return 1;
		if (val < 0) return -1;
		return 0;
	}
} // namespace

Unit::Unit(uint32_t id, uint32_t x, uint32_t y, uint32_t hp)
	: _id(id)
	, _x(x)
	, _y(y)
	, _hp(static_cast<int32_t>(hp))
{
}

void Unit::takeDamage(uint32_t damage)
{
	_hp -= static_cast<int32_t>(damage);
}

void Unit::setMarchTarget(uint32_t tx, uint32_t ty)
{
	_marchTarget = MarchTarget{tx, ty};
}

bool Unit::hasMarchTarget() const
{
	return _marchTarget.has_value();
}

bool Unit::hasAdjacentUnits(const Map& map) const
{
	return !map.getAdjacentUnits(_x, _y).empty();
}

void Unit::attackUnit(Unit* target, Map& map, EventLog& log, uint64_t tick, uint32_t damage)
{
	target->takeDamage(damage);
	uint32_t remainingHp = target->hp() > 0 ? static_cast<uint32_t>(target->hp()) : 0;
	log.log(tick, io::UnitAttacked{_id, target->id(), damage, remainingHp});
	if (!target->isAlive())
	{
		log.log(tick, io::UnitDied{target->id()});
		map.removeUnit(target);
	}
}

bool Unit::tryMeleeAttack(Map& map, EventLog& log, uint64_t tick, uint32_t damage)
{
	auto targets = map.getAdjacentUnits(_x, _y);
	if (targets.empty())
		return false;
	attackUnit(pickRandom(targets), map, log, tick, damage);
	return true;
}

bool Unit::tryRangedAttack(Map& map, EventLog& log, uint64_t tick, uint32_t damage, uint32_t minRange, uint32_t maxRange)
{
	auto targets = map.getUnitsInRange(_x, _y, minRange, maxRange);
	if (targets.empty())
		return false;
	attackUnit(pickRandom(targets), map, log, tick, damage);
	return true;
}

void Unit::moveTo(Map& map, EventLog& log, uint64_t tick, uint32_t newX, uint32_t newY)
{
	map.moveUnit(this, newX, newY);
	_x = newX;
	_y = newY;
	log.log(tick, io::UnitMoved{_id, _x, _y});
}

bool Unit::tryMoveTowardTarget(Map& map, EventLog& log, uint64_t tick)
{
	if (!_marchTarget)
		return false;

	if (_x == _marchTarget->x && _y == _marchTarget->y)
	{
		log.log(tick, io::MarchEnded{_id, _x, _y});
		_marchTarget.reset();
		return false;
	}

	int dx = sign(static_cast<int>(_marchTarget->x) - static_cast<int>(_x));
	int dy = sign(static_cast<int>(_marchTarget->y) - static_cast<int>(_y));

	struct Step { int dx; int dy; };
	Step candidates[] = {{dx, dy}, {dx, 0}, {0, dy}};

	for (const auto& step : candidates)
	{
		if (step.dx == 0 && step.dy == 0)
			continue;
		uint32_t nx = static_cast<uint32_t>(static_cast<int>(_x) + step.dx);
		uint32_t ny = static_cast<uint32_t>(static_cast<int>(_y) + step.dy);
		if (map.isInBounds(nx, ny) && !map.isOccupied(nx, ny))
		{
			moveTo(map, log, tick, nx, ny);
			if (_marchTarget && _x == _marchTarget->x && _y == _marchTarget->y)
			{
				log.log(tick, io::MarchEnded{_id, _x, _y});
				_marchTarget.reset();
			}
			return true;
		}
	}

	return false;
}

} // namespace sw
