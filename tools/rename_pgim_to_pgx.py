"""Rename PicGIM (C18 naming) to PGX naming. Usage: rename_to_pgx.py SRC_ROOT DST_ROOT
Text files only (latin-1 round trip keeps every byte). Binary files are skipped by extension."""
import os, re, sys
src, dst = sys.argv[1:3]
TEXT = {'.c','.h','.lkr','.txt','.stc','.ps1','.md','.conf'}
SKIP_DIRS = {'.git'}
# whole-name file renames that are not just pgim_ -> pgx_
FILE_MAP = {'pgim_defines.h':'pgx_define.h','picgim.h':'pgx.h','picgim_main.h':'pgx_main.h'}
def ren_name(n):
    if n in FILE_MAP: return FILE_MAP[n]
    if n.startswith('pgim_'): return 'pgx_' + n[5:]
    return n
def fix_dirs(n):
    return n if n.startswith('PicGIM') else (n.replace('pgim_', 'pgx_') if n.startswith('pgim_') else n)
RULES = [
    (re.compile(r'pgim_defines\.h'), 'pgx_define.h'),
    (re.compile(r'picgim_main\.h'), 'pgx_main.h'),
    (re.compile(r'picgim\.h'), 'pgx.h'),
    (re.compile(r'(?<![A-Za-z0-9])(_{0,2})PGIM_'), r'\1PGIMX_'),
    (re.compile(r'(?<![A-Za-z0-9])(_{0,2})PG_'), r'\1PGX_'),
    (re.compile(r'(?<![A-Za-z0-9])(_{0,2})pgim_'), r'\1pgx_'),
    (re.compile(r'(?<![A-Za-z0-9])(_{0,2})pg_'), r'\1pgx_'),
    (re.compile(r'picgim_version_'), 'pgx_version_'),
    (re.compile(r'PicGIM(?!X)'), 'PicGIMX'),
]
n_files = n_text = 0
for root, dirs, files in os.walk(src):
    dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
    rel = os.path.relpath(root, src)
    parts = [ ('PicGIMX' if p == 'PicGIM' else 'PicGIMX_Sources' if p == 'PicGIM_Sources' else ren_name(p)) for p in ([] if rel=='.' else rel.split(os.sep))]
    out_dir = os.path.join(dst, *parts)
    os.makedirs(out_dir, exist_ok=True)
    for f in files:
        data = open(os.path.join(root, f), 'rb').read()
        ext = os.path.splitext(f)[1].lower()
        newname = ren_name(f)
        if ext in TEXT or f in ('COPYING',):
            t = data.decode('latin-1')
            for rx, rep in RULES: t = rx.sub(rep, t)
            data = t.encode('latin-1'); n_text += 1
        open(os.path.join(out_dir, newname), 'wb').write(data); n_files += 1
print('files', n_files, 'text', n_text)
