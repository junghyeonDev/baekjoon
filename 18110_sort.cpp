#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void Print(vector<int> v) {
    cout << "vector : ";
    for(int i = 0; i < v.size(); i++) {
        cout << v.at(i) << " ";
    }
    cout << endl;
}

int round(double n) {
    int in = (int)n;
    return n - in < 0.5 ? in : in + 1;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
    int num_input;
    cin >> num_input;
    if(num_input == 0) {
        cout << 0;
        return 0;
    }

    vector<int> inputs;
    int sum = 0, sum_omit = 0;
    
    long unsigned int num_omit = round(0.15 * num_input);
    for(int i = 0; i < num_input; i++) {
        int input;
        cin >> input;
        sum += input;
        inputs.push_back(input);
    }
    Print(inputs);
    cout << "num_input : " << num_input << endl;
    cout << "num_omit : " << num_omit << endl;

    sort(inputs.begin(), inputs.end());
    for(int i = 0; i < num_omit; i++) {
        sum_omit += (inputs.at(i) + inputs.at(num_input - i - 1));
    }
    Print(inputs);

    cout << "0 : " << inputs.at(0) << endl;
    cout << "4 : " << inputs.at(4) << endl;
    cout << "sum : " << sum << endl;
    cout << "sum_omit : " << sum_omit << endl;
    cout << round((double)(sum - sum_omit) / (num_input - num_omit * 2));
    return 0;
}