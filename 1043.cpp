// https://www.acmicpc.net/problem/1043
// 거짓말
// adj 로 N 명 연결 후 순회, visited 안된 수 출력
#include <iostream>
using namespace std;
int adj[51][51];
int visited[51];
int people_know[51];

void connect_people(int* arr, int len) {
    for(int p1 = 1; p1 <= len - 1; p1++) {
        for(int p2 = p1 + 1; p2 <= len; p2++) {
            adj[arr[p1]][arr[p2]] = 1;
            adj[arr[p2]][arr[p1]] = 1;
        }
    }
}

bool is_able_to_lie(int* people, int num_people) {
    bool result = true;
    for(int i = 1; i <= num_people; i++) {
        if(visited[people[i]]) {
            result = false;
        }
    }
    return result;
}

void (int num_people, int start) {
    visited[start] = 1;
    for(int i = 1; i <= num_people; i++) {
        if(adj[start][i] && !visited[i]) {
            visited[i] = 1;
            dfs(num_people, i);
        }
    }

}

int main() {
    int num_people, num_party;
    cin >> num_people >> num_party;
    int** parties = new int*[num_party];

    int num_people_know;
    cin >> num_people_know;
    for(int i = 1; i <= num_people_know; i++) {
        cin >> people_know[i];
    }
    
    for(int i = 0; i < num_party; i++) {
        int num_people_party;
        cin >> num_people_party;
        int* people_party = new int[num_people_party + 1];
        people_party[0] = num_people_party;
        for(int j = 1; j <= num_people_party; j++) {
            cin >> people_party[j];
        }
        parties[i] = people_party;
        connect_people(people_party, num_people_party);
    }

    // 순회
    for(int i = 1; i <= num_people_know; i++) {
        int index_people_know = people_know[i];
        if(!visited[index_people_know]) {
            dfs(num_people, index_people_know);
        }
    }

    // 결과 계산
    int result = 0;
    for(int i = 0; i < num_party; i++) {
        int num_people_party = parties[i][0];
        if(is_able_to_lie(parties[i], num_people_party)) {
            result++;
        }
    }
    cout << result;

    // delete[]
    for(int i = 0; i < num_party; i++) {
        delete[] parties[i];
    }
    delete[] parties;
    return 0;
}