// https://www.acmicpc.net/problem/16946
// 벽 부수고 이동하기 4
// 그래프 탐색

#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int N, M, map[1000][1000], visited[1000][1000], branch_size[1000][1000];
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void bfs(int start_x, int start_y) {
    static int idx_branch = 0;
    idx_branch++;
    vector<pair<int,int>> branch;
    queue<pair<int,int>> q;
    visited[start_x][start_y] = 1;
    q.push({start_x, start_y});
    branch.push_back({start_x, start_y});
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int x = p.first;
        int y = p.second;
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M || map[nx][ny] == 1 || visited[nx][ny]) {
                continue;
            }
            visited[nx][ny] = true;
            q.push({nx, ny});
            branch.push_back({nx, ny});
        }
    }
    for(pair<int,int>& p : branch) {
        visited[p.first][p.second] = idx_branch;
        branch_size[p.first][p.second] = branch.size();
    }
}

void solve() {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == 0 && !visited[i][j]) {
                bfs(i, j);
            }
        }
    }
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == 0) {
                cout << 0;
                continue;
            }
            int sum = 1;
            vector<int> branch_used;
            for(int k = 0; k < 4; k++) {
                int x = i + dx[k];
                int y = j + dy[k];
                if(x < 0 || x >= N || y < 0 || y >= M || map[x][y] == 1) {
                    continue;
                }
                int cur_branch = visited[x][y];
                bool used = false;
                for(int b : branch_used) {
                    if(b == cur_branch) {
                        used = true;
                        break;
                    }
                }
                if(!used) {
                    branch_used.push_back(cur_branch);
                    sum += branch_size[x][y];
                }
            }
            cout << sum % 10;
        }
        cout << '\n';
    }
}

int main() { 
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            char c;
            cin >> c;
            map[i][j] = (c == '1'); // 1 : 벽(이동불가능), 0 : 이동가능
        }
    }
    solve();
    return 0;
}