#include "Simulation.hpp"
#include "Units/Hunter.hpp"
#include "Units/Swordsman.hpp"

#include <IO/Events/MapCreated.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <IO/Events/UnitSpawned.hpp>

#include <stdexcept>
#include <string>

namespace sw {

void Simulation::handleCreateMap(const io::CreateMap& cmd)
{
	_map = std::make_unique<Map>(cmd.width, cmd.height);
	_eventLog.log(_tick, io::MapCreated{cmd.width, cmd.height});
}

void Simulation::handleSpawnSwordsman(const io::SpawnSwordsman& cmd)
{
	auto unit = std::make_unique<Swordsman>(cmd.unitId, cmd.x, cmd.y, cmd.hp, cmd.strength);
	_map->placeUnit(unit.get());
	_eventLog.log(_tick, io::UnitSpawned{cmd.unitId, "Swordsman", cmd.x, cmd.y});
	_units.push_back(std::move(unit));
}

void Simulation::handleSpawnHunter(const io::SpawnHunter& cmd)
{
	auto unit = std::make_unique<Hunter>(cmd.unitId, cmd.x, cmd.y, cmd.hp,
										 cmd.agility, cmd.strength, cmd.range);
	_map->placeUnit(unit.get());
	_eventLog.log(_tick, io::UnitSpawned{cmd.unitId, "Hunter", cmd.x, cmd.y});
	_units.push_back(std::move(unit));
}

void Simulation::handleMarch(const io::March& cmd)
{
	Unit* unit = findUnit(cmd.unitId);
	_eventLog.log(_tick, io::MarchStarted{cmd.unitId, unit->x(), unit->y(), cmd.targetX, cmd.targetY});
	unit->setMarchTarget(cmd.targetX, cmd.targetY);
}

void Simulation::run()
{
	while (true)
	{
		++_tick;

		if (countAliveUnits() <= 1)
			break;

		bool anyAction = false;
		for (auto& unit : _units)
		{
			if (!unit->isAlive())
				continue;
			if (unit->act(*_map, _eventLog, _tick))
				anyAction = true;
		}

		if (!anyAction)
			break;
		if (countAliveUnits() <= 1)
			break;
	}
}

Unit* Simulation::findUnit(uint32_t id) const
{
	for (auto& unit : _units)
	{
		if (unit->id() == id)
			return unit.get();
	}
	throw std::runtime_error("Unit not found: " + std::to_string(id));
}

int Simulation::countAliveUnits() const
{
	int count = 0;
	for (auto& unit : _units)
	{
		if (unit->isAlive())
			++count;
	}
	return count;
}

} // namespace sw
