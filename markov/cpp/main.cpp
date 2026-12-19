#include "markov.h"

int main(){
	Markov test("up", "markov/cpp/data/sp500_1950_2018.csv");

	auto result = test.t_mat();

	for (int i = 0; i < result.T.size(); i++){
		for (int j = 0; j < result.T[i].size(); j++){
			cout << result.T[i][j] << " ";
		}
		cout << endl;
	}

	cout << endl;

	for (int i = 0; i < result.count_T.size(); i++){
		for (int j = 0; j < result.count_T[i].size(); j++){
			cout << result.count_T[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;
	string a = test.step();
	cout << a << endl;

	cout <<  endl;

	vector<string> frcst = test.n_sim(30);

	for (int i = 0; i < frcst.size(); i++){
		cout << frcst[i] << endl;
	}
	
//	cout << endl;
	auto prob_vec = test.n_step_prob(100);
//	for (int i = 0; i < prob_vec.size(); i++){
//		for (int j = 0; j < prob_vec[i].size(); j++){
//		cout << steady_state[i][j] << " " << endl;
//		}
//	}
	cout << endl;

//	auto flow = test.get_flow();
//	for (int i = 0; i < flow.size(); i++){
//		cout << flow[i] << endl;
//		}
//
//	cout << endl;
	
	auto steady_state = test.steady_state();
	for (int i = 0; i < steady_state.size(); i++){
		for (int j = 0; j < steady_state[i].size(); j++){
		cout << steady_state[i][j] << " ";
		}
		cout << endl;
	}

}
