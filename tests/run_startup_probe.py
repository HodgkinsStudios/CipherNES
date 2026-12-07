#!/usr/bin/env python3
"""Run exact-hash startup probes in new, independent working directories.

Manifest JSON: list of objects {id, name, sha256, path}; optional old verdict.
Optional timing: "PAL" or "NTSC" (default).
Paths resolve relative to the manifest. Output directory must not exist.
Run results and frame hashes are evidence, NOT automated visual verdicts.
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1024*1024), b''):
            h.update(chunk)
    return h.hexdigest()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('probe', type=Path)
    p.add_argument('manifest', type=Path)
    p.add_argument('output', type=Path)
    p.add_argument('--frames', type=int, default=1200)
    p.add_argument('--jobs', type=int, default=1)
    p.add_argument('--start-pulses', action='store_true', help='additional Start pulses every 180 frames and samples every 60 frames')
    p.add_argument('--timeout', type=int, default=120)
    a = p.parse_args()
    if min(a.frames, a.jobs, a.timeout) < 1:
        p.error('frames, jobs and timeout must be positive')
    probe, manifest, output = (x.resolve() for x in (a.probe, a.manifest, a.output))
    rows = json.loads(manifest.read_text())
    if any(r.get('timing', 'NTSC') not in ('NTSC','PAL') for r in rows):
        p.error('timing must be PAL or NTSC')
    ids = [r['id'] for r in rows]
    if len(ids) != len(set(ids)) or any(not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_-]*', i) for i in ids):
        p.error('manifest IDs must be unique, safe directory names')
    output.mkdir(parents=True, exist_ok=False)

    def run(r):
        ident = r['id']
        path = (manifest.parent / r['path']).resolve()
        result = {k: r[k] for k in ('id', 'name', 'sha256', 'old', 'timing') if k in r}
        work = output / ident
        work.mkdir()
        try:
            actual = digest(path)
            if actual != r['sha256'].lower():
                return dict(result, error='SHA256_MISMATCH', actual_sha256=actual)
            env = dict(os.environ, HOME=str(work), XDG_CONFIG_HOME=str(work/'config'), XDG_DATA_HOME=str(work/'data'))
            cmd = [str(probe), str(path), str(a.frames), str(work/ident)]
            if r.get('timing') == 'PAL': cmd.append('--pal')
            if a.start_pulses: cmd.append('--start-pulses')
            result['input_profile'] = 'start_pulses' if a.start_pulses else 'single_start_301_305'
            completed = subprocess.run(cmd, cwd=work,
                                       env=env, capture_output=True, timeout=a.timeout)
            result.update(exit=completed.returncode, stdout=completed.stdout.decode(errors='replace'),
                          stderr=completed.stderr.decode(errors='replace'))
        except subprocess.TimeoutExpired:
            result.update(exit=124, error='TIMEOUT')
        except OSError as e:
            result.update(error=str(e))
        result['frames'] = {x.stem.rsplit('_', 1)[-1]: digest(x) for x in sorted(work.glob('*.raw'))}
        return result

    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex, (output/'results.jsonl').open('w') as f:
        for result in ex.map(run, rows):
            f.write(json.dumps(result, ensure_ascii=False)+'\n')
            f.flush()


if __name__ == '__main__':
    main()
