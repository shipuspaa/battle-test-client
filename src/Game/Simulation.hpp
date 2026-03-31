#pragma once

#include <Game/Map.hpp>
#include <Game/Unit.hpp>
#include <IO/Commands/CreateMap.hpp>
#include <IO/Commands/March.hpp>
#include <IO/Commands/SpawnHunter.hpp>
#include <IO/Commands/SpawnSwordsman.hpp>
#include <IO/System/EventLog.hpp>

#include <memory>
#include <vector>

namespace sw {

class Simulation {
public:
	void handleCreateMap(const io::CreateMap& cmd);
	void handleSpawnSwordsman(const io::SpawnSwordsman& cmd);
	void handleSpawnHunter(const io::SpawnHunter& cmd);
	void handleMarch(const io::March& cmd);
	void run();

private:
	std::unique_ptr<Map> _map;
	std::vector<std::unique_ptr<Unit>> _units;
	EventLog _eventLog;
	uint64_t _tick = 1;

	Unit* findUnit(uint32_t id) const;
	int countAliveUnits() const;
};

} // namespace sw
