// main.cpp
#include <iostream>
#include <iomanip>
#include "monte_carlo.h" //

int main()
{
    int points = 10000000;

    std::cout << "Calculating Pi using " << points << " points...\n";

    // Call the function from your separate file
    double pi_estimate = pi_monte_carlo(points);

    std::cout << std::fixed << std::setprecision(7);
    std::cout << "Estimated value of Pi: " << pi_estimate << "\n";

    return 0;
}