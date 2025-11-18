// https://www.acmicpc.net/problem/11003
// 최솟값 찾기
// 덱, 덱을 이용한 최댓값 트릭(deque_trick), 단조 덱
// monotone increasing deque 상태를 유지하여 최솟값을 구함, index 을 함께 저장하여 범위 확인

#include <iostream>
#include <deque>
#define value first
#define index second
using namespace std;
int N, L;
deque<pair<int,int>> dq; // <value,index>

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> L;
    for(int i = 1, num; i <= N; i++) {
        cin >> num;
        if(!dq.empty() && dq.front().index < i - L + 1)
            dq.pop_front();
        while(!dq.empty() && dq.back().value > num)
            dq.pop_back();
        dq.push_back({num, i});
        cout << dq.front().value << ' ';
    }
    return 0;
}