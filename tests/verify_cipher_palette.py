#!/usr/bin/env python3
"""Check public semantic colour tokens against the native frontend."""
from pathlib import Path
import json, re
root=Path(__file__).resolve().parents[1]
palette=json.loads((root/"docs/CIPHER_PALETTE.json").read_text())
source=(root/"CipherNES_Ubuntu/ui/DesktopStyle.h").read_text()
roles="surface panel field border text secondary disabled accent selected hover success danger warning".split()
for key, name in (("dark","dark"),("light","light"),("highContrast","contrast")):
    values=re.search(r"inline const Theme "+name+r"\{(.*?)\};",source).group(1)
    colors=re.findall(r"\{(\d+),(\d+),(\d+)\}",values)
    assert len(colors)==len(roles)
    actual={k:"#"+''.join(f"{int(n):02X}" for n in v) for k,v in zip(roles,colors)}
    assert actual==palette["themes"][key],key
    print(f"PASS {key}: {len(actual)} tokens")
assert palette["primary"]==palette["themes"]["dark"]["accent"]
