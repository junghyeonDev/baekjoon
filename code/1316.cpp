// https://www.acmicpc.net/problem/1316
// 그룹 단어 체커
// 문자열, 구현

#include <iostream>
#include <string>
#include <memory.h>
using namespace std;
int N, result;
bool visited['z' - 'a' + 1]; // ~= already included group or not
string s;

bool is_group_word(string& s) {
    memset(visited, false, sizeof(visited));
    bool result = true;
    char cur;
    for(char c : s) {
        if(c != cur && visited[c - 'a']) {
            result = false;
            break;
        }
        if(c == cur) {
            continue;
        }
        cur = c;
        visited[c - 'a'] = 1;
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> s;
        if(is_group_word(s)) {
            result++;
        }
    }
    cout << result;
    return 0;
}