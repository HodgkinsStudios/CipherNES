#!/usr/bin/env python3
"""Pair two equivalently configured builds on ordinary forward play, TAS closed."""
import json, os, pathlib, re, statistics, subprocess, sys, tempfile
if len(sys.argv) != 4:
    raise SystemExit("usage: benchmark_tas_ordinary.py BEFORE AFTER SYNTHETIC_ROM")
before, after, rom = map(lambda x: str(pathlib.Path(x).resolve()), sys.argv[1:])
with tempfile.TemporaryDirectory() as tmp:
    def measure(exe):
        with tempfile.TemporaryDirectory(dir=tmp) as runtime:
            env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy",
                       CIPHERNES_RUNTIME_DIR=runtime, CIPHERNES_FRONTEND_BENCHMARK="180")
            raw = subprocess.check_output([exe, rom], env=env, stderr=subprocess.STDOUT,text=True)
            line = next(line for line in raw.splitlines() if line.startswith("FRONTEND_BENCHMARK "))
            return {k:float(v) for k,v in (f.split("=") for f in line.split()[1:])}
    for e in (before,after): measure(e)
    pairs=[]
    for i in range(8):
        a,b=(before,after) if i%2==0 else (after,before)
        first,second=measure(a),measure(b)
        pair=(first,second) if i%2==0 else (second,first)
        pairs.append(pair)
        print(json.dumps({"pair":i+1,"order":"AB" if i%2==0 else "BA","before":pair[0],"after":pair[1]}),flush=True)
    result={}
    for key in ("frame_median_ms","frame_p99_ms","render_median_ms","total_median_ms","total_p99_ms"):
        old=[a[key] for a,b in pairs];new=[b[key] for a,b in pairs]
        result[key]={"before_median":statistics.median(old),"after_median":statistics.median(new),
          "before_range":[min(old),max(old)],"after_range":[min(new),max(new)],
          "paired_after_over_before":statistics.median([b/a for a,b in zip(old,new)]),
          "after_faster":sum(b<a for a,b in zip(old,new))}
    print(json.dumps(result,indent=2))

