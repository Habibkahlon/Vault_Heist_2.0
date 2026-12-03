#pragma once
#include <string>
using namespace std;

struct LevelData
{
	string id, title, description;
	int act, level, source, destination;
	int maxHeat, mistakePenalty, referenceCost;
};
