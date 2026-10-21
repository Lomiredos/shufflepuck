#pragma once

struct Records {
	int win = -1;	// -1 = pas de record
	int lose = -1;
};

class RecordStore {
public:
	Records load() const;

	// true si nouveau record
	bool submit(bool _won, int _seconds) const;

private:
	static int readSeconds(const char* _path);
	static void writeSeconds(const char* _path, int _seconds);
};
