#!/usr/bin/env python3
"""Make tools/gcc-2.7.2-lib/cc1, the compiler for src/lib, from gcc-2.7.2-cdk.

Sony's PsyQ libraries fit SN's cygnus gcc 2.7.2, but a slightly older build
than the one we have (970404). Two later additions change the code, and every
matched library function agrees with both of them being absent:

  assign_parms   970404 also marks parameters that arrive in a register as
                 equivalent to their stack home. That doubles their live
                 length and halves their register priority. Plain gcc 2.7.2
                 only does it for parameters passed on the stack.
  reload         970404 ends with reload_cse_regs, which turns the second
                 load of a constant into a register copy.

The script works on a copy; it checks the hash and the bytes it replaces.
Run from the repo root (tools/setup_tools.sh does): python3 tools/patch_lib_cc1.py
"""
import hashlib
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, 'gcc-2.7.2-cdk', 'cc1')
DST = os.path.join(HERE, 'gcc-2.7.2-lib', 'cc1')
SHA1 = '3a4fbfa4f5cea14fef08f04ef2351bd2ce1db3ca'
BASE = 0x08048000
PATCHES = [
    # assign_parms: test entry_parm, not stack_parm, for being a MEM
    (0x080966b9, '8b8df0feffff', '8b8decfeffff'),
    # reload: always jump over the call of reload_cse_regs
    (0x08173cb9, '7e11', 'eb11'),
]

data = bytearray(open(SRC, 'rb').read())
if hashlib.sha1(data).hexdigest() != SHA1:
    sys.exit('patch_lib_cc1.py: %s is not the expected build' % SRC)
for addr, old, new in PATCHES:
    old, new, off = bytes.fromhex(old), bytes.fromhex(new), addr - BASE
    if data[off:off + len(old)] != old:
        sys.exit('patch_lib_cc1.py: unexpected bytes at %#x' % addr)
    data[off:off + len(new)] = new
os.makedirs(os.path.dirname(DST), exist_ok=True)
with open(DST, 'wb') as f:
    f.write(data)
os.chmod(DST, 0o755)
print('wrote tools/gcc-2.7.2-lib/cc1')
