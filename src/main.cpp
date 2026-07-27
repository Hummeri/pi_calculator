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
    int terms;  // Number of Chudnovsky series terms (iterations)

public:
    explicit ChudnovskyAlgorithm(int termCount) : terms(termCount) {}

    std::string getName() const override { return "Chudnovsky Algorithm"; }

    mp_type calculate() override {
        mp_type sum = mp_type("0");
        
        // FIX: Use integer loop variable for factorial computation
        for (int k = 0; k < terms; ++k) {
            // Compute each term of the Chudnovsky series
            mp_type K = static_cast<mp_type>(k);
            
            // Numerator: (6k)! * (13591409 + 545140134k)
            mp_type numFactorial = computeFactorial(6 * k);
            mp_type linearTerm = mp_type("13591409") + mp_type("545140134") * K;
            mp_type numerator = numFactorial * linearTerm;
            
            // Denominator: (3k)! * (k!)^3 * (640320)^(3k+3/2)
            mp_type denomFactorial = computeFactorial(3 * k);
            mp_type kFactCubed = pow(computeFactorial(k), mp_type("3"));
            
            // FIX: Use integer arithmetic for power calculation
            mp_type CPower = boost::multiprecision::pow(mp_type("640320"), 3 * K + mp_type("1.5"));
            
            mp_type denominator = denomFactorial * kFactCubed * CPower;
            
            // Compute term with (-1)^k sign
            mp_type term = numerator / denominator;
            
            // Apply alternating sign BEFORE adding to sum
            if (k % 2 == 1) {
                term *= -mp_type(1);
            }
            
            sum += term;
        }

        // THE CHUDNOVSKY FORMULA: π = 1 / (12 * sum)
        return mp_type("1") / (mp_type("12") * sum);  
    }

private:
    // FIX: Use integer loop variable for factorial computation
    mp_type computeFactorial(int n) {
        mp_type result = mp_type(1);
        for (int i = 2; i <= n; ++i) {  // FIXED: int, not mp_type!
            result *= mp_type(i);
        }
        return result;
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

            std::cout << "Result: " << result.str() << "\n"; // added .str() to result to show more digits of pi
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
