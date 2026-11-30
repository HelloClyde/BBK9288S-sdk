"""Execute the built native CRT and GUI call ABI against a mocked service table.

No firmware, NAND or GUI rendering is used. This is a CPU/ABI component test.
"""
import hashlib
import json
import os
from pathlib import Path
import socket
import struct
import subprocess
import time
from qemu_remote import Remote, STACK, SENTINEL

ROOT=Path(__file__).resolve().parents[1]

def main():
    out=ROOT/'build/hello'
    report=json.loads((out/'build-report.json').read_text())
    raw=(out/'hello.bin').read_bytes();base=report['image_base'];syms=report['symbols']
    qemu=ROOT/'.deps/qemu/qemu-system-s1c33.exe'
    # A synthetic 4-byte KNL body satisfies the board loader; no vendor firmware.
    header=bytearray(64);header[:4]=b'KNL '
    struct.pack_into('<I',header,20,4)
    stub=out/'cpu-harness.knl';stub.write_bytes(header+struct.pack('<I',0x02000000))
    with socket.socket() as s:
        s.bind(('127.0.0.1',0));port=s.getsockname()[1]
    env=dict(os.environ);env['PATH']=str(qemu.parent)+os.pathsep+env.get('PATH','')
    remote=None
    with (out/'qemu.log').open('w') as log:
        q=subprocess.Popen([str(qemu),'-M','bbk9288s','-kernel',str(stub),'-S','-display','none',
            '-monitor','none','-serial','none','-gdb',f'tcp:127.0.0.1:{port}'],
            stdout=subprocess.DEVNULL,stderr=log,env=env,
            creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
        try:
            for _ in range(100):
                try:remote=Remote(port);break
                except ConnectionRefusedError:
                    if q.poll() is not None:raise RuntimeError('QEMU exited; see build/hello/qemu.log')
                    time.sleep(.05)
            if remote is None:raise RuntimeError('QEMU connection timeout')
            r=remote
            for offset in range(0,len(raw),512):r.write(base+offset,raw[offset:offset+512])
            # Poison the entire BSS, then verify the CRT initialized it before the call.
            bss=syms['__bss_start__'];end=syms['__bss_end__']
            r.write(bss,b'\xa5'*(end-bss))
            gui=0x026e1000;mock=0x026e0000
            word=lambda name:struct.unpack_from('<I',raw,syms[name]-base)[0]
            offset=word('sdk_messagebox_offset')
            r.write(0x02000200,struct.pack('<7I',0,gui,0,0,0,0,0))
            r.write(gui+offset,struct.pack('<I',mock))
            # Mock MessageBox returns 1 in R4 and uses the native RET instruction.
            r.write(mock,struct.pack('<2H',0x6c14,0x0640))
            r.write(STACK,struct.pack('<I',SENTINEL))
            values=[0]*21;values[6]=0x42;values[16]=base;values[18]=STACK
            assert r.command('G'+struct.pack('<21I',*values).hex())=='OK'
            for address in (mock,SENTINEL):assert r.command(f'Z0,{address:x},2')=='OK'
            r.command('c');regs=struct.unpack('<21I',bytes.fromhex(r.command('g')))
            assert regs[16]==mock,hex(regs[16])
            assert regs[6]==word('sdk_desktop')
            assert r.read(regs[7],16)==b'9288S SDK ready!'
            assert r.read(regs[8],12)==b'Hello 9288S\0'
            assert regs[9]==word('sdk_ok_style')
            assert r.read(syms['tpDL_GUITable'],4)==struct.pack('<I',gui)
            for name in ('tpDL_ROS33Table','tpDL_FSTable','tpDL_CRTLTable'):
                assert r.read(syms[name],4)==bytes(4),name
            assert r.command(f'z0,{mock:x},2')=='OK'
            r.command('c');after=struct.unpack('<21I',bytes.fromhex(r.command('g')))
            assert after[16]==SENTINEL and after[4]==1
            result={'scope':__doc__,'d300_sha256':report['d300_sha256'],
                'raw_sha256':hashlib.sha256(raw).hexdigest(),
                'qemu_sha256':hashlib.sha256(qemu.read_bytes()).hexdigest(),
                'checks':['entry at 0x02700000','BSS reset','relocation table initialization',
                    'GUI arguments R6-R9','GUI result R4','CRT return to caller'],
                'messagebox_offset':offset,'GUI_rendering':'not tested','hardware':'not tested'}
            (out/'qemu-validation.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
            print('PASS: native CRT + MessageBox ABI (mock service, no GUI rendering)')
        finally:
            if remote:remote.sock.close()
            if q.poll() is None:q.terminate()
            q.wait(timeout=10)

if __name__=='__main__':main()
