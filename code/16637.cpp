// https://www.acmicpc.net/problem/16637
// 괄호 추가하기
// 브루트포스

#include <iostream>
#include <algorithm>
#include <string>
#define NONE (-1e18)
using namespace std;
int N;
string s;
long long res = NONE;

long long cal(int n1, char op, int n2) {
	if(op == '+') return n1 + n2;
	if(op == '-') return n1 - n2;
	if(op == '*') return n1 * n2;
	return NONE;
}

void dfs(int idx, long long value) {
	if(idx == N - 1) {
		res = max(res, value);
		return;
	}
	if(idx + 2 < N) { // 다음 수가 존재 -> cal(현재,다음)
		dfs(idx + 2, cal(value, s[idx + 1], s[idx + 2] - '0'));
	}
	if(idx + 4 < N) { // 다다음 수가 존재 -> cal(현재,op,(다음,다다음))
		long long nvalue = cal(s[idx + 2] - '0', s[idx + 3], s[idx + 4] - '0');
		dfs(idx + 4, cal(value, s[idx + 1], nvalue));
	}
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> s;
	dfs(0, s[0] - '0');
	cout << res;
    return 0;
}