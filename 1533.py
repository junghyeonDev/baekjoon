# https://www.acmicpc.net/problem/1533
# 길의 개수
# 정점 분할 테크닉 + 분할 정복을 이용한 거듭제곱

import sys
MOD = 1000003

def matrix_multi(A, B):
    result = [[0 for _ in range(5 * N)] for _ in range(5 * N)]
    for i in range(5 * N):
        for j in range(5 * N):
            nij = 0
            for k in range(5 * N):
                nij += A[i][k] * B[k][j]
            result[i][j] = nij % MOD
    return result

def div_conq(unit_matrix, n):
    if n == 1: return unit_matrix
    half = div_conq(unit_matrix, n // 2)
    if n % 2 == 0: return matrix_multi(half, half)
    else: return matrix_multi(matrix_multi(half, half), unit_matrix)

N, S, E, T = map(int, sys.stdin.readline().rstrip().split())
partition_adj = [[0 for _ in range(5 * N)] for _ in range(5 * N)]

# i -> j, cost = adj 라는 간선을 adj 번 분할
for i in range(N): # node : 0 ~ N
    row = sys.stdin.readline().rstrip()
    for j in range(len(row)):
        adj = int(row[j])
        if adj == 0:
            continue
        adj -= 1
        partition_adj[5 * i][5 * j + adj] = 1
        while adj - 1 >= 0:
            partition_adj[5 * j + adj][5 * j + (adj - 1)] = 1
            adj -= 1

# partition_adj 의 모든 값은 1 이므로 거듭제곱의 값이 길의 개수를 의미
# 기존 목표인 S -> E 를 출력하기 위해 div_conq(partition_adj, T) 에 대해
# 5 * (S - 1) -> 5 * (E - 1) 를 출력
print(div_conq(partition_adj, T)[5 * (S - 1)][5 * (E - 1)])