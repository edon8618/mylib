import pathlib,subprocess,csv,tempfile,sys
base=pathlib.Path(__file__).resolve().parent
n=int(sys.argv[1]) if len(sys.argv)>1 else 200000
with tempfile.TemporaryDirectory() as d, (base/'benchmark.csv').open('w') as f:
 w=csv.writer(f);w.writerow(['n','mode','repeat','implementation','build_cpu_s','operations_cpu_s','peak_rss_kib','checksum'])
 exes={}
 for old in [True,False]:
  exe=pathlib.Path(d)/str(old)
  subprocess.run(['g++','-std=c++20','-O2','-DNDEBUG']+(['-DOLD'] if old else [])+[str(base/'bench.cpp'),'-o',str(exe)],check=True);exes[old]=exe
 for mode in range(4):
  for repeat in range(3):
   for old in ([True,False] if repeat%2==0 else [False,True]):
    if old and mode==3:continue
    line=subprocess.check_output([str(exes[old]),str(n),str(mode)],text=True).strip().split(',')
    w.writerow([n,mode,repeat,'old' if old else 'new']+line);f.flush()
print(base/'benchmark.csv')
