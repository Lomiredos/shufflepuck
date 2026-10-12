#pragma once

struct cpu_entity;

struct Puck {
    cpu_entity* entity;


    int getPosX() const { return 0; };
    int getPosZ() const { return 0; };
    XMFLOAT2 getPos() const { return { 0, 0 }; };
    float getRatioZ() const { return 0.f; }; //return a flaot enter 0 and 1 basing on where it is on the board, 0 = player goal 1 = enemy goal

    float getVelocityZ() const { return 0.f; };
};
