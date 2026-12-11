#pragma once
#include <array>
#include <memory>

using vec2 = std::array<float, 2>;

class SimulationClock
{
    public:
    inline SimulationClock(float dt = 0.001) : dt(dt){}
    inline float time(){return t;}
    inline float timestep(){return dt;};
    inline void tick(){count++; t = count*dt;}

    private:
    float t = 0;
    float dt;
    long count = 0;
};

// You should create a SimulationObject base class here from which Star and Planet must inherit



// The Star class should be modified to take a function from float -> vec2 as a constructor argument
// This function must then be used in the update
class Star
{
public:
    Star(vec2 p, float m);
    vec2 get_pos();
    float get_mass();
    void update(SimulationClock&);

private:
    vec2 pos;
    float mass;
};

class Planet
{
public:
    Planet(vec2 p, vec2 v, std::shared_ptr<Star> s_ptr);
    vec2 get_pos();
    void update(SimulationClock&);

private:
    vec2 pos;
    vec2 vel;
    vec2 acc{0,0};
    std::shared_ptr<Star> star;
};

