#include "pch.h"
#include "Puck.h"

int Puck::getPosX() const
{
	return entity->transform.pos.x;
}

int Puck::getPosZ() const
{
	return entity->transform.pos.z;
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
	return velocity;
}

void Puck::update(const XMFLOAT2& _min, const XMFLOAT2& _max) {
	float dt = cpuTime.delta;

	entity->transform.pos.x += velocity.x*dt * speed;
	entity->transform.pos.z += velocity.y * dt * speed;

	if (entity->transform.pos.x - 0.2f <= _min.x) {
		velocity.x *= -1; 
		entity->transform.pos.x += velocity.x * dt;
	}


	if (entity->transform.pos.x + 0.2f >= _max.x){ 
		velocity.x *= -1;
		entity->transform.pos.x += velocity.x * dt;
	}

	if (entity->transform.pos.z - 0.2f <= _min.y) {
		velocity.y *= -1;	
		entity->transform.pos.z += velocity.y * dt;
	
	}
	if (entity->transform.pos.z + 0.2f >= _max.y) {
		velocity.y *= -1;	
		entity->transform.pos.z += velocity.y * dt;
	}

	speed -= speed * dt;
	
	if (speed <= 0.001f) speed = 0.f;
	

}




