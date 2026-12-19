#ifndef MARKOV_H
#define MARKOV_H

using namespace std;
#include <vector>
#include <string>
#include <iostream>
#include <random>
#include <algorithm>
#include <cmath>

template <typename T>
int index_of(const vector<T>& v, const T& value){
	for (int i = 0; i < v.size(); i++){
		if (v[i] == value)
			return i;
	}
	return -1;
}

template <typename T>
vector<vector<T>> mat_mul(
		const vector<vector<T>>& A,
		const vector<vector<T>>& B){
	vector<vector<T>> C(A.size(), vector<T> (B[0].size(), 0));

	for (int i = 0 ; i < A.size(); i++){
		for (int j = 0; j < B[0].size(); j++){
			for (int k = 0; k < B.size(); k++){
				C[i][j] += A[i][k]*B[k][j];
			}
		}
	}
	return C;
}

template <typename T>
vector<vector<T>> abs_max_diff(
		const vector<vector<T>>& A,
		const vector<vector<T>>& B
		) {
	vector<vector<T>> C(A.size(), vector<T> (B[0].size(), 0) );
	if (A.size() == B.size() && A[0].size() == B[0].size()){
		
		for (int i = 0; i < A.size(); i++){
			for (int j = 0; j < B[0].size(); j++){
			C[i][j] = abs(A[i][j] - B[i][j]);
			}
		}
	}
	return C;
}

class Markov{
private:
	random_device rd;
	mt19937 gen{rd()};
	string current_state;
	vector<string> states{"up", "down", "unchanged"};
	vector<double> closes;
	struct TransitionResult{
		vector<vector<double>> T;
		vector<vector<double>> count_T;
	};
	TransitionResult result;
	vector<string> forecast;
	string initial_state;
	vector<string> flow;
	double threshold = 1e-10;
public:
	Markov(
		string current_state,
		string file_path
	      );

	TransitionResult t_mat();
	string step();
	vector<string> n_sim(int n);

	vector<vector<double>> n_step_prob(int n);
	vector<string> get_flow();
	vector<vector<double>> steady_state();
};

#endif
