// https://www.acmicpc.net/problem/1644
// 소수의 연속합
// 에라토스테네스의 체 + 슬라이딩 윈도우 or 투포인터

#include <iostream>
#include <vector>

using namespace std;
int N, result;
bool n[4000001];
vector<int> prime;

void make_prime_number() {
    int num = 2;
    while(num <= N) {
        while(n[num]) {
            num++;
        }
        prime.push_back(num);
        int cur = num;
        while(cur <= N) {
            n[cur] = true;
            cur += num;
        }
    }
}

void sliding_window() {
    int sum = prime[0];
    int num_prime = prime.size();
    int from = 0, to = 0;
    while(to < num_prime) {
        if(sum >= N) {
            if(sum == N) {
                sum += prime[++to];
                result++;
            }
            sum -= prime[from++];
        } else if(sum < N) {
            sum += prime[++to];
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    make_prime_number();
    if(N > 1) {
        sliding_window();
    }
    cout << result;
    return 0;
}