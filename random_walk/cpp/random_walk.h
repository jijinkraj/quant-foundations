#ifndef RANDOM_WALK_H
#define RANDOM_WALK_H

#include <vector>
#include <random>

using namespace std;

class RandomWalk{
private:
    double starting_money;
    double target;
    double bet_size;
    double win_probability;


public:
    RandomWalk(double starting_money,
               double target,
               double bet_size,
               double win_probability);

    vector<double> walk();
    vector<vector<double>> run_simulations(int number);
    double ruin_prob(int n);
    double theoretical_ruin_prob();
};

#endif
