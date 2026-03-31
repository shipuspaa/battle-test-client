#include <Game/Simulation.hpp>
#include <IO/System/CommandParser.hpp>

#include <fstream>
#include <iostream>

int main(int argc, char** argv)
{
	using namespace sw;

	if (argc != 2)
	{
		throw std::runtime_error("Error: No file specified in command line argument");
	}

	std::ifstream file(argv[1]);
	if (!file)
	{
		throw std::runtime_error("Error: File not found - " + std::string(argv[1]));
	}

	Simulation sim;

	io::CommandParser parser;
	parser.add<io::CreateMap>([&sim](auto cmd) { sim.handleCreateMap(cmd); })
		.add<io::SpawnSwordsman>([&sim](auto cmd) { sim.handleSpawnSwordsman(cmd); })
		.add<io::SpawnHunter>([&sim](auto cmd) { sim.handleSpawnHunter(cmd); })
		.add<io::March>([&sim](auto cmd) { sim.handleMarch(cmd); });

	parser.parse(file);
	sim.run();

	return 0;
}
