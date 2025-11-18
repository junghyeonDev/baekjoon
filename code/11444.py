# https://www.acmicpc.net/problem/11444
# 피보나치 수 6
# 분할 정복

MOD = 1000000007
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

n = int(input())
print(div_conq(n)[1][0])