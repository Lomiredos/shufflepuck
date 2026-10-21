#pragma once

// Dimensions de la table et placement des elements de jeu (unites monde).
struct TableConfig {
	XMFLOAT3 center = { -24.f, 10.f, 21.f };	// position de l'entite table
	float halfX = 4.5f;
	float halfY = 0.5f;
	float halfZ = 7.5f;
	float cornerRadius = 0.5f;

	float goalHalfWidth = 1.5f;
	float goalMarkDepth = 1.f;

	float shuffleRadius = 0.35f;
	float puckRadius = 0.2f;

	float playerStartOffsetZ = 5.f;	// distance des poignees au centre au depart
	float serveDistance = 2.f;		// distance du palet au centre a la remise en jeu

	float surfaceY() const { return center.y + halfY; }
	XMFLOAT2 min() const { return { center.x - halfX, center.z - halfZ }; }
	XMFLOAT2 max() const { return { center.x + halfX, center.z + halfZ }; }
	XMFLOAT3 onSurface(float offsetZ) const { return { center.x, surfaceY(), center.z + offsetZ }; }
};
