#include <string>
#include <vector>
#include <optional>
#include <random>
#include <map>

using namespace std;

class CoinFlip{
public:
	int num_flips;
	vector<string> outcomes;
	vector<string> results;


	CoinFlip(
		int num_flips, 
		optional<vector<string>> outcomes = nullopt
	) : num_flips(num_flips),
	    outcomes(outcomes.value_or(vector<string> {"Heads", "Tails"}
	)),
	results(){
	}

	void flip(){
		results.clear();
		random_device rd;
		mt19937 gen(rd());
		uniform_int_distribution<int> dist(0, outcomes.size() -1 );

		for (int i = 0; i < num_flips; i++){
			results.push_back(outcomes[dist(gen)]);
		}
	}

	map<string, map<string, double>> counts(){
		map<string, int> counts;

		for (string item: results){
			counts[item]++;
			}

		map<string, map<string, double>> summary;

		for (auto things: counts){
			summary[things.first]["count"] = things.second;
			summary[things.first]["percent"] = (
					static_cast<double> (things.second) / num_flips) *100;
		}
		return summary;

	}
};

#include <iostream>

int main() {
        CoinFlip coin(10000);
        coin.flip();
        for (auto& [outcome, stats] : coin.counts()) {
                cout << outcome << ": " << stats["count"]
                     << " (" << stats["percent"] << "%)" << endl;
        }
        return 0;
}
