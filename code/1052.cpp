// https://www.acmicpc.net/problem/1052
// 물병
// 수학, 그리디, 비트마스킹

#include <iostream>
using namespace std;
int N, K, result;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 24; i >= 0; i--) { // (1 << 24) > 10^7
        if(N & (1 << i)) {
            N ^= (1 << i); // 그리디하게 K 를 N 의 최대 2^i 자리로 분배
            K--;
            if(K == 0) {
                if(N == 0) { // K 가 충분히 큼
                    result = 0;
                    break;
                }
                result = (1 << (i + 1)) - (N | (1 << i)); // K 가 부족하므로 최소량만 구매
                break;
            }
        }
    }
    cout << result;    
    return 0;
}