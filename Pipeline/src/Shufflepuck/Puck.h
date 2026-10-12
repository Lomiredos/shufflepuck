#pragma once

struct cpu_entity;

struct Puck {
    cpu_entity* entity;


    int getPosX() const;
    int getPosZ() const;
    XMFLOAT2 getPos() const;
    float getRatioZ(); //return a flaot enter 0 and 1 basing on where it is on the board, 0 = player goal 1 = enemy goal

    float getVelocityZ() const;
};
