import csv,sys
pre=sys.argv[1]
rows=list(csv.reader(open('functions.csv',newline='')))
n=0
for r in rows[1:]:
    if r[5].startswith(pre+'_'): r[4]='todo'; r[5]='sub_'+r[0][2:].upper(); n+=1
csv.writer(open('functions.csv','w',newline=''),lineterminator='\n').writerows(rows);print(n)
