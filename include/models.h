#ifndef MODELS_H
#define MODELS_H

#include <vector>

std::vector<double> markov_chain(double initial_value, double variance, int time_steps, double expected_return);
std::vector<double> geometric_brownian_motion(double initial_value, double variance, int time_steps, double expected_return);

#endif
