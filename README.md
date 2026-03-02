Project Overview

This project was developed for the Introduction to AI curricular unit.
Developed in C, it focuses on solving a combinatorial optimization problem, selecting exactly m locations from a set to maximize their average geographical distance.

Technical Implementation
* Local Search: Includes Hill Climbing and Simulated Annealing (SA).
* Neighborhoods: Uses Swap(1,1) and Swap(2,2) strategies to explore solutions.
* Evolutionary Algorithms: Features population-based evolution with Tournament
and Roulette selection methods.
* Genetic Operators: Implements One-Point/Uniform Crossover and specialized
mutation swaps.
* Constraint Handling: Uses Repair and Penalty strategies to ensure solution
validity (exactly m points).
* Hybrid Models: Combines Evolutionary Algorithms with Local Search (EA + HC)
to balance execution time and solution quality.

Key Skills Demonstrated
* Proficiency in C programming for algorithmic optimization.
* Design and tuning of metaheuristics and fitness functions.
* Experimental analysis with 30 runs per instance to ensure robust results.
