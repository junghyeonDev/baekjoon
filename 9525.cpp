// https://www.acmicpc.net/problem/9525
// 룩 배치하기
// 이분 매칭, 쾨닉(쾨니그)의 정리, Minimum Vertex Cover
// 2414번(게시판 구멍 막기) 코드 약간 수정함

#include <iostream>
#include <vector>
#define VERTICAL 0
#define HORIZONTAL 1
using namespace std;
// 입력 변수
int N;
char board[101][101];
// 룩을 배치할 수 있는 위치 전처리 변수
int vertical = 0, horizontal = 0;
int rook[101][101][2]; // rook[x][y][VERTICAL | HORIZONTAL] = index
// 이분 매칭 변수
vector<int> visited, match; // idx_vertical 에 대한 visited, match
vector<vector<int>> adj; // adj[idx_horizontal] = { idx_vertical... }

bool dfs(int idx_horizontal) {
    for(int idx_vertical : adj[idx_horizontal]) {
        if(visited[idx_vertical]) {
            continue;
        }
        visited[idx_vertical] = 1;
        if(!match[idx_vertical] || dfs(match[idx_vertical])) {
            match[idx_vertical] = idx_horizontal;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    match.assign(vertical + 1, 0);
    for(int hor = 1; hor <= horizontal; hor++) {
        visited.assign(vertical + 1, 0);
        if(dfs(hor)) {
            matched++;
        }
    }
    return matched;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    // input
    cin >> N;
    for(int row = 1; row <= N; row++) {
        for(int col = 1; col <= N; col++) {
            cin >> board[row][col];
        }
    }
    // rook vertical
    for(int col = 1; col <= N; col++) {
        for(int row = 1; row <= N; row++) {
            if(board[row][col] == 'X') {
                continue;
            }
            vertical++;
            while(row <= N && board[row][col] != 'X') {
                rook[row][col][VERTICAL] = vertical;
                row++;
            }
        }
    }
    // rook horizontal
    for(int row = 1; row <= N; row++) {
        for(int col = 1; col <= N; col++) {
            if(board[row][col] == 'X') {
                continue;
            }
            horizontal++;
            while(col <= N && board[row][col] != 'X') {
                rook[row][col][HORIZONTAL] = horizontal;
                col++;
            }
        }
    }
    // adj
    adj.assign(horizontal + 1, {});
    for(int row = 1; row <= N; row++) {
        for(int col = 1; col <= N; col++) {
            if(board[row][col] == 'X') {
                continue;
            }
            int idx_horizontal = rook[row][col][HORIZONTAL];
            int idx_vertical = rook[row][col][VERTICAL];
            adj[idx_horizontal].push_back(idx_vertical);
        }
    }
    // result
    cout << bipartite_matching();
    return 0;
}