#pragma once

struct cpu_entity;

struct myEntity {
    cpu_entity* entity;
    XMFLOAT2 Velocity;
};

struct Puck {
    myEntity* entity;

    int getPosX() const;
    int getPosZ() const;

    float getRatioZ(); // 0 = Player goal,  1 = Enemy goal
    float getRatioX(); // 0 = Left, 1 = Right

    XMFLOAT2 getVelocity() const;
};
