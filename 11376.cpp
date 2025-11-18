// https://www.acmicpc.net/problem/11376
// 열혈강호 2
// 이분 매칭
// employee : work = 1 : 2
// 11375번(열혈강호)에서는 각 employee 를 work 에 매칭했지만
// 한 직원이 두 개의 일을 할 수 있으므로
// 이번 문제에서는 각 work 에 대해 employee 를 매칭하고
// 각 직원을 두 서로 다른 직원으로 간주(match[1001][2])

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, M;
int visited[1001], match[1001][2]; // employee 에 대한 visited 와 match
vector<int> employee_list[1001]; // 각 work 를 할 수 있는 employee list

bool dfs(int work) {
    for(int employee : employee_list[work]) {
        if(visited[employee]) {
            continue;
        }
        visited[employee] = 1;
        for(int i = 0; i < 2; i++) { // 각 employee 가 할 수 있는 두 일에 대해
            if(!match[employee][i] || dfs(match[employee][i])) {
                match[employee][i] = work;
                return true;
            }
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match)); // unnecessary
    for(int work = 1; work <= M; work++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(work)) {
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
            employee_list[work].push_back(employee);
        }
    }
    cout << bipartite_matching();
    return 0;
}