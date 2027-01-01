#!/usr/bin/env python3
"""Instrument and pair the actual SDL event loop without modifying either source tree.

Provide the exact CP003 source tree and a matching non-LTO core object directory.
Optional --rom/--movie must be locally authorized assets, otherwise generated
neutral/polling fixtures are used. No gameplay/audio files are exported.
"""
import argparse,json,os,subprocess,tempfile
from pathlib import Path

def instrument(src, out):
    p=src/'CipherNES_Ubuntu/main_ubuntu.cpp';s=p.read_text()
    setup='''    // Independent measurement fixture; no timing changes to the production loop.
    const char* benchMode=std::getenv("TAS_PACE_MODE");bool bench=benchMode;
    if(bench)handleEvents();
    bool benchmarkStudio=bench&&std::string(benchMode)!="normal";
    unsigned benchmarkFrames=0,benchmarkPresent=0,measureStart=30,measureEnd=390;double benchmarkFirst=0,benchmarkPrevious=0;
    std::vector<double> timing,works,draws,starts;double activeWork=0,activeStart=0;
    auto cpuTime=[](){timespec t{};clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;};double cpuStart=0;
    if(bench&&benchmarkStudio){
       std::string mode=benchMode;if(mode=="fm2"){if(!studioOpen(std::getenv("TAS_PACE_MOVIE"),false))return 40;}
       else{if(!studioOpen("",false))return 41;if(mode=="play")if(!studio.edit(0,0,tas::Rows(10000)))return 42;}
       handleEvents();toastUntil=0;studioAction(mode=="record"?studio_ui::Record:studio_ui::Play);
    }
'''
    s=s.replace('    nextFrameAt = nextRenderAt = nowSeconds();',setup+'    nextFrameAt = nextRenderAt = nowSeconds();',1)
    if 'bool studioFrame=false;' in s:
     s=s.replace('        bool studioFrame=false;\n        if(screenMode==SCREEN_STUDIO){auto before=studio.cursor;studioTick();studioFrame=studio.cursor!=before;}','        if(screenMode==SCREEN_STUDIO)studioTick();')
     s=s.replace('if (studioFrame||','if (studioAdvanced||').replace('if(studioFrame','if(studioAdvanced')
    s=s.replace('        if(screenMode==SCREEN_STUDIO)studioTick();','''         bool studioAdvanced=false;
        if(screenMode==SCREEN_STUDIO){auto old=studio.cursor;auto start=nowSeconds();studioTick();studioAdvanced=studio.cursor!=old;
            if(studioAdvanced&&bench){activeStart=start;activeWork=1000*(nowSeconds()-start);}}
''')
    # use exact current ordinary frame start and cost
    s=s.replace('                const double frameCost=(nowSeconds()-frameStart)*1000.0;', '''                const double frameCost=(nowSeconds()-frameStart)*1000.0;
                if(bench&&!benchmarkStudio){activeStart=frameStart;activeWork=frameCost;}''',1)
    s=s.replace('        const double renderNow = nowSeconds();','''        if(benchmarkStudio&&!studioPlay&&!studioRecord&&benchmarkFrames<measureEnd){std::cerr<<"Benchmark transport stopped unexpectedly at "<<studio.cursor<<std::endl;return 43;}        const bool benchAdvanced=bench&&(benchmarkStudio?studioAdvanced:emulatedFrame);
        if(benchAdvanced){
          ++benchmarkFrames;if(benchmarkFrames==measureStart){benchmarkFirst=activeStart;benchmarkPrevious=activeStart;cpuStart=cpuTime();}
          if(benchmarkFrames>measureStart){timing.push_back(1000*(activeStart-benchmarkPrevious));works.push_back(activeWork);benchmarkPrevious=activeStart;}
        }
        const double renderNow = nowSeconds();''',1)
    s=s.replace('render();lastRenderCost=(nowSeconds()-start)*1000.0;', '''render();lastRenderCost=(nowSeconds()-start)*1000.0;
                if(bench&&benchmarkFrames>measureStart){draws.push_back(lastRenderCost);++benchmarkPresent;}''',1)
    s=s.replace('        if (timingDiagnostics) {','''        if(bench&&benchmarkFrames==measureEnd){
            auto stat=[](std::vector<double> v){std::sort(v.begin(),v.end());std::ostringstream o;for(double p:{0.5,0.95,0.99})o<<v[size_t(std::ceil(v.size()*p))-1]<<",";return o.str();};
            double elapsed=benchmarkPrevious-benchmarkFirst;size_t late=std::count_if(timing.begin(),timing.end(),[&](double v){return v>1000.0/nominalFps*1.1;});
            std::cout<<"PACE "<<benchMode<<" steps="<<timing.size()<<" presentations="<<benchmarkPresent<<" fps="<<timing.size()/elapsed<<" nominal="<<nominalFps<<" cpu="<<(cpuTime()-cpuStart)/elapsed<<" late10="<<late<<" interval="<<stat(timing)<<" work="<<stat(works)<<" draw="<<stat(draws)<<"\\n";return 0;
        }
        if (timingDiagnostics) {''',1)

    (out/"instrumented.cpp").write_text(s)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("baseline",type=Path)
    p.add_argument("core_objects",type=Path)
    p.add_argument("--rom",type=Path);p.add_argument("--movie",type=Path)
    p.add_argument("--pairs",type=int,default=3);p.add_argument("--output",type=Path)
    a=p.parse_args()
    if bool(a.rom)!=bool(a.movie) or a.pairs<1:p.error("provide both optional ROM/movie and positive pairs")
    current=Path(__file__).resolve().parents[1];before=a.baseline.resolve()
    def files(src):
        return {f.relative_to(src):f.read_bytes() for f in src.rglob("*") if f.is_file()}
    if files(before/"CipherNES_Core")!=files(current/"CipherNES_Core"):p.error("core trees differ")
    objects=sorted(a.core_objects.resolve().glob("*.o"))
    if not objects:p.error("core objects required")
    env=dict(os.environ,SDL_VIDEODRIVER="dummy",SDL_AUDIODRIVER="dummy")
    with tempfile.TemporaryDirectory() as tmp:
        t=Path(tmp)
        subprocess.run(["python3",current/"tests/tas_movie_fixtures.py",t/"fixture"],check=True)
        for label,src in [("before",before),("after",current)]:
            out=t/label;out.mkdir();instrument(src,out)
            front=src/"CipherNES_Ubuntu"
            subprocess.run([os.environ.get("CXX","g++"),"-std=c++17","-O2","-DNDEBUG",
                            "-DCIPHERNES_LAB_NTSC_CLOCK","-I"+str(src/"CipherNES_Core"),"-I"+str(front),
                            out/"instrumented.cpp",*(front/(n+".cpp") for n in ("tas_session","tas_cache","tas_cli","tas_io","tas_movie","zip_rom_loader")),
                            *objects,"-ldl","-pthread","-o",out/"CipherNES"],check=True)
        results={}
        modes=["play","record","normal"]+(["fm2"] if a.rom else [])
        for mode in modes:
            pairs=results[mode]=[]
            for i in range(a.pairs):
                sample={}
                for label in (("before","after") if i%2==0 else ("after","before")):
                    with tempfile.TemporaryDirectory(dir=t) as runtime:
                        e=dict(env,CIPHERNES_RUNTIME_DIR=runtime,TAS_PACE_MODE=mode,TAS_PACE_MOVIE=str(a.movie.resolve()) if a.movie else "")
                        rom=a.rom.resolve() if mode=="fm2" else t/"fixture/movie.nes"
                        log=subprocess.check_output([t/label/"CipherNES",rom],text=True,stderr=subprocess.STDOUT,env=e,timeout=120)
                        line=next(l for l in log.splitlines() if l.startswith("PACE "))
                        sample[label]=dict(x.split("=",1) for x in line.split() if "=" in x)
                pairs.append(sample)
                print(mode,i+1,json.dumps(sample),flush=True)
                if a.output:a.output.write_text(json.dumps(results,indent=2)+"\n")

if __name__=="__main__":main()
