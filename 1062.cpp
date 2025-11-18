// https://www.acmicpc.net/problem/1062
// 가르침
// 백트래킹, 브루트포스

#include <iostream>
#include <string>
#include <vector>
using namespace std;
int N, K, used[26], result;
vector<string> word;

int count_word() {
    int cnt = 0;
    for(string &s : word) {
        bool valid = true;
        for(char c : s) {
            if(!used[c - 'a']) {
                valid = false;
                break;
            }
        }
        if(valid) {
            cnt++;
        }
    }
    return cnt;
}

void backtracking(char c, int k) {
    if(k == 0 || c > 'z') {
        result = max(result, count_word());
        return;
    }
    if(used[c - 'a']) {
        backtracking(c + 1, k);
        return;
    }
    used[c - 'a'] = 1;
    backtracking(c + 1, k - 1);
    used[c - 'a'] = 0;
    backtracking(c + 1, k);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    used['a' - 'a'] = used['c' - 'a'] = used['i' - 'a'] = used['n' - 'a'] = used['t' - 'a'] = 1;
    cin >> N >> K;
    for(int i = 0; i < N; i++) {
        string s;
        cin >> s;
        word.push_back(s);
    }
    if(K >= 5) {
        backtracking('a', K - 5);
    }
    cout << result;
    return 0;
}