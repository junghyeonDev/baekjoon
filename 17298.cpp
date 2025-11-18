// https://www.acmicpc.net/problem/17298
// 오큰수
// 스택
// 주어진 수열의 각 원소에 대해 자신보다 오른쪽에 있는 원소 중 큰 수 중 가장 왼쪽에 있는 값을 출력
// 각 원소를 스택이 비어있거나 스택의 top 보다 작으면 push
// 스택의 top 보다 원소의 값이 크면 그 값이 오큰수가 되므로 pop
// 위 과정을 모든 원소에 대해 반복

#include <iostream>
#include <stack>
#include <memory.h>
using namespace std;
int N;
int arr[1000000], NGE[1000000]; // NGE : 오큰수
stack<pair<int,int>> s; // index, value

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    memset(NGE, -1, sizeof(NGE)); // 아래 while 문에 의해 초기화되지 않은 경우 -1(NGE 존재x)

    int cur = 0;
    while(cur < N) {
        while(cur == 0 || s.empty() || (cur < N && s.top().second >= arr[cur])) {
            s.push({cur, arr[cur]});
            cur++;
        }
        while(!s.empty() && cur < N && s.top().second < arr[cur]) {
            NGE[s.top().first] = arr[cur];
            s.pop();
        }
    }
    for(int i = 0; i < N; i++) {
        cout << NGE[i] << ' ';
    }
    return 0;
}