// https://www.acmicpc.net/problem/17299
// 오등큰수
// 스택
// 17298번(오큰수)에서 수가 아닌 출혈빈도(counter)를 비교하는 것으로 수정

#include <iostream>
#include <map>
#include <stack>
#include <memory.h>
using namespace std;
int N;
int arr[1000000], counter[1000001], NGE[1000000]; // NGE : 오큰수
stack<pair<int,int>> s; // index, value

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        counter[arr[i]]++;
    }
    memset(NGE, -1, sizeof(NGE)); // 아래 while 문에 의해 초기화되지 않은 경우 -1(NGE 존재x)

    int cur = 0;
    while(cur < N) {
        while(cur == 0 || s.empty() || (cur < N && counter[s.top().second] >= counter[arr[cur]])) {
            s.push({cur, arr[cur]});
            cur++;
        }
        while(!s.empty() && cur < N && counter[s.top().second] < counter[arr[cur]]) {
            NGE[s.top().first] = arr[cur];
            s.pop();
        }
    }
    for(int i = 0; i < N; i++) {
        cout << NGE[i] << ' ';
    }
    return 0;
}