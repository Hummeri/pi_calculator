// monte_carlo.cpp
#include "monte_carlo.h"
#include <random>

double pi_monte_carlo(int total_points)
{
    int points_inside_circle = 0;

    // Set up the random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 1.0);

    for (int i = 0; i < total_points; ++i)
    {
        double x = dis(gen);
        double y = dis(gen);

        if (x * x + y * y <= 1.0)
        {
            points_inside_circle++;
        }
    }

    // Return the calculated estimate
    return 4.0 * static_cast<double>(points_inside_circle) / total_points;
}