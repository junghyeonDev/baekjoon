// https://www.acmicpc.net/problem/2812
// 크게 만들기
// 그리디, 스택
// 단조 감소와 비슷하게 구현하지만 K 로 인해 결과적으로 단조감소가 아닌 경우가 발생한다.
// 7 3
// 1231234
// K 번 지워야하는데 이미 단조 감소인 경우 K 번 보다 적게 지워지는 경우도 있다.
// 5 1
// 54321

#include <iostream>
#include <algorithm>
#include <stack>
#include <string>
using namespace std;
int N, K;
string num, res;
stack<char> s;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K >> num;
    for(int i = 0; i < N; i++) {
        while(K > 0 && !s.empty() && s.top() < num[i]) {
            s.pop();
            K--;
        }
        s.push(num[i]);
    }
    while(K--) s.pop();
    while(!s.empty()) {
        res += s.top();
        s.pop();
    }
    reverse(res.begin(), res.end());
    cout << res;
    return 0;
}