// https://www.acmicpc.net/problem/1444
// 숌 언어
// 이분 매칭
// Aa ~ Zz + aA ~ zZ 인덱싱
// 문자열의 시작과 끝은 이분 매칭과 무관하게 필요한 단어이므로 adj 에서 제외 후 따로 카운트
// index(s[i - 1], s[i]) 와 index(s[i], s[i + 1]) 연결 후 이분 매칭

#include <iostream>
#include <memory.h>
#include <string>
#include <vector>
#define NODE 26 * 26 * 2 + 1
using namespace std;
int visited[NODE], match[NODE];
string s;
vector<int> adj[NODE];

// c1, c2 중 하나는 소문자, 하나는 대문자
// [Aa, ... Zz, aA, ... zZ] 각 idx = 1 ~ 1352(=26*26*2)
int index(char c1, char c2) {
    if(c1 <= 'Z') {
        return (c1 - 'A') * 26 + (c2 - 'a') + 1;
    }
    return (c1 - 'a') * 26 + (c2 - 'A') + 1 + 26 * 26;
}

bool dfs(int node) {
    visited[node] = 1;
    for(int next : adj[node]) {
        if(!match[next] || (!visited[match[next]] && dfs(match[next]))) {
            match[next] = node;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    for(int i = 1; i <= 26 * 26; i++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(i)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> s;
    int start = index(s[0], s[1]);
    int end = index(s[s.size() - 2], s[s.size() - 1]);
    for(int i = 1; i + 1 < s.size(); i++) {
        int from = index(s[i - 1], s[i]);
        int to = index(s[i], s[i + 1]);
        if(from == start || from == end || to == start || to == end) {
            continue;
        }
        adj[from].push_back(to);
        adj[to].push_back(from);
    }
    cout << (start == end ? 1 : 2) + bipartite_matching();
    return 0;
}