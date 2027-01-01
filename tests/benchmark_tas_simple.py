#!/usr/bin/env python3
"""Pair M6 and Simple Studio with identical harness flags, fixtures and core objects.

Example (pin the whole script with taskset if desired):
  python3 tests/benchmark_tas_simple.py /path/to/M6 /path/to/non-LTO/core-objects --output paired.json
"""
import argparse
import json
import os
from pathlib import Path
import statistics
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("before", type=Path, help="untouched M6 source root")
parser.add_argument("core_objects", type=Path, help="one matching, portable non-LTO core object directory")
parser.add_argument("--pairs", type=int, default=3)
parser.add_argument("--output", type=Path)
args = parser.parse_args()
if args.pairs < 1:
    parser.error("--pairs must be positive")
after = Path(__file__).resolve().parents[1]
before = args.before.resolve()
objs = sorted(args.core_objects.resolve().glob("*.o"))
if not objs:
    parser.error("no core objects found")
# Sharing core objects only makes sense if both complete core trees agree.
def tree(root):
    return {p.relative_to(root):p.read_bytes() for p in root.rglob("*") if p.is_file()}
if tree(before / "CipherNES_Core") != tree(after / "CipherNES_Core"):
    parser.error("the emulator core differs; rebuild/compare separate equivalent object directories")
env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
def compile_harness(src, target):
    target.mkdir()
    flags = [os.environ.get("CXX","g++"), "-std=c++17", "-O2", "-DNDEBUG",
             "-DCIPHERNES_LAB_NTSC_CLOCK", "-I"+str(src/"CipherNES_Core"), "-I"+str(src/"CipherNES_Ubuntu")]
    front=[]
    for name in ("tas_session","tas_cache","tas_cli","tas_io","tas_movie","zip_rom_loader"):
        obj=target/(name+".o")
        subprocess.run([*flags,"-c",src/"CipherNES_Ubuntu"/(name+".cpp"),"-o",obj],check=True)
        front.append(obj)
    for name,file in (("idle",src/"tests/tas_studio_idle.cpp"),("scrub",after/"tests/tas_simple_scrub.cpp"),
                      ("redraw",after/"tests/tas_simple_redraw.cpp")):
        subprocess.run([*flags,*(["-fno-access-control"] if name=="redraw" else []),file,*front,*objs,"-ldl","-pthread","-o",target/name],check=True)
with tempfile.TemporaryDirectory() as t:
    work=Path(t)
    subprocess.run(["python3", after/"tests/tas_movie_fixtures.py",work/"fixtures"],check=True)
    for label,src in (("before",before),("after",after)):
        compile_harness(src,work/label)
    rom=work/"fixtures/movie.nes"
    def sample(label,mode):
        with tempfile.TemporaryDirectory(dir=work) as d:
            idle=mode in ("short","million")
            redraw=mode.startswith("redraw-")
            exe="redraw" if redraw else "idle" if idle else "scrub"
            arg=mode.split("-")[1] if redraw else "seek" if mode in ("cold","warm") else mode
            argv=[work/label/exe,rom,arg]
            def run():
                log=subprocess.check_output(argv,cwd=d,env=dict(env,CIPHERNES_RUNTIME_DIR=d),text=True)
                line=next(x for x in log.splitlines() if x.startswith(("IDLE ","scrub ","seek ","DRAW ")))
                return dict(k.split("=",1) for k in line.split() if "=" in k)
            if mode=="warm":
                run()
            return run()
    results={}
    for mode in ("scrub","short","million","cold","warm","redraw-16","redraw-1000000"):
        pairs=results[mode]=[]
        for i in range(args.pairs):
            order=("before","after") if i%2==0 else ("after","before")
            p={label:sample(label,mode) for label in order}
            if mode in ("scrub","cold","warm"):
                for k in ("state","pixels","checksum"):
                    if p["before"][k]!=p["after"][k]:
                        raise RuntimeError(f"{mode}: {k} mismatch")
            pairs.append(p)
            print(json.dumps({"mode":mode,"pair":i+1,**p}),flush=True)
            if args.output:
                args.output.write_text(json.dumps(results,indent=2)+"\n")
        metric="thread_cpu_ms" if mode.startswith("redraw-") else "one_core_percent" if mode in ("short","million") else "seconds"
        print(mode,metric,{k:statistics.median(float(p[k][metric]) for p in pairs)
                           for k in ("before","after")},flush=True)
