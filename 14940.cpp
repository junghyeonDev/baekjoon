#include <iostream>
#include <queue>
using namespace std;
int N, M;
int map[1000][1000] = {0};
int visited[1000][1000] = {0};
int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int xStart, yStart;
    cin >> N >> M;

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++ ){
            cin >> map[i][j];
            if(map[i][j] == 2) {
                xStart = i;
                yStart = j;
            }
        }
    }

    queue<pair<int,int>> q;
    q.push(make_pair(xStart, yStart));
    // q.push({xStart,yStart});
    visited[xStart][yStart] = 1;
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int x = p.first;
        int y = p.second;
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx >= 0 && nx < N && ny >= 0 && ny < M) {
                if(visited[nx][ny] == 0 && map[nx][ny] != 0) {
                    visited[nx][ny] = visited[x][y] + 1;
                    q.push(make_pair(nx, ny));
                    // q.push({nx, ny});
                }
            }
        }
    }

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            if(map[i][j] == 0) {
                cout << 0 << ' ';
            } else {
                cout << visited[i][j] - 1 << ' ';
            }
        }
        cout << '\n';
    }
}