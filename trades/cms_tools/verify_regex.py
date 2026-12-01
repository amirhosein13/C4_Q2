#!/usr/bin/env python3
"""Checks that every GroupMin regex in score_type.txt matches exactly the intended
test codenames inside tests.zip (CMS uses re.match on the codename = file name
without the .in/.out suffix)."""
import json, re, sys, zipfile, os
here = os.path.dirname(os.path.abspath(__file__))
up = os.path.join(here, '..', 'cms_upload')
params = json.load(open(os.path.join(up, 'score_type.txt')))
expected = json.load(open(os.path.join(here, 'expected_groups.json')))
names = zipfile.ZipFile(os.path.join(up, 'tests.zip')).namelist()
ins = sorted(n[:-3] for n in names if n.endswith('.in'))
outs = sorted(n[:-4] for n in names if n.endswith('.out'))
ok = True
if ins != outs or len(ins) * 2 != len(names):
    print('ERROR: .in/.out files do not pair up'); ok = False
if sum(p[0] for p in params) != 100:
    print('ERROR: scores do not sum to 100'); ok = False
for (score, rx), (name, exp) in zip(params, expected):
    got = [c for c in ins if re.match(rx, c)]
    status = 'OK ' if got == sorted(exp) else 'BAD'
    if got != sorted(exp): ok = False
    print('%s %-10s %3d pts  %-36s matches %2d tests (expected %2d)' % (status, name, score, rx, len(got), len(exp)))
print('total tests in zip: %d' % len(ins))
pdir = os.path.join(up, 'tests_parts')
if os.path.isdir(pdir):
    pn = []
    for f in sorted(os.listdir(pdir)): pn += zipfile.ZipFile(os.path.join(pdir, f)).namelist()
    same = sorted(pn) == sorted(names) and len(pn) == len(set(pn))
    print('tests_parts/*.zip together contain exactly the files of tests.zip:', same)
    ok &= same
print('ALL GOOD' if ok else 'PROBLEMS FOUND')
sys.exit(0 if ok else 1)
