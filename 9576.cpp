// https://www.acmicpc.net/problem/9576
// 책 나눠주기
// 이분 매칭
// 범위의 끝 값이 작은 순서대로 우선순위 큐 + 그리디로 풀이 가능
// 이분 매칭 연습을 위해 이분 매칭으로 풀이

#include <iostream>
#include <memory.h>
using namespace std;
int T, N, M;
int request[1001][2]; // request[student][A|B]
int visited[1001], match[1001]; // idx_book 에 대한 visited 와 match

bool dfs(int student) {
    for(int book = request[student][0]; book <= request[student][1]; book++) {
        if(visited[book]) {
            continue;
        }
        visited[book] = 1;
        if(!match[book] || dfs(match[book])) {
            match[book] = student;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0; // 이분 매칭에 필요한 값 초기화
    memset(match, 0, sizeof(match));
    for(int student = 1; student <= M; student++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(student)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        cin >> N >> M;
        for(int i = 1; i <= M; i++) {
            cin >> request[i][0] >> request[i][1];
        }
        cout << bipartite_matching() << '\n';
    }
    return 0;
}