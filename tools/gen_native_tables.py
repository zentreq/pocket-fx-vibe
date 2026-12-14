#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Adapt the unchanged Pendel generator to selectable, precomputed host rates."""
import pathlib
import re
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
RATES = (44100, 44118, 48000, 88200, 96000)
out = pathlib.Path(sys.argv[1])
out.mkdir(parents=True, exist_ok=True)
pattern = re.compile(r"static const (\w+) (PD_\w+)\[(\d+)\] = \{(.*?)\};", re.S)
tables = {}
with tempfile.TemporaryDirectory() as tmp:
    for rate in RATES:
        file = pathlib.Path(tmp) / "pd_tables.h"
        subprocess.run([sys.executable, str(ROOT / "vendor/pendel/tools/gen_tables.py"),
                        "--fs", str(rate), str(file)], check=True)
        tables[rate] = pattern.findall(file.read_text())
assert len(tables[RATES[0]]) == 9
shape = [v[:3] for v in tables[RATES[0]]]
assert all([v[:3] for v in tables[r]] == shape for r in RATES)
head = """/* SPDX-License-Identifier: GPL-3.0-only
 * Generated from Pendel by Leo Kuroshita / Hügelton Instruments.
 * Native rate selection adaptation; do not edit. */
#ifndef PD_TABLES_H
#define PD_TABLES_H
#include <stdint.h>
extern uint32_t pd_runtime_fs;
#define PD_FS pd_runtime_fs
int pd_tables_select(uint32_t rate);
"""
body = '#include "pd_tables.h"\nuint32_t pd_runtime_fs;\n'
for typ, name, size in shape:
    head += f"extern {typ} {name}[{size}];\n"
    body += f"{typ} {name}[{size}];\n"
for rate, arrays in tables.items():
    for typ, name, size, data in arrays:
        body += f"static const {typ} {name}_{rate}[{size}] = {{{data}}};\n"
body += "int pd_tables_select(uint32_t rate) {\n  switch (rate) {\n"
for rate in RATES:
    body += f"  case {rate}:\n"
    for typ, name, size in shape:
        body += f"    for (unsigned i=0; i<{size}; ++i) {name}[i] = {name}_{rate}[i];\n"
    body += "    pd_runtime_fs = rate; return 1;\n"
body += "  default: return 0;\n  }\n}\n"
(out / "pd_tables.h").write_text(head + "#endif\n")
(out / "pd_tables.c").write_text(body)
