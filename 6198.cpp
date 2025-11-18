// https://www.acmicpc.net/problem/6198
// 옥상 정원 꾸미기
// 스택
// monotone stack, 17298번(오큰수)와 유사

#include <iostream>
#include <stack>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, H;
    long long result = 0;
    stack<int> s;

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> H;
        while(!s.empty() && s.top() <= H) {
            s.pop();
        }
        result += s.size();
        s.push(H);
    }
    cout << result;
    return 0;
}