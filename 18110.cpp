#include <iostream>
#include <vector>
using namespace std;

int round(double n) {
    int in = (int)n;
    return n - in < 0.5 ? in : in + 1;
}

void print_vector(vector<int> v) {
    cout << "[ ";
    for(vector<int>::iterator iter = v.begin(); iter != v.end(); iter++) {
        cout << *iter << ", ";
    }
    cout << "]" << endl;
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

    vector<int> least; // front : least value
    vector<int> most; // front : most value
    int sum = 0, sum_least = 0, sum_most = 0;
    
    long unsigned int num_omit = round(0.15 * num_input);
    // cout << endl << "num_omit : " << num_omit << endl;
    for(int i = 0; i < num_input; i++) {
        int input;
        cin >> input;
        sum += input;
        if(least.size() < num_omit || (!least.empty() && input < least.back())) {
            if(least.size() == num_omit) {
                // cout << "least 자리 꽉, least에서 제거 : " << least.back() << endl;
                least.pop_back();
            }
            /* --- */
            if(least.empty()) {
                // cout << "공백 least, 삽입 : " << input << endl;
                least.push_back(input);
            } else {
                for(vector<int>::iterator iter = least.begin(); iter != least.end(); iter++) {
                    if(iter + 1 == least.end()) {
                        if(*iter < input) {
                            // cout << "least 마지막 값과 비교 후 뒤에 삽입 : " << input << endl;
                            least.push_back(input);
                        } else {
                            // cout << "least 마지막 값 비교 앞 삽입 : " << input << endl;
                            least.insert(iter, input);
                        }
                        break;
                    } else if(*iter >= input) {
                        // cout << *iter << " 앞에 " << input << "삽입" << endl;
                        least.insert(iter, input);
                        break;
                    }
                }
            }
            /* --- */
        }
        if(most.size() < num_omit || (!most.empty() && input > most.back())) {
            if(most.size() == num_omit) {
                // cout << "most 자리 꽉, most에서 제거 : " << most.back() << endl;
                most.pop_back();
            }
            /* --- */
            if(most.empty()) {
                // cout << "공백 most, 삽입 : " << input << endl;
                most.push_back(input);
            } else {
                for(vector<int>::iterator iter = most.begin(); iter != most.end(); iter++) {
                    if(iter + 1 == most.end()) {
                        if(*iter > input) {
                            // cout << "most 마지막 값과 비교 후 뒤에 삽입 : " << input << endl;
                            most.push_back(input);
                        } else {
                            // cout << "most 마지막 값 비교 앞 삽입 : " << input << endl;
                            most.insert(iter, input);
                        }
                        break;
                    } else if(*iter <= input) {
                        // cout << *iter << " 앞에 " << input << "삽입" << endl;
                        most.insert(iter, input);
                        break;
                    }
                }
            }
            /* --- */
        }
    }
    for(int i = 0; i < num_omit; i++) {
        sum_least += least.at(i);
        sum_most += most.at(i);
    }

    cout << round((double)(sum - sum_least - sum_most) / (num_input - num_omit * 2));
    return 0;
}