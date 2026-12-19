#include "markov.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <stdexcept>

Markov::Markov(string current_state,
		string file_path):
		current_state(current_state),
		initial_state(current_state){

		ifstream file(file_path);
		string line;
		
		getline(file, line);

		while(getline(file, line)){
			stringstream ss(line);
			string field;

			for (int i = 0; i < 5; i++){
				getline(ss, field, ',');
			}

			double close = stod(field);
			closes.push_back(close);
		}
}

Markov::TransitionResult Markov::t_mat(){
	vector<vector<double>> count_T(3, vector<double> (3,0));
	vector<vector<double>> T(3, vector<double> (3,0));
	vector<double> r;
	int i, j, current, next;

	for (i = 0; i < closes.size() - 1; i++){
		r.push_back((closes[i+1] - closes[i]) / closes[i]);
	}

	auto checker = [](double num){
		if (num > 0) return 0;
		else if (num < 0) return 1;
		else return 2;
	};
	
	for (i = 0; i < r.size() - 1; i++){
		current = checker(r[i]);
		next = checker(r[i+1]);
		count_T[current][next] += 1;
	}

	for (i = 0; i < count_T.size(); i++){
		double total = 0;
		for (j = 0; j < count_T[i].size(); j++){
			total += count_T[i][j];
		}
		for (j = 0; j < count_T[i].size(); j++){
			T[i][j] = count_T[i][j] / total;
		}
	}

	result.T = T;
	result.count_T = count_T;

	return result;
}

string Markov::step(){
	int index;
	index = index_of(states, current_state);	
	discrete_distribution<int> dist(result.T[index].begin(), result.T[index].end());
	int next_index = dist(gen);
	current_state = states[next_index]; 
	return current_state;
}

vector<string> Markov::n_sim(int n ){
	for (int i = 0 ; i < n ; i++){
		forecast.push_back(step());
	}
	return forecast;
}

vector<vector<double>> Markov::n_step_prob(int n){
	vector<vector<double>> prob_vector(1, vector<double> (3,0));
	int current_index = index_of(states, initial_state);
	prob_vector[0][current_index] = 1.0;

	for (int i = 0; i < n ; i++){
		prob_vector = mat_mul(prob_vector, result.T);
		auto it = max_element(prob_vector[0].begin(), prob_vector[0].end());
		int max_ind = it - prob_vector[0].begin();
		flow.push_back(states[max_ind]);
	}
	return prob_vector;
}

vector<string> Markov::get_flow(){
	return flow;
}

vector<vector<double>> Markov::steady_state(){
	vector<vector<double>> p, p_new, md;
	vector<vector<double>> prob_vector(1, vector<double> (3,0));
	int current_index = index_of(states, initial_state);

	prob_vector[0][current_index] = 1.0;
	p = prob_vector;
	
	while (true) {
		p_new = mat_mul(p, result.T);
		md = abs_max_diff(p_new, p);
		auto it = *max_element(md[0].begin(), md[0].end());
		if (it < threshold) break;
		p = p_new;
	}
	return p_new;
}
