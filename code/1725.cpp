// https://www.acmicpc.net/problem/1725
// 히스토그램
// 스택 or 분할 정복
// 스택을 활용하여 풀이함

#include <iostream>
#include <stack>
using namespace std;
int N, arr[100002], max_area;
stack<int> s;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    arr[N + 1] = 0; // [0,N) 구간을 확인한 후 스택에 남아있는 값을 처리하기 위해 가상의 0 추가(전역 변수라 이미 0)
    s.push(0);
    for(int i = 1; i <= N + 1; i++) { // [1,N] + (N+1)
        while(!s.empty() && arr[s.top()] > arr[i]) {
            // printf("i : %d, area : %d\n", i, arr[s.top()] * (i - s.top()));
            int cur = s.top();
            s.pop();
            max_area = max(max_area, arr[cur] * (i - s.top() - 1));
        }
        s.push(i);
    }
    cout << max_area;
    return 0;
}