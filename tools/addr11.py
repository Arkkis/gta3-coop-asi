#!/usr/bin/env python3
# addr11.py [1.1 exe] [-v] -- writes iii/addr/exe11.h: for every 1.0 address the plugin names (EXE_AT(..) and A3(..) in iii/ and shared/iii/)
# the same place in the 1.1 exe, found by comparing the two exes' code (EXE and EXE11 of local.env). Run it after adding an address.
# The compiler moved the code in blocks, so a place is its 1.0 address plus the move of the code around it:
#   code  the bytes around it (20 each side) are the same in both exes; what holds an address or a call's distance (the 1.0 exe's
#         relocations, call/jmp/jcc rel32) is left out of the comparison
#   entry a function's start: the 12 bytes from it, or every call to it in matching code calls that place
#   data  what the matching code reads at the same place in 1.1 names (all of it must agree); no code names it: both neighbours the
#         code names moved alike
#   hand  iii/addr/fix11.tsv: 1.0, 1.1 and the evidence
# plugin-sdk's own 1.1 address, where addr.tsv has one, must agree. Anything not found is listed and nothing is written.
import re, sys, os, struct, glob, bisect, collections
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
env = {}
for f in ('game.env', 'local.env'):
	if os.path.exists(root + '/' + f):
		for l in open(root + '/' + f):
			m = re.match(r'(\w+)=("[^"]*"|[^\s#]*)', l)
			if m: env[m[1]] = os.path.expanduser(os.path.expandvars(m[2].strip('"')))
args = [a for a in sys.argv[1:] if a != '-v']
exe11 = args[0] if args else env.get('EXE11', '')
if not os.path.exists(exe11): sys.exit('addr11.py: no 1.1 exe: give its path or set EXE11 in local.env')
BASE = 0x400000

def load(path):
	d = open(path, 'rb').read()
	pe = struct.unpack_from('<I', d, 60)[0]
	n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
	m = bytearray(0x600000); s = {}
	for i in range(n):
		at = pe + 24 + opt + i * 40
		vs, va, rs, raw = struct.unpack_from('<IIII', d, at + 8)
		m[va:va + rs] = d[raw:raw + rs]; s[d[at:at + 8].rstrip(b'\0').decode('latin1')] = (va, vs)
	return bytes(m), s, BASE + struct.unpack_from('<I', d, pe + 40)[0]
a, sa, ea = load(env['EXE']); b, sb, eb = load(exe11)
if (ea, eb) != (0x5C1E70, 0x5C2130): sys.exit('addr11.py: entry points %#x and %#x are not 1.0 and 1.1' % (ea, eb))
T0, T1 = sa['.text'][0], sum(sa['.text'])
u32 = lambda m, x: struct.unpack_from('<I', m, x)[0]
i32 = lambda m, x: struct.unpack_from('<i', m, x)[0]

