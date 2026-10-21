#include "pch.h"
#include "RecordStore.h"

static const char* WIN_PATH = "../../src/Win.txt";
static const char* LOSE_PATH = "../../src/Lose.txt";

Records RecordStore::load() const
{
	return { readSeconds(WIN_PATH), readSeconds(LOSE_PATH) };
}

bool RecordStore::submit(bool _won, int _seconds) const
{
	const char* path = _won ? WIN_PATH : LOSE_PATH;
	int record = readSeconds(path);
	if (record >= 0 && record <= _seconds)
		return false;

	writeSeconds(path, _seconds);
	return true;
}

int RecordStore::readSeconds(const char* _path)
{
	std::ifstream file(_path);
	int seconds = -1;
	if (!(file >> seconds) || seconds < 0)
		return -1;
	return seconds;
}

void RecordStore::writeSeconds(const char* _path, int _seconds)
{
	std::ofstream file(_path);
	file << _seconds;
}
