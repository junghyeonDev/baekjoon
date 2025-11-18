// https://www.acmicpc.net/problem/11377
// 열혈강호 3
// 이분 매칭, 최대 유량
// N 명 중 K 명이 일을 2 개 할 수 있음
//  -> N 명에 대해 하나씩 이분매칭 후
//  -> 최대 K 명에 대해 추가로 이분매칭

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, M, K;
int visited[1001], match[1001]; // work 에 대한 visited 와 match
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

int bipartite_matching(int max_matched) {
    int matched = 0;
    // memset(match, 0, sizeof(match));
    for(int employee = 1; employee <= N; employee++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(employee)) {
            matched++;
            if(matched == max_matched) {
                break;
            }
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M >> K;
    for(int employee = 1; employee <= N; employee++) {
        int length;
        cin >> length;
        for(int i = 0; i < length; i++) {
            int work;
            cin >> work;
            work_list[employee].push_back(work);
        }
    }
    cout << bipartite_matching(N) + bipartite_matching(K);
    return 0;
}