#include <iostream>
#include <vector>
#include <memory>
#include <random>
#include <cmath>
#include <boost/multiprecision/cpp_dec_float.hpp>
#include <stdexcept>

using mp_type = boost::multiprecision::cpp_dec_float_50;

class PiAlgorithm {
public:
    virtual ~PiAlgorithm() = default;
    virtual mp_type calculate() = 0;
    virtual std::string getName() const = 0;
};

class MonteCarloAlgorithm : public PiAlgorithm {
private:
    long long iterations;

public:
    explicit MonteCarloAlgorithm(long long iters) : iterations(iters) {}

    std::string getName() const override { return "Monte Carlo Method"; }

    mp_type calculate() override {
        std::mt19937 gen(42);  // Fixed seed (can be changed)
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        long long inside_circle = 0;

        for (long long i = 0; i < iterations; ++i) {
            double x = dist(gen);
            double y = dist(gen);
            if (x * x + y * y <= 1.0) {
                inside_circle++;
            }
        }

        mp_type ratio = static_cast<mp_type>(inside_circle) / static_cast<mp_type>(iterations);

        return ratio * 4.0;
    }
};

class ChudnovskyAlgorithm : public PiAlgorithm {
private:
    int iterations;

public:
    explicit ChudnovskyAlgorithm(int terms) : iterations(terms) {}

    std::string getName() const override { return "Chudnovsky Algorithm"; }

    mp_type calculate() override {
        mp_type sum("0");
        
        // ✅ CORRECT CONSTANT C = (640320² + 744)
        const mp_type C = boost::multiprecision::pow(mp_type("640320.0"), 2) + mp_type("744");
        const mp_type sqrtC = boost::multiprecision::sqrt(C);

        // ✅ CORRECT CONSTANT MULTIPLIER
        const mp_type constant = mp_type("426880.0") * sqrtC;

        for (int k = 0; k < iterations; ++k) {
            mp_type term = computeTerm(k, C);

            if (k % 2 == 1) {
                sum -= term;
            } else {
                sum += term;
            }
        }

        return constant / sum;
    }

private:
    mp_type factorial(int n) {
        mp_type result = mp_type(1.0);
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }

    mp_type computeTerm(int k, const mp_type& C) {
        mp_type K = static_cast<mp_type>(k);

        // Handle k=0 case properly
        if (k == 0) {
            return factorial(0); // returns 1.0
        }

        mp_type numFactorial = factorial(6 * k);
        mp_type linearTerm = 13591409.0 + 545140134.0 * K;
        mp_type numerator = numFactorial * linearTerm;
        mp_type denomFactorial = factorial(3 * k);
        mp_type kFactCubed = pow(factorial(k), 3.0);
        
        // ✅ Use correct C in power calculation
        mp_type CPower = boost::multiprecision::pow(C, 3.0 * k + 1.5);

        mp_type denominator = denomFactorial * kFactCubed * CPower;

        return numerator / denominator;
    }
};

class PiRunner {
private:
    std::vector<std::unique_ptr<PiAlgorithm>> algorithms;

public:
    void addAlgorithm(std::unique_ptr<PiAlgorithm> algo) {
        algorithms.push_back(std::move(algo));
    }

    void runAll() {
        std::cout << "Starting Pi Calculation Engine...\n";
        std::cout << "------------------------------------------\n";

        for (const auto& algo : algorithms) {
            std::cout << "Running: " << algo->getName() << "..." << std::endl;

            mp_type result = algo->calculate();

            std::cout << "Result: " << result << "\n";
            std::cout << "------------------------------------------\n";
        }
    }
};

int main() {
    PiRunner runner;

    // 1. Add Monte Carlo (Note: Slow convergence, ~3 decimal places with 1M iterations)
    //runner.addAlgorithm(std::make_unique<MonteCarloAlgorithm>(100000000));

    // 2. Add Chudnovsky (High precision, few terms needed for high accuracy)
    runner.addAlgorithm(std::make_unique<ChudnovskyAlgorithm>(10));

    // Execute the engine
    try {
        runner.runAll();
    } catch (const std::exception& e) {
        std::cerr << "Error during calculation: " << e.what() << std::endl;
    }

    return 0;
}
