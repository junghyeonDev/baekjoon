// https://www.acmicpc.net/problem/1057
// 토너먼트
// 수학, 브루트포스
// 2명씩 짝지어 대결, 번호가 0~N-1 일 때 2로 나눈 값이 조번호, 조번호가 같아질 때까지 반복, N은 불필요

#include <iostream>
using namespace std;
int N, kim, lim, num_round;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> kim >> lim;
    kim--; lim--;
    while(true) {
        num_round++;
        kim /= 2; lim /= 2;
        if(kim == lim) {
            break;
        }
    }
    cout << num_round;
    return 0;
}