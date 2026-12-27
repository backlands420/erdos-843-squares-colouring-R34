import re,sys
for line in open(sys.argv[1]):
    m=re.match(r'R=(\d+) S=(\d+) W=(\d+) attaining=(\d+) mask=(\d+)',line)
    if not m: continue
    R,S,W,c,mask=map(int,m.groups())
    assert S==sum(i*i for i in range(1,R+1))
    red=1|2; blue=1
    for i in range(2,R+1):
        if (mask>>(i-2))&1: blue|=blue<<(i*i)
        else: red|=red<<(i*i)
    u=red|blue; w=S+1-bin(u).count('1')
    print(R,'mask recomputed W',w,'OK' if w==W else 'MISMATCH')
