#!/usr/bin/env python3
"""Checks that the sample input/output printed in both statements equal the sample test files byte-for-byte."""
import os, re, sys
T = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
inp = open(os.path.join(T, 'public/examples/01.in')).read()
out = open(os.path.join(T, 'public/examples/01.out')).read()
tin = open(os.path.join(T, 'tests/0-01.in')).read(); tout = open(os.path.join(T, 'tests/0-01.out')).read()
ok = inp == tin and out == tout
for md in ['statement/index.md', 'statement/index-fa.md']:
    blocks = re.findall(r'```\n(.*?)```', open(os.path.join(T, md)).read(), re.S)
    ok &= blocks[-2] == inp and blocks[-1] == out
    print(md, 'sample input/output match' if blocks[-2] == inp and blocks[-1] == out else 'MISMATCH')
print('tests/0-01 equals public/examples/01:', inp == tin and out == tout)
sys.exit(0 if ok else 1)
