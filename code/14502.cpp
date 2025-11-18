// https://www.acmicpc.net/problem/14502
// 연구소
// 브루트포스, 그래프 순회

#include <iostream>
#include <queue>
#include <memory.h>
#define MAX(x,y) ((x) > (y) ? (x) : (y))
using namespace std;
int N, M, result;
int map[9][9];
int visited[9][9];
int num_safe, num_virus;
int virus[10][2];
int wall_added[3][2];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

bool is_wall(int x, int y) {
    bool result = false;
    for(int i = 0; i < 3; i++) {
        if(wall_added[i][0] == x && wall_added[i][1] == y) {
            result = true;
            break;
        }
    }
    return result;
}

void contaminate() {
    int num_contaminated = 0;
    memset(visited, 0, sizeof(visited));
    queue<pair<int,int>> q;
    for(int v = 0; v < num_virus; v++) {
        q.push({virus[v][0], virus[v][1]});
    }
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int x = p.first;
        int y = p.second;
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 1 || nx > N || ny < 1 || ny > M || 
               visited[nx][ny] || map[nx][ny] != 0 || is_wall(nx, ny)) {
                continue;
            }
            q.push({nx, ny});
            visited[nx][ny] = 1;
            num_contaminated++;
        }
    }
    result = MAX(result, num_safe - num_contaminated - 3);
}

void backtracking(int cnt, int idx) {
    if(cnt == 3) {
        contaminate();
        return;
    }
    for(int i = idx; i <= N * M; i++) {
        int x = (i - 1) / M + 1;
        int y = (i - 1) % M + 1;
        if(map[x][y] == 0) {
            wall_added[cnt][0] = x;
            wall_added[cnt][1] = y;
            backtracking(cnt + 1, i + 1);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            cin >> map[i][j];
            if(map[i][j] == 0) {
                num_safe++;
            } else if(map[i][j] == 2) {
                virus[num_virus][0] = i;
                virus[num_virus][1] = j;
                num_virus++;
            }
        }
    }

    backtracking(0, 1);
    cout << result;
    return 0;
}