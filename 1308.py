import datetime as dt
d1 = list(map(int, input().split()))
d2 = list(map(int, input().split()))
if d1[0] + 1000 < d2[0] or (d1[0] + 1000 == d2[0] and d1[1:3] <= d2[1:3]):
    print('gg')
else:
    print("D-%d"%(dt.date(*d2).toordinal() - dt.date(*d1).toordinal()))