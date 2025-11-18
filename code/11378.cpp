// https://www.acmicpc.net/problem/11378
// 열혈강호 4
// 이분 매칭, 최대 유량
// 벌점과 관계없이 직원 한 명당 기본적으로 하나의 일을 할 수 있으므로 먼저 하나 배정
// 이후 추가 배정 가능할 때(벌점이 남아있을 때)까지 배정
// 더 이상 배정이 불가능하면 총 배정된 일을 개수 출력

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

int bipartite_matching(int additional_matched) {
    int matched = 0;
    // memset(match, 0, sizeof(match));
    // 각 직원에게 최대 하나의 일 먼저 배정
    for(int employee = 1; employee <= N; employee++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(employee)) {
            matched++;
        }
    }
    // 이후 최대 K(additional_matched) 번 가능한 만큼 추가 배정
    while(true) {
        int cur_matched = 0;
        for(int employee = 1; employee <= N; employee++) {
            memset(visited, 0, sizeof(visited));
            if(dfs(employee) && cur_matched < additional_matched) {
                cur_matched++;
            }
        }
        if(cur_matched == 0) {
            break;
        }
        matched += cur_matched;
        additional_matched -= cur_matched;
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
    cout << bipartite_matching(K);
    return 0;
}