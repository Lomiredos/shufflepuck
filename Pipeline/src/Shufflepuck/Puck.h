#pragma once

struct cpu_entity;

enum class GoalInfo {
    None,
    Player,
    Enemy,
    Count
};

struct myEntity {
    cpu_entity* entity = nullptr;
    XMFLOAT2 dir = { 0, 0 };
};

struct Puck : public myEntity {
    

    XMFLOAT2 min;
    XMFLOAT2 max;
    float cornerRadius = 0.f;
    float goalHalfWidth = 0.f;


    float speed = 1.f;
    float m_size = 0.2f;
    float getPosX() const;
    float getPosZ() const;

    float getRatioZ(); // 0 = Player goal,  1 = Enemy goal
    float getRatioX(); // 0 = Left, 1 = Right

    XMFLOAT2 getVelocity() const;


    void setMinMax(const XMFLOAT2& _min, const XMFLOAT2& _max, float _cornerRadius = 0.f, float _goalHalfWidth = 0.f);
    GoalInfo constrain();
    GoalInfo update();

};
