// https://www.acmicpc.net/problem/2023
// 신기한 소수
// 소수 판정, 백트래킹, dfs
// 첫 시작을 2,3,5,7,9

#include <iostream>
#include <vector>
using namespace std;
int N, num_list[4] = {1,3,7,9};
vector<int> res;

bool is_prime(int n) {
    for(int i = 2; i * i <= n; i++)
        if(n % i == 0)
            return false;
    return true;
}

void backtracking(int num, int digit) {
    if(digit == N - 1) {
        res.push_back(num);
        return;
    }
    for(int i = 0; i < 4; i++) {
        int next = 10 * num + num_list[i];
        if(!is_prime(next)) continue;
        backtracking(next, digit + 1);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 2; i <= 9; i++)
        if(is_prime(i))
            backtracking(i, 0);
    sort(res.begin(), res.end());
    for(int num : res)
        cout << num << '\n';
    return 0;
}