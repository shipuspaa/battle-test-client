#include "Map.hpp"
#include "Unit.hpp"

#include <algorithm>
#include <cstdlib>

namespace sw {

Map::Map(uint32_t width, uint32_t height)
	: _width(width)
	, _height(height)
	, _grid(height, std::vector<Unit*>(width, nullptr))
{
}

bool Map::isInBounds(uint32_t x, uint32_t y) const
{
	return x < _width && y < _height;
}

bool Map::isOccupied(uint32_t x, uint32_t y) const
{
	return isInBounds(x, y) && _grid[y][x] != nullptr;
}

Unit* Map::getUnitAt(uint32_t x, uint32_t y) const
{
	if (!isInBounds(x, y))
		return nullptr;
	return _grid[y][x];
}

void Map::placeUnit(Unit* unit)
{
	_grid[unit->y()][unit->x()] = unit;
}

void Map::removeUnit(Unit* unit)
{
	_grid[unit->y()][unit->x()] = nullptr;
}

void Map::moveUnit(Unit* unit, uint32_t newX, uint32_t newY)
{
	_grid[unit->y()][unit->x()] = nullptr;
	_grid[newY][newX] = unit;
}

std::vector<Unit*> Map::getAdjacentUnits(uint32_t x, uint32_t y) const
{
	std::vector<Unit*> result;
	for (int dy = -1; dy <= 1; ++dy)
	{
		for (int dx = -1; dx <= 1; ++dx)
		{
			if (dx == 0 && dy == 0)
				continue;
			int nx = static_cast<int>(x) + dx;
			int ny = static_cast<int>(y) + dy;
			if (nx < 0 || ny < 0)
				continue;
			Unit* unit = getUnitAt(static_cast<uint32_t>(nx), static_cast<uint32_t>(ny));
			if (unit)
				result.push_back(unit);
		}
	}
	return result;
}

std::vector<Unit*> Map::getUnitsInRange(uint32_t x, uint32_t y, uint32_t minRange, uint32_t maxRange) const
{
	std::vector<Unit*> result;
	for (uint32_t row = 0; row < _height; ++row)
	{
		for (uint32_t col = 0; col < _width; ++col)
		{
			Unit* unit = _grid[row][col];
			if (!unit)
				continue;
			uint32_t dist = std::max(
				static_cast<uint32_t>(std::abs(static_cast<int>(col) - static_cast<int>(x))),
				static_cast<uint32_t>(std::abs(static_cast<int>(row) - static_cast<int>(y))));
			if (dist >= minRange && dist <= maxRange)
				result.push_back(unit);
		}
	}
	return result;
}

} // namespace sw
