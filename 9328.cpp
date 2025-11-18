// https://www.acmicpc.net/problem/9328
// 열쇠
// 그래프 탐색 + OOP 잘 구현
// 아래 코드에서는 map 의 벽이 아닌 모서리를 entrance 벡터에 넣고
// movable 하면 각 점을 bfs queue 에 push 함
// 하지만 map 의 바깥에 있는 하나의 점에 대해 bfs 하면 간단하게 구현가능하다
//  ex) 맵의 x, y 가 각각 1~h, 1~w 일 때 map 의 최대 범위를 101 이 아닌 102 로 하고 (0,0) 에서 bfs

#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <memory.h>
using namespace std;
int T, h, w, result;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
char map[101][101];
bool visited[101][101];
bool key['Z' - 'A' + 1];
string initial_key;
vector<pair<int,int>> entrance;
vector<pair<int,int>> door['Z' - 'A' + 1];

bool movable(pair<int,int> p) {
    int x = p.first;
    int y = p.second;
    char c = map[x][y];
    if(x < 1 || x > h || y < 1 || y > w || visited[x][y] || c == '*') {
        return false;
    }
    if('A' <= c && c <= 'Z' && !key[c - 'A']) { // 문인데 열쇠가 없는 경우
        return false;
    }
    return true; // '$', '.', 열쇠, 문 + 열쇠있음
}

void bfs() {
    queue<pair<int,int>> q;
    for(pair<int,int> p : entrance) {
        if(movable(p)) {
            q.push(p);
        }
    }
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int x = p.first;
        int y = p.second;
        char c = map[x][y];
        if(visited[x][y]) { // 이미 방문
            continue;
        }
        visited[x][y] = true;
        if(c == '$') { // 훔쳐야하는 문서 발견
            result++;
        } else if('a' <= c && c <= 'z' && !key[c - 'a']) { // 새로운 열쇠인 경우
            key[c - 'a'] = true; // 열쇠 획득
            for(pair<int,int> p : door[c - 'a']) { // 해당 열쇠에 맞는 각 문을 열었을 때 새로 생기는 경로를 추가
                bool connected = (p.first == 1 || p.first == h || p.second == 1 || p.second == w); // 문이 map 의 경계에 있는 경우
                for(int i = 0; i < 4 && !connected; i++) {
                    int nx = p.first + dx[i];
                    int ny = p.second + dy[i];
                    if(nx < 1 || nx > h || ny < 1 || ny > w) {
                        continue;
                    }
                    if(visited[nx][ny]) {
                        connected = true;
                    }
                }
                if(connected) {
                    q.push(p);
                }
            }
        }
        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(movable({nx, ny})) {
                q.push({nx, ny});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        result = 0;
        memset(visited, 0, sizeof(visited));
        memset(key, 0, sizeof(key));
        entrance.clear();
        for(int i = 0; i < 'Z' - 'A' + 1; i++) {
            door[i].clear();
        }
        cin >> h >> w;
        for(int i = 1; i <= h; i++) {
            for(int j = 1; j <= w; j++) {
                char c;
                cin >> c;
                map[i][j] = c;
                if(c != '*' && (i == 1 || i == h || j == 1 || j == w)) {
                    entrance.push_back({i, j});
                }
                if('A' <= c && c <= 'Z') {
                    door[c - 'A'].push_back({i, j});
                }
            }
        }
        cin >> initial_key;
        if(initial_key != "0") {
            for(const char& c : initial_key) {
                key[c - 'a'] = true;
            }
        }
        bfs();
        cout << result << '\n';
    }
    return 0;
}