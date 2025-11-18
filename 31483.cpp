// https://www.acmicpc.net/problem/31483
// Supporting everyone
// 이분 매칭, 쾨닉(쾨니그)의 정리, Minimum Vertex Cover
// 문제 상황
//  - 스포츠 행사에 참여하는 N 개의 국가를 모두 응원하고자 한다.
//  - 각 국가를 응원하는 방법에는 국기를 그리거나 이름이 적힌 핀을 꽂는 방법이 있다.
//  - 각 국가의 국기를 그리는데 필요한 색의 종류가 주어진다.
//  - 운영측은 M 개의 색상을 가지고 있다.
//  - 색상과 핀의 비용이 모두 1 일 때, 최소 비용을 출력한다.
// Vertex Cover : 모든 간선의 한 끝점이 속하는 정점의 부분 집합
// group A 를 국가(or 핀) group B 를 색상으로 하는 bipartite graph 에서 필요 색상을 간선으로 연결하고
// Vertex Cover 의 조건을 만족하기 위해서는 n 번 국가에 대해 필요 색상을 모두 준비하거나 핀을 꽂을 수 있다.
// 즉, 위 문제 상황에서 최소 비용을 구하는 것은 Minimum Vertex Cover 를 구하는 것과 동일하고
// 쾨니그의 정리에 의해 Bipartite Matching 혹은 Maximum Flow 와 동일하다.

#include <iostream>
#include <vector>
#include <memory.h>
using namespace std;
int N, M;
int visited[101], match[101]; // color(1~M) 에 대한 visited
vector<int> flag_color[1001]; // adj, flag_color[country] = { color... }

bool dfs(int country) {
    for(int color : flag_color[country]) {
        if(visited[color]) {
            continue;
        }
        visited[color] = 1;
        if(!match[color] || dfs(match[color])) {
            match[color] = country;
            return true;
        }
    }
    return false;
}

int bipartite_matching() {
    int matched = 0;
    memset(match, 0, sizeof(match));
    for(int country = 1; country <= N; country++) {
        memset(visited, 0, sizeof(visited));
        if(dfs(country)) {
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
    for(int country = 1; country <= N; country++) {
        int len, color;
        cin >> len;
        for(int i = 0; i < len; i++) {
            cin >> color;
            flag_color[country].push_back(color);
        }
    }
    cout << bipartite_matching();
    return 0;
}