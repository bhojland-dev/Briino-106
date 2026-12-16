"""Balances the factory patches: runs `BriinoRenderTest --levels` and writes each patch's
suggested VCA level into Source/Presets.cpp (as level=...). Run after changing patches:
    python3 tools/balance.py path/to/BriinoRenderTest
"""
import re, subprocess, sys, os
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out = subprocess.run([sys.argv[1], "--levels"], capture_output=True, text=True, check=True).stdout
levels = {l.split("\t")[0]: l.split("\t")[1] for l in out.strip().split("\n")}
path = os.path.join(root, "Source", "Presets.cpp")
lines = open(path).read().split("\n")
for i, l in enumerate(lines):
    m = re.match(r'(\s*P \("([^"]+)",\s*")([^"]*)(".*)', l)
    if not m or m.group(2) not in levels:
        continue
    spec = re.sub(r'\s*level=[0-9.]+', '', m.group(3)).strip()
    lv = levels[m.group(2)].rstrip("0").rstrip(".")
    lv = lv[1:] if lv.startswith("0.") else lv
    lines[i] = f'{m.group(1)}{spec} level={lv}{m.group(4)}'
open(path, "w").write("\n".join(lines))
print("balanced", len(levels), "patches")
