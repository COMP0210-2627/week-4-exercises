#include "SimulationObjects.hpp"
#include <stdexcept>
#include <cmath>
#include <VecUtils.hpp>

using namespace VecUtils;

// General Functions -------------------------------

vec2 gravity_acceleration(vec2 pos1, vec2 pos2, float M)
{
    vec2 r = pos2 - pos1;
    float r2 = sqrmag(r);
    float r_mag = std::sqrt(r2);
    float A = M / r2;
    return A * r / r_mag; 
}

vec2 forward_integrate_compensated(vec2 x, vec2 dxdt, float dt, vec2 &c)
{
    vec2 delta = dxdt * dt - c;
    vec2 x_prime = x + delta;
    c = x_prime - x - delta;
    return x_prime;
}

vec2 forward_integrate(vec2 x, vec2 dxdt, float dt)
{
    return x + dxdt*dt;
}

// Star Implementation ----------------------------------

Star::Star(vec2 p, float m) : pos(p), mass(m) {}

vec2 Star::get_pos() { return pos; }

float Star::get_mass() { return mass; }

void Star::update(SimulationClock& sc) 
{}

// Planet Implementation --------------------------------

Planet::Planet(vec2 p, vec2 v, std::shared_ptr<Star> s_ptr) : pos(p), vel(v)
{
    if (!s_ptr)
    {
        throw std::runtime_error("Null star pointer passed to planet object.");
    }

    star = s_ptr;
}

vec2 Planet::get_pos() { return pos; }

void Planet::update(SimulationClock& sc)
{
    float dt = sc.timestep();
    acc = gravity_acceleration(pos, star->get_pos(), star->get_mass());
    vel = forward_integrate(vel, acc, dt);
    pos = forward_integrate(pos, vel, dt);
}