// https://www.acmicpc.net/problem/1013.cpp
// Contact
// 정규표현식
// 패턴 : (100+1+ | 01)+

#include <iostream>
#include <string>
#include <regex>
using namespace std;
regex e("(100+1+|01)+");

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        string s;
        cin >> s;
        cout << (regex_match(s, e) ? "YES" : "NO") << '\n';
    }
    return 0;
}