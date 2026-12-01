#!/usr/bin/env python3
"""Builds ../cms_upload from the TPS task (run after `tps gen`)."""
import json, os, re, shutil, subprocess, zipfile
T = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
U = os.path.join(T, 'cms_upload')
shutil.rmtree(U, ignore_errors=True)
os.makedirs(os.path.join(U, 'attachments')); os.makedirs(os.path.join(U, 'managers'))
sub = json.load(open(os.path.join(T, 'subtasks.json')))['subtasks']
order = sorted(sub, key=lambda s: sub[s]['index'])
# mapping: subtask -> tests
mp = {}
for line in open(os.path.join(T, 'tests', 'mapping')):
    s, t = line.split(); mp.setdefault(s, []).append(t)
def cms_name(t):  # "3-07" -> "03-07"
    a, b = t.split('-'); return '%02d-%02d' % (int(a), int(b))
alltests = sorted({t for v in mp.values() for t in v}, key=cms_name)
ZK = dict(compression=zipfile.ZIP_DEFLATED, compresslevel=9)
with zipfile.ZipFile(os.path.join(U, 'tests.zip'), 'w', **ZK) as z:
    for t in alltests:
        z.write(os.path.join(T, 'tests', t + '.in'), cms_name(t) + '.in')
        z.write(os.path.join(T, 'tests', t + '.out'), cms_name(t) + '.out')
# the same tests split into small archives (~2.5 MB each) for slow connections
PART = 2_500_000
os.makedirs(os.path.join(U, 'tests_parts'))
parts, cur, cursz = [], [], 0
for t in alltests:
    sz = os.path.getsize(os.path.join(T, 'tests', t + '.in')) + os.path.getsize(os.path.join(T, 'tests', t + '.out'))
    if cur and cursz + sz * 0.45 > PART: parts.append(cur); cur, cursz = [], 0
    cur.append(t); cursz += sz * 0.45
if cur: parts.append(cur)
for i, pt in enumerate(parts, 1):
    nm = os.path.join(U, 'tests_parts', 'tests_part%02d.zip' % i)
    with zipfile.ZipFile(nm, 'w', **ZK) as z:
        for t in pt:
            z.write(os.path.join(T, 'tests', t + '.in'), cms_name(t) + '.in')
            z.write(os.path.join(T, 'tests', t + '.out'), cms_name(t) + '.out')
    print('%s: %2d tests %s..%s %.1f MB' % (os.path.basename(nm), len(pt), cms_name(pt[0]), cms_name(pt[-1]), os.path.getsize(nm) / 1e6))
params, expected = [], []
for s in order:
    names = [cms_name(t) for t in mp[s]]
    origins = sorted({n.split('-')[0] for n in names})
    rx = '^(%s)-[0-9]+$' % '|'.join(origins)
    params.append([sub[s]['score'], rx]); expected.append([s, sorted(names)])
with open(os.path.join(U, 'score_type.txt'), 'w') as f:
    f.write('[' + ', '.join('[%d, "%s"]' % (a, b) for a, b in params) + ']\n')
json.dump(expected, open(os.path.join(T, 'cms_tools', 'expected_groups.json'), 'w'), indent=1)
shutil.copy(os.path.join(T, 'statement', 'statement-fa.pdf'), os.path.join(U, 'statement.pdf'))
shutil.copy(os.path.join(T, 'statement', 'statement-en.pdf'), os.path.join(U, 'statement-en.pdf'))
for f in ['grader.cpp', 'trades.h']:
    shutil.copy(os.path.join(T, 'grader', 'cpp', f), os.path.join(U, 'managers', f))
pub = os.path.join(T, 'public')
att = {'trades.h': 'cpp/trades.h', 'grader.cpp': 'cpp/grader.cpp', 'trades.cpp': 'cpp/trades.cpp',
       'compile_cpp.sh': 'cpp/compile_cpp.sh', 'sample-01.in': 'examples/01.in', 'sample-01.out': 'examples/01.out'}
with zipfile.ZipFile(os.path.join(U, 'attachments', 'trades.zip'), 'w', zipfile.ZIP_DEFLATED) as z:
    for k, v in att.items():
        shutil.copy(os.path.join(pub, v), os.path.join(U, 'attachments', k)); z.write(os.path.join(pub, v), 'trades/' + k)
os.makedirs(os.path.join(U, 'sanity'))
for nm in ['model','online','int-overflow','hashmemo1','smallk','wqs-linear','brute','k1','unlimited','wqs-tie','offbyone']:
    shutil.copy(os.path.join(T, 'solution', 'trades-%s.cpp' % nm), os.path.join(U, 'sanity', nm + '.cpp'))
pj = json.load(open(os.path.join(T, 'problem.json')))
tl, ml = pj['time_limit'], pj['memory_limit']
st = open(os.path.join(U, 'score_type.txt')).read().strip()
open(os.path.join(U, 'task_settings.txt'), 'w').write(f'''CMS task settings for "trades" (Best Trades Again)
=====================================================
Task
  Name (short name / codename) : trades
  Title                        : Best Trades Again
  Statements                   : statement.pdf  -> language code "fa"
                                 statement-en.pdf -> language code "en"
  Primary statement            : fa  (optionally also en)
  Attachments                  : attachments/trades.zip (or the individual files in attachments/)
  Submission format            : trades.%l
  Score mode                   : max_subtask  ("Use the sum over each subtask of the best result for that subtask across all submissions")
  Feedback level               : full
  Score precision              : 0
  Tokens                       : token mode "disabled" (no tokens; all testcases public = IOI style full feedback)
  Allowed languages (contest)  : C++17 (g++) / C++20 (g++)  -- only C++ has a grader

Dataset ("Active dataset")
  Description                  : default
  Time limit                   : {tl} (seconds)
  Memory limit                 : {ml}  (MiB; if your panel asks for bytes: {ml*1024*1024})
  Task type                    : Batch
    Compilation                : "Submissions are compiled with a grader"   (parameter value: grader)
    Input file name            : (empty)  -> stdin
    Output file name           : (empty)  -> stdout
    Output evaluation          : "Outputs compared with white diff"         (parameter value: diff)
  Managers                     : managers/grader.cpp, managers/trades.h   (exact names)
  Checker                      : none needed (answer is unique; whitespace-insensitive white diff)
  Score type                   : GroupMin
  Score type parameters        : {st}
  Testcases                    : tests.zip, input template "*.in", output template "*.out"
                                 -> {len(alltests)} testcases, codenames like 01-03; mark all as public

Raw TPS-style parameter summary
  task_type_parameters         : ["grader", ["", ""], "diff"]
''')
print('cms_upload built with', len(alltests), 'tests')
subprocess.check_call(['python3', os.path.join(T, 'cms_tools', 'verify_regex.py')])
