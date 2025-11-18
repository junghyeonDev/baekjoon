#include <iostream>
#include <queue>
using namespace std;
int N, M;
int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};
int map[600][600] = {0};
int visited[600][600] = {0};

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);    
    
    int numMeet = 0;
    int xStart, yStart;
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            // O, X, P, I
            char input;
            cin >> input;
            switch (input)
            {
            case 'O':
                map[i][j] = 1;
                break;
            case 'P':
                map[i][j] = 2;
                break;
            case 'I':
                map[i][j] = 1;
                xStart = i;
                yStart = j;
                break;
            }
        }
    }

    queue<pair<int, int>> q;
    q.push(make_pair(xStart, yStart));
    visited[xStart][yStart] = 1;
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int x = p.first;
        int y = p.second;
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= N || ny < 0 || ny >= M) {
                continue;
            }
            if(map[nx][ny] != 0 && !visited[nx][ny]) {
                if(map[nx][ny] == 2) {
                    map[nx][ny] = 1;
                    numMeet++;
                }
                visited[nx][ny] = 1;
                q.push(make_pair(nx, ny));
            }
        }
    }

    if(numMeet == 0) {
        cout << "TT";
    } else {
        cout << numMeet;
    }
    return 0;
}