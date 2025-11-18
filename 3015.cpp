// https://www.acmicpc.net/problem/3015
// 오아시스 재결합
// 스택
// 수열 arr 에서 max(arr[i]~arr[j]) <= min(arr[i],arr[j]) 인 (i,j) 의 쌍의 수를 출력

#include <iostream>
#include <stack>
using namespace std;
int N, arr[500000];
long long result = 0;
stack<pair<int,int>> s; // <height, same_height>

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    for(int i = 0; i < N; i++) {
        int cur = arr[i], same_height = 1;
        // 앞 사람(s.top()) 중 본인(cur)보다 키가 작으면 pop
        while(!s.empty() && s.top().first <= cur) {
            result += s.top().second; // s.top() 보다 크거나 같은 사람은 모두 cur 을 볼 수 있음
            if(s.top().first == cur) { // 키가 같으면
                same_height += s.top().second; // 카운트
            }
            s.pop();
        }
        // stack 의 first 요소 : monotonic decreasing
        if(!s.empty()) { // 앞 사람 중 x 보다 큰 사람
            result++;
        }
        s.push({cur, same_height});
    }
    cout << result;
    return 0;
}