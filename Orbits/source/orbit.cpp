#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include "SimulationObjects.hpp"

void write_snapshots(std::vector<vec2> snapshots, std::string filename)
{
    // Open the file and check for filesystem error
    std::fstream fileout;
    fileout.open(filename, std::fstream::out);
    if (!fileout)
    {
        throw std::runtime_error("File " + filename + " failed to open.");
    }

    // Loop over snapshot data and stream it to the file
    for (auto &v : snapshots)
    {
        fileout << v[0] << " " << v[1] << "\n";
    }

    // good practice to close files when you're done
    // (will automatically close when fileout goes out of scope)
    fileout.close();
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cout << "The number of timesteps must be supplied." << std::endl;
        std::cout << "ORBIT <steps>" << std::endl;
        return -1;  // return failure
    }

    std::size_t steps = std::stol(argv[1]);

    // Here you should set up all your objects as SimulationObject pointers
    // and construct a single vector to hold all of the entities in your simulation
    std::shared_ptr<Star> star = std::make_shared<Star>(vec2{0, 0}, 1.0);
    Planet planet({2, 0}, {0, 0.2}, star);

    SimulationClock simclock(0.0001);

    // The snapshots vector holds snapshots of the star and the planet separately.
    // The snapshots vector should now be made large enough to hold snapshots
    // for every entity in the simulation. 
    std::vector<std::vector<vec2>> snapshots(2);

    for (std::size_t i = 0; i < steps; i++)
    {
        // Update all objects in a simple loop.
        star->update(simclock);
        planet.update(simclock);

        if (i % 10 == 0)
        {   
            // Update all snapshots in a loop
            snapshots[0].push_back(star->get_pos());
            snapshots[1].push_back(planet.get_pos());
        }
    }

    for(std::size_t i = 0; i < snapshots.size(); i++)
    {
        write_snapshots(snapshots[i], "output" + std::to_string(i) + ".txt");
    }

    return 0; // return success!
}