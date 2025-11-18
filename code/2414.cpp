// https://www.acmicpc.net/problem/2414
// 게시판 구멍 막기
// 이분 매칭, 쾨닉(쾨니그)의 정리, Minimum Vertex Cover

#include <iostream>
#include <vector>
#define VERTICAL 0
#define HORIZONTAL 1
using namespace std;
// 입력 변수
int N, M;
char board[51][51];
// 테이프 전처리 변수
int tape_vertical = 0, tape_horizontal = 0;
int tape[51][51][2]; // tape[x][y][VERTICAL | HORIZONTAL] = index
// 이분 매칭 변수
vector<int> visited, match; // index_tape_vertical 에 대한 visited, match
vector<vector<int>> adj; // adj[index_tape_horizontal] = { index_tape_vertical... }

bool dfs(int horizontal) {
    for(int vertical : adj[horizontal]) {
        if(visited[vertical]) {
            continue;
        }
        visited[vertical] = 1;
        if(!match[vertical] || dfs(match[vertical])) {
            match[vertical] = horizontal;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    match.assign(tape_vertical + 1, 0);
    for(int hor = 1; hor <= tape_horizontal; hor++) {
        visited.assign(tape_vertical + 1, 0);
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
    cin >> N >> M;
    for(int row = 1; row <= N; row++) {
        for(int col = 1; col <= M; col++) {
            cin >> board[row][col];
        }
    }
    // tape vertical
    for(int col = 1; col <= M; col++) {
        for(int row = 1; row <= N; row++) {
            if(board[row][col] != '*') {
                continue;
            }
            tape_vertical++;
            while(row <= N && board[row][col] == '*') {
                tape[row][col][VERTICAL] = tape_vertical;
                row++;
            }
        }
    }
    // tape horizontal
    for(int row = 1; row <= N; row++) {
        for(int col = 1; col <= M; col++) {
            if(board[row][col] != '*') {
                continue;
            }
            tape_horizontal++;
            while(col <= M && board[row][col] == '*') {
                tape[row][col][HORIZONTAL] = tape_horizontal;
                col++;
            }
        }
    }
    // adj
    adj.assign(tape_horizontal + 1, {});
    for(int row = 1; row <= N; row++) {
        for(int col = 1; col <= M; col++) {
            if(board[row][col] != '*') {
                continue;
            }
            int index_tape_horizontal = tape[row][col][HORIZONTAL];
            int index_tape_vertical = tape[row][col][VERTICAL];
            adj[index_tape_horizontal].push_back(index_tape_vertical);
        }
    }
    // result
    cout << bipartite_matching();
    return 0;
}