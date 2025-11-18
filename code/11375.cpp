// https://www.acmicpc.net/problem/11375
// 열혈강호
// 이분 매칭
// employee : work = 1 : 1

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, M;
int visited[1001], match[1001]; // work 에 대한 visited 와 match(=assign)
vector<int> work_list[1001];

bool dfs(int employee) {
    for(int work : work_list[employee]) {
        if(visited[work]) {
            continue;
        }
        visited[work] = 1;
        if(!match[work] || dfs(match[work])) {
            match[work] = employee;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match)); // unnecessary
    for(int employee = 1; employee <= N; employee++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(employee)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int employee = 1; employee <= N; employee++) {
        int length;
        cin >> length;
        for(int i = 0; i < length; i++) {
            int work;
            cin >> work;
            work_list[employee].push_back(work);
        }
    }
    cout << bipartite_matching();
    return 0;
}