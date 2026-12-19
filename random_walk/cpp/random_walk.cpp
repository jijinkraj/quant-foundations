#include "random_walk.h"
#include <random>
#include <cmath>

RandomWalk::RandomWalk(double starting_money,
               double target,
               double bet_size,
               double win_probability
	       ):
	starting_money(starting_money),
	target(target),
	bet_size(bet_size),
	win_probability(win_probability)
	{
	}

vector<double> RandomWalk::walk(){
	double money(starting_money);
	vector<double> history;
	random_device rd;
	mt19937 gen(rd());
	bernoulli_distribution win(win_probability);

	while(money != 0 && money != target){
		if(win(gen)){
			money += bet_size;
		}
		else{
			money -= bet_size;
		}
		history.push_back(money);
	}
	return history;
	}

vector<vector<double>> RandomWalk::run_simulations(int number){
	vector<vector<double>> sim_history;

	for(int i = 0; i < number; i++){
		sim_history.push_back(walk());
	}
	return sim_history;
	}
double RandomWalk::ruin_prob(int n){
	int ruined = 0;
	double prob;
	vector<vector<double>> sim_history = run_simulations(n);
	
	for(int i = 0; i < n; i++){
		if(sim_history[i].back() == 0){
			ruined +=1;
		}
	}
	prob = static_cast<double> (ruined) / n;
	return prob;
	}

double RandomWalk::theoretical_ruin_prob(){
	double theo;
	double N;
	double a;
	double p_q;

	if(win_probability == 0.5){
		theo = (target - starting_money) / target;
	}
	else{
		N = (target / bet_size);
		a =  (starting_money / bet_size);
		p_q = (1 - win_probability) / win_probability;
		theo = (pow(p_q,N) - pow(p_q,a)) / (pow(p_q, N) -1);
	}
	return theo;
	}

