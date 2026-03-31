#pragma once

#include <cstdint>
#include <vector>

namespace sw {

class Unit;

class Map {
public:
	Map(uint32_t width, uint32_t height);

	uint32_t width() const { return _width; }
	uint32_t height() const { return _height; }

	bool isInBounds(uint32_t x, uint32_t y) const;
	bool isOccupied(uint32_t x, uint32_t y) const;
	Unit* getUnitAt(uint32_t x, uint32_t y) const;

	void placeUnit(Unit* unit);
	void removeUnit(Unit* unit);
	void moveUnit(Unit* unit, uint32_t newX, uint32_t newY);

	std::vector<Unit*> getAdjacentUnits(uint32_t x, uint32_t y) const;
	std::vector<Unit*> getUnitsInRange(uint32_t x, uint32_t y, uint32_t minRange, uint32_t maxRange) const;

private:
	uint32_t _width;
	uint32_t _height;
	std::vector<std::vector<Unit*>> _grid;
};

} // namespace sw
