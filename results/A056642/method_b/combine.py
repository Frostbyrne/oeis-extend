import re,sys,glob,math
cls=an=an1=0; ranges=[]
for f in sorted(glob.glob('s[0-9]*.log')):
    for line in open(f):
        m=re.match(r'RAW N=12 range=(\d+)\.\.(\d+) cls_num=(\d+) an_num=(\d+) an1_num=(\d+)',line)
        if m:
            ranges.append((int(m[1]),int(m[2]))); cls+=int(m[3]); an+=int(m[4]); an1+=int(m[5])
ranges.sort(); print('ranges',ranges)
assert ranges[0][0]==0 and ranges[-1][1]==232929 and all(ranges[i][1]==ranges[i+1][0] for i in range(len(ranges)-1))
F=math.factorial(11); L=360360
assert cls%F==0 and an%L==0 and an1%L==0
print('classes(12)=',cls//F); print('a(12)=',an//L); print('a(13)=',an1//L)
