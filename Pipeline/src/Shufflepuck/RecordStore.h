#pragma once

struct Records {
	int win = -1;	// meilleur temps de victoire en secondes, -1 = aucun
	int lose = -1;	// meilleur temps de defaite en secondes, -1 = aucun
};

// Records persistants dans src/Win.txt et src/Lose.txt (le plus petit temps gagne).
class RecordStore {
public:
	Records load() const;

	// Enregistre le temps si c'est un nouveau record. Renvoie true si le fichier a change.
	bool submit(bool _won, int _seconds) const;

private:
	static int readSeconds(const char* _path);
	static void writeSeconds(const char* _path, int _seconds);
};
