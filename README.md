# C++ pi_calculator project
This code uses Chudnovsky Algorithm and Monte Carlo method to calculate the digits of pi.

Personal project created as a proof-of-concept to experiment vibe-coding with local LLMs, and to learn about CMake.
currently "works" but shows multiple issues due to lack of optimization.


I had fun exploring the power and limitation of local llms while making this, and have no further plans to fix this.

OpenCode and LLMs such as **gemma 4 26B a4B q4km**, **unsloth's qwen3 coder next q4km**, were used to plan and generate code as an one-shot attempt, then corrected by either manual code edits or follow up prompts.

# How to run

Install required packages to build.
These work for Ubuntu.

### install needed packages
    
```bash    
sudo apt update
sudo apt install build-essential cmake libboost-all-dev    
```

build-essential for g++ compiler
cmake for obviously cmake
libboost-all-dev for all boost libraries

### build and run

build
```bash
cmake -S . -B build # run these in project root folder
cmake --build build
```
run
```bash
./build/pi_calculator
```