masked = bytearray(len(a)); relocs = []; calls = []
p, end = sa['.reloc'][0], sum(sa['.reloc'])
while p < end and u32(a, p + 4) >= 8:
	page, size = u32(a, p), u32(a, p + 4)
	relocs += [page + (e & 0xFFF) for e in struct.unpack_from('<%dH' % ((size - 8) // 2), a, p + 8) if e >> 12 == 3]
	p += size
for x in relocs: masked[x:x + 4] = b'\1' * 4
i = T0
while i < T1 - 6:
	q = 0 if masked[i] else 1 if a[i] in (0xE8, 0xE9) else 2 if a[i] == 0x0F and 0x80 <= a[i + 1] <= 0x8F else 0
	if q and T0 <= i + q + 4 + i32(a, i + q) < T1:
		masked[i + q:i + q + 4] = b'\1' * 4
		if a[i] == 0xE8: calls.append(i)
		i += q + 4
	else: i += 1

def same(x, y, lo, hi, least):	# the unmasked bytes of [x+lo, x+hi) and y's are the same, at least `least` of them
	n = [k for k in range(lo, hi) if not masked[x + k]]
	return len(n) >= least and all(a[x + k] == b[y + k] for k in n)

sdk = {}	# plugin-sdk's 1.0 -> 1.1
for l in open(root + '/iii/addr/addr.tsv'):
	c = l.rstrip('\n').split('\t')
	if c[0] in ('fn', 'data') and c[2].startswith('0x') and c[3].startswith('0x') and int(c[3], 16): sdk.setdefault(int(c[2], 16) - BASE, (c[0], int(c[3], 16) - BASE))
marks = sorted((x, y) for x, (k, y) in sdk.items() if k == 'fn' and T0 <= x < T1 and same(x, y, 0, 12, 4))
starts = [m[0] for m in marks]; allmoves = sorted({y - x for x, y in marks})
def moves(x):	# how far the functions around x moved
	j = bisect.bisect(starts, x)
	return [marks[t][1] - marks[t][0] for t in (j - 1, j) if 0 <= t < len(marks)]

named = collections.defaultdict(set); called = collections.defaultdict(set)
for x in relocs:
	if T0 + 16 <= x < T1:
		d = next((d for d in moves(x) if same(x, x + d, -10, 14, 5)), None)
		if d is not None: named[u32(a, x) - BASE].add(u32(b, x + d) - BASE)
for x in calls:
	d = next((d for d in moves(x) if same(x, x + d, -10, 14, 5)), None)
	if d is not None: called[x + 5 + i32(a, x + 1)].add(x + d + 5 + i32(b, x + d + 1))
sure = sorted((x, min(y)) for x, y in named.items() if len(y) == 1 and x >= T1)
sureAt = [s[0] for s in sure]

def code(x):
	if x in sdk and same(x, sdk[x][1], 0, 12, 4): return sdk[x][1], 'entry'
	if len(called.get(x, ())) == 1: return min(called[x]), 'entry'
	near = moves(x)
	for d in near + [d for d in allmoves if d not in near]:
		if same(x, x + d, -20, 20, 8): return x + d, 'code'
	hits = [x + near[0] + r for r in range(-2500, 2501) if same(x, x + near[0] + r, -20, 20, 16)] if near else []
	if len(hits) == 1: return hits[0], 'code'
	return None, 'the code around it differs'
def data(x):
	if len(named.get(x, ())) == 1: return min(named[x]), 'data'
	j = bisect.bisect(sureAt, x)
	if 0 < j < len(sure):
		(l, lm), (r, rm) = sure[j - 1], sure[j]
		if l == x: j -= 1
		if x in named: return None, 'the code names %s' % ', '.join('%#x' % (BASE + y) for y in sorted(named[x]))
		if lm - l == rm - r: return x + lm - l, 'data between %#x and %#x' % (BASE + l, BASE + r)
		return None, 'no code names it; %#x moved %d, %#x moved %d' % (BASE + l, lm - l, BASE + r, rm - r)
	return None, 'no code names it'

want = collections.defaultdict(list)
for f in sorted(glob.glob(root + '/iii/**/*.*', recursive=True) + glob.glob(root + '/shared/iii/*')):
	if not f.endswith(('.h', '.cpp', '.inc')) or f.endswith(('exe.h', 'exe11.h')): continue
	for n, l in enumerate(open(f, errors='replace'), 1):
		for m in re.finditer(r'\b(?:EXE_AT|A3)\((0x[0-9A-Fa-f]+)', l.split('//')[0]): want[int(m[1], 16) - BASE].append('%s:%d' % (os.path.relpath(f, root), n))
hand = {}
if os.path.exists(root + '/iii/addr/fix11.tsv'):
	for l in open(root + '/iii/addr/fix11.tsv'):
		c = l.rstrip('\n').split('\t')
		if c[0].startswith('0x'): hand[int(c[0], 16) - BASE] = (int(c[1], 16) - BASE, 'hand: ' + c[2])

out = []; bad = []; how = collections.Counter()
for x in sorted(want):
	y, why = hand.get(x) or (code(x) if T0 <= x < T1 else data(x))
	if y is not None and x not in hand and x in sdk and sdk[x][1] != y: y, why = None, 'found %#x, plugin-sdk says %#x' % (BASE + y, BASE + sdk[x][1])
	if y is None: bad.append('%#x (%s): %s' % (BASE + x, ', '.join(want[x][:3]), why)); continue
	how[why.split()[0].rstrip(':')] += 1; out.append((BASE + x, BASE + y, why))
	if '-v' in sys.argv: print('%#x %#x %s' % out[-1])
print('%d addresses: %s' % (len(want), ', '.join('%d %s' % (n, k) for k, n in how.most_common())))
if bad: sys.exit('NOT FOUND, exe11.h not written:\n  ' + '\n  '.join(bad))
with open(root + '/iii/addr/exe11.h', 'w') as f:
	f.write('// exe11.h -- written by tools/addr11.py: the plugin\'s 1.0 addresses and the same places in the 1.1 exe (how each was found: the\n// script\'s top). Included by exe.h in a build for 1.1.\nstatic constexpr ExePair exe11[] = {\n')
	for x, y, why in out: f.write('\t{ 0x%06X, 0x%06X },\n' % (x, y))
	f.write('};\n')
print('-> iii/addr/exe11.h')
