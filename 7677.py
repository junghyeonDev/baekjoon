# https://www.acmicpc.net/problem/7677
# Fibonacci
# 분할 정복

MOD = 10000
def matrix_multi(A, B):
    result = [[0, 0], [0, 0]]
    for i in range(2):
        for j in range(2):
            nij = 0
            for k in range(2):
                nij += A[i][k] * B[k][j]
            result[i][j] = nij % MOD
    return result

fib_unit = [[1, 1], [1, 0]]
def div_conq(n):
    if n == 1: return fib_unit
    half = div_conq(n // 2)
    if n % 2 == 0: return matrix_multi(half, half)
    else: return matrix_multi(matrix_multi(half, half), fib_unit)

while True:
    n = int(input())
    if n == -1: break
    if n == 0: print(0)
    else: print(div_conq(n)[1][0])