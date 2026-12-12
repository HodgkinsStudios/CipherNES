from pathlib import Path
import sys
if len(sys.argv)!=2:raise SystemExit("Usage: cp047_build_trace_sources.py OUTPUT_DIR (run from source root)")
output=Path(sys.argv[1]);output.mkdir(parents=True,exist_ok=True)
p=Path('CipherNES_Core/cartridge.cpp').read_text()
p='unsigned char cp047_chr_reads[8*1024*1024] = {};\nunsigned char cp047_prg_reads[8*1024*1024] = {};\n'+p
needle='data = (mapped < chrMemory.size()) ? chrMemory[mapped] : 0x00;'
assert p.count(needle)==1
p=p.replace(needle,needle+'\n            if (mapped < chrMemory.size() && mapped < sizeof cp047_chr_reads) cp047_chr_reads[mapped] = 1;')
needle='data = (mapped < prgMemory.size()) ? prgMemory[mapped] : 0x00;'
assert p.count(needle)==1
p=p.replace(needle,needle+'\n            if (!readOnly && mapped < prgMemory.size() && mapped < sizeof cp047_prg_reads) cp047_prg_reads[mapped] = 1;')
(output/'cartridge_trace.cpp').write_text(p)
p=Path('tests/accuracy/probe.cpp').read_text();p='extern unsigned char cp047_chr_reads[8*1024*1024], cp047_prg_reads[8*1024*1024];\n'+p
p=p.replace('ciphernes_destroy(h);','FILE* t=fopen(argv[5],"wb"); if(!t)return 8; fwrite(cp047_prg_reads,1,sizeof cp047_prg_reads,t); fwrite(cp047_chr_reads,1,sizeof cp047_chr_reads,t); fclose(t); ciphernes_destroy(h);')
(output/'probe_trace.cpp').write_text(p)
