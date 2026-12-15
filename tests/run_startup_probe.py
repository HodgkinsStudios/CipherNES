#!/usr/bin/env python3
"""Run exact-hash startup probes in new, independent working directories.

Manifest JSON: list of objects {id, name, sha256, path}; optional old verdict.
Optional timing: "PAL" or "NTSC" (default).
Optional ram_profile: "auto" (default), "zero", or "pattern".
Paths resolve relative to the manifest. Output directory must not exist unless
--resume is specified with identical inputs and options. Completed results
are saved individually before being appended to the replay ledger.
Run results and frame hashes are evidence, NOT automated visual verdicts.
"""
import argparse
import concurrent.futures
import csv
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
    p.add_argument('--reuse-register', type=Path, help='Reuse previously verified identity from ROM_STATUS.csv; check exact ID, filename, hash record and size without rereading the ROM for hashing. Does not independently verify file bytes.')
    p.add_argument('--resume', action='store_true', help='Resume an interrupted batch; skip completed identities and retry incomplete work in a fresh directory. Requires identical manifest, probe, register and replay options.')
    a = p.parse_args()
    if min(a.frames, a.jobs, a.timeout) < 1:
        p.error('frames, jobs and timeout must be positive')
    probe, manifest, output = (x.resolve() for x in (a.probe, a.manifest, a.output))
    rows = json.loads(manifest.read_text())
    if any(r.get('timing', 'NTSC') not in ('NTSC','PAL') for r in rows):
        p.error('timing must be PAL or NTSC')
    if any(r.get('ram_profile', 'auto') not in ('auto','zero','pattern') for r in rows):
        p.error('ram_profile must be auto, zero or pattern')
    ids = [r['id'] for r in rows]
    if len(ids) != len(set(ids)) or any(not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_-]*', i) for i in ids):
        p.error('manifest IDs must be unique, safe directory names')
    registered = None
    if a.reuse_register:
        with a.reuse_register.open(encoding='utf-8', newline='') as f:
            entries = list(csv.DictReader(f))
        registered = {r['stable_id']: r for r in entries}
        if len(registered) != len(entries):
            p.error('register contains duplicate stable IDs')
        for r in rows:
            entry = registered.get(r['id'])
            if not entry or entry['sha256'].lower() != r['sha256'].lower() or entry['original_filename'] != r['name']:
                p.error('manifest does not match the registered identity: ' + r['id'])
            if entry['status'] not in ('GRAPHICS_FAIL', 'INCONCLUSIVE', 'LOAD_FAIL', 'BOOT_FAIL', 'CRASH', 'TIMEOUT'):
                p.error('registered reuse mode is restricted to active problem ROMs: ' + r['id'])
    config = dict(schema=1, probe=str(probe), probe_sha256=digest(probe),
                  manifest=str(manifest), manifest_sha256=digest(manifest),
                  register=str(a.reuse_register.resolve()) if a.reuse_register else None,
                  register_sha256=digest(a.reuse_register) if a.reuse_register else None,
                  frames=a.frames, start_pulses=a.start_pulses, timeout=a.timeout)
    def atomic_json(path, data):
        tmp = path.with_suffix(path.suffix + '.tmp')
        with tmp.open('w', encoding='utf-8') as f:
            json.dump(data, f, ensure_ascii=False)
            f.write('\n')
            f.flush()
            os.fsync(f.fileno())
        tmp.replace(path)
    config_path = output/'batch_config.json'
    if a.resume:
        if not config_path.is_file() or json.loads(config_path.read_text()) != config:
            p.error('resume requires a matching batch configuration')
    else:
        output.mkdir(parents=True, exist_ok=False)
        atomic_json(config_path, config)
    completed_dir = output/'completed'
    completed_dir.mkdir(exist_ok=True)
    completed_rows = {}
    for r in rows:
        ident = r['id']
        saved = completed_dir/(ident+'.json')
        if saved.exists():
            prior = json.loads(saved.read_text())
            if prior.get('id') != ident or prior.get('sha256') != r['sha256']:
                p.error('invalid saved result for ' + ident)
            completed_rows[ident] = prior

    def run(r):
        ident = r['id']
        path = (manifest.parent / r['path']).resolve()
        result = {k: r[k] for k in ('id', 'name', 'sha256', 'old', 'timing', 'ram_profile') if k in r}
        work = output / ident
        # Never reuse save files or partial frame output from an interrupted run.
        attempt = 0
        while work.exists():
            attempt += 1
            work = output/(ident+'-retry-'+str(attempt))
        work.mkdir()
        result['work_dir'] = work.name
        try:
            if registered is None:
                result['identity_check'] = 'fresh_sha256'
                actual = digest(path)
                if actual != r['sha256'].lower():
                    return dict(result, error='SHA256_MISMATCH', actual_sha256=actual)
            else:
                entry = registered[ident]
                result['identity_check'] = 'prior_register_filename_size_only'
                if path.name != entry['original_filename'] or path.stat().st_size != int(entry['size_bytes']):
                    return dict(result, error='REGISTER_FILENAME_OR_SIZE_MISMATCH')
            env = dict(os.environ, HOME=str(work), XDG_CONFIG_HOME=str(work/'config'), XDG_DATA_HOME=str(work/'data'))
            cmd = [str(probe), str(path), str(a.frames), str(work/ident)]
            if r.get('timing') == 'PAL': cmd.append('--pal')
            if a.start_pulses: cmd.append('--start-pulses')
            ram = r.get('ram_profile','auto')
            if ram != 'auto': cmd.append('--'+ram+'-ram')
            result['ram_profile'] = ram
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

    def run_and_save(r):
        result = run(r)
        atomic_json(completed_dir/(r['id']+'.json'), result)
        return result

    # Rebuild the human-readable ledger from committed per-ID results. A stall
    # between committing a result and appending the ledger cannot lose evidence.
    with (output/'results.jsonl').open('w', encoding='utf-8') as f:
        for r in rows:
            if r['id'] in completed_rows:
                f.write(json.dumps(completed_rows[r['id']], ensure_ascii=False)+'\n')
        f.flush()
        pending = [r for r in rows if r['id'] not in completed_rows]
        with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex:
            futures = [ex.submit(run_and_save, r) for r in pending]
            for future in concurrent.futures.as_completed(futures):
                result = future.result()
                f.write(json.dumps(result, ensure_ascii=False)+'\n')
                f.flush()
                os.fsync(f.fileno())


if __name__ == '__main__':
    main()
