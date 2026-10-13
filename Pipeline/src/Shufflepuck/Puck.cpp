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
	float lenght = max.x - min.x;

	return (getPosX() + lenght / 2 ) /lenght;
}

float Puck::getRatioZ()
{


	float lenght = max.y - min.y;

	return (getPosZ() + lenght / 2 ) / lenght;
}

XMFLOAT2 Puck::getVelocity() const
{
	return velocity;
}

void Puck::setMinMax(const XMFLOAT2& _min, const XMFLOAT2& _max) {
	min = _min;
	max = _max;
}

void Puck::update() {
	float dt = cpuTime.delta;

	entity->transform.pos.x += velocity.x*dt * speed;
	entity->transform.pos.z += velocity.y * dt * speed;

	if (entity->transform.pos.x - 0.2f <= min.x && velocity.x < 0) {
		velocity.x *= -1; 
		entity->transform.pos.x += velocity.x * dt;
	}


	if (entity->transform.pos.x + 0.2f >= max.x && velocity.x > 0){ 
		velocity.x *= -1;
		entity->transform.pos.x += velocity.x * dt;
	}

	if (entity->transform.pos.z - 0.2f <= min.y && velocity.y < 0) {
		velocity.y *= -1;	
		entity->transform.pos.z += velocity.y * dt;
	
	}
	if (entity->transform.pos.z + 0.2f >= max.y && velocity.y > 0) {
		velocity.y *= -1;	
		entity->transform.pos.z += velocity.y * dt;
	}



	/*
	velocity.x -= velocity.x / 10.f;
	velocity.y -= velocity.y / 10.f;

	if (velocity.x <= 0.001f) velocity.x = 0.f;
	if (velocity.y <= 0.001f) velocity.y = 0.f;
	*/

}




