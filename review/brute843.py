import sys
exp={1:0,2:3,3:10,4:24,5:46,6:79,7:121,8:179,9:248,10:335,11:435,12:555,13:694,14:852,15:1015,16:1203,17:1410,18:1630,19:1859,20:2151}
cnt_exp={3:3,4:3,5:4,7:4,18:2}
for R in range(int(sys.argv[1]),int(sys.argv[2])+1):
    S=R*(R+1)*(2*R+1)//6
    best=-1;cnt=0
    def dfs(i,red,blue):
        global best,cnt
        if i>R:
            w=S+1-bin(red|blue).count('1')
            if w>best: best=w;cnt=1
            elif w==best: cnt+=1
            return
        q=i*i
        dfs(i+1,red|(red<<q),blue); dfs(i+1,red,blue|(blue<<q))
    dfs(2,3,1)
    print(R,best,cnt,flush=True)
