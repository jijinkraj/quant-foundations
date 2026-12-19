#include "random_walk.h"
#include <iostream>
using namespace std;

int main(){
	RandomWalk game(500, 1000, 50, 0.5);
	auto history = game.walk();
	
	for(int i = 0; i < history.size(); i++){
		cout << history[i] << endl;
	}
	auto sim_history = game.run_simulations(10);
	for(int i = 0; i < sim_history.size(); i++){
		cout << "simulation" << i+1 <<endl;
		for(int j = 0; j < sim_history[i].size(); j++){
			cout << sim_history[i][j] << " ";
		}
		cout << endl;
	}

	double ruin = game.ruin_prob(100);
	cout << "You have a winning chance of: " << (1-ruin) << endl;

	double theo = game.theoretical_ruin_prob();
	cout << "Theo is: " << theo << endl;
}
