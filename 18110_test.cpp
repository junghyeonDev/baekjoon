#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#define MAX_INPUT_VALUE 30
#define MIN_INPUT_VALUE 1
// #define MAX_INPUT_COUNT 300000
#define MAX_INPUT_COUNT 100
using namespace std;

int round(double n);
void print_vector(vector<int> v);
void print_vector_abbr(vector<int> v);
vector<int> inputGenerator();
int averageCorrect(vector<int> input);
int averageTest(vector<int> input);

int main() {
    cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    vector<int> input = inputGenerator();

    cout << "input length : " << input.size() << endl;
    print_vector_abbr(input);
    int result_correct = averageCorrect(input);
    int result_test = averageTest(input);
    cout << "result_correct : " << result_correct << endl;
    cout << "result_test : " << result_test << endl;

    // can be repeated, weigthed random number needed
    if(result_correct == result_test) {
        cout << "correct" << endl;
    } else {
        cout << "incorrect" << endl;
    }
}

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

void print_vector_abbr(vector<int> v) {
    int abbr[30] = {0};
    for(vector<int>::iterator iter = v.begin(); iter != v.end(); iter++) {
        abbr[*iter - 1]++;
    }
    for(int i = 0; i < MAX_INPUT_VALUE; i++) {
        cout << "value " << i + 1 << " : " << abbr[i] << endl;
    }
}

vector<int> inputGenerator() {
    vector<int> generated;
    srand(time(NULL));
    int input_count = rand() % (MAX_INPUT_COUNT + 1);
    // cout << "input_count : " << input_count << endl;
    for(int i = 0; i < input_count; i++) {
        int input = (rand() % MAX_INPUT_VALUE) + MIN_INPUT_VALUE;
        generated.push_back(input);
    }
    return generated;
}

int averageCorrect(vector<int> inputs) {
    int num_input = inputs.size();
    if(num_input == 0) {
        return 0;
    }

    int sum = 0, sum_omit = 0;
    
    long unsigned int num_omit = round(0.15 * num_input);
    for(int i = 0; i < num_input; i++) {
        sum += inputs.at(i);
    }

    sort(inputs.begin(), inputs.end());
    for(int i = 0; i < num_omit; i++) {
        sum_omit += (inputs.at(i) + inputs.at(num_input - i - 1));
    }
    return round((double)(sum - sum_omit) / (num_input - num_omit * 2));
}

int averageTest(vector<int> inputs) {
    int num_input = inputs.size();
    if(num_input == 0) {
        return 0;
    }

    vector<int> least; // front : least value
    vector<int> most; // front : most value
    int sum = 0, sum_least = 0, sum_most = 0;
    
    long unsigned int num_omit = round(0.15 * num_input);
    // cout << endl << "num_omit : " << num_omit << endl;
    for(int i = 0; i < num_input; i++) {
        int input = inputs.at(i);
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
                        // cout << "least 중간, " << *iter << " 와 " << *(iter+1) << " 사이에 삽입 : " << input << endl;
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
                        // cout << "most 중간, " << *iter << " 와 " << *(iter+1) << " 사이에 삽입 : " << input << endl;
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
        // cout << "least " << i << "번 : " << least.at(i) << endl;
        // cout << "most " << i << "번 : " << most.at(i) << endl;
    }

    cout << "test sum : " << sum << endl;
    cout << "test sum_omit : " << sum_least + sum_most << endl;
    return round((double)(sum - sum_least - sum_most) / (num_input - num_omit * 2));
}