#include "pch.h"
#include "Puck.h"

int Puck::getPosX() const
{
	return entity->entity->transform.pos.x;
}

int Puck::getPosZ() const
{
	return entity->entity->transform.pos.z;
}

float Puck::getRatioX()
{
	return getPosX() / 1000.f;
}

float Puck::getRatioZ()
{
	return getPosZ() / 1000.f;
}

XMFLOAT2 Puck::getVelocity() const
{
	return entity->Velocity;
}




