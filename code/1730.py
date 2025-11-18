# https://www.acmicpc.net/problem/1730
# 판화
# 구현, 시뮬레이션

N = int(input())
op = input()
d = {'U' : (-1, 0), 'D' : (1, 0), 'L' : (0, -1), 'R' : (0, 1)}
u = {'U' : 'D', 'D' : 'U', 'L' : 'R', 'R' : 'L'}
m = [[[] for _ in range(N)] for _ in range(N)]
x,y = 0,0
for c in op:
    dx,dy = d[c]
    nx = x + dx
    ny = y + dy
    if 0 <= nx < N and 0 <= ny < N:
        m[x][y].append(c)
        m[nx][ny].append(u[c])
        x,y = nx,ny
for i in range(N):
    for j in range(N):
        adj = set(m[i][j])
        if len(adj) == 0:
            print('.', end = '')
            continue
        u = 'U' in adj
        d = 'D' in adj
        l = 'L' in adj
        r = 'R' in adj
        if len(adj) == 1:
            print('|' if u or d else '-', end = '')
            continue
        if len(adj) >= 3:
            print('+', end = '')
            continue
        print('|' if u and d else '-' if l and r else '+', end = '')
    print()