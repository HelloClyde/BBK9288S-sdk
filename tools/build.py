"""Build a native 9288S D300 application on Windows with the pinned LLVM ABI."""
import argparse, hashlib, json, os, re, shutil, struct, subprocess, tempfile
from pathlib import Path
from d300 import validate_apmk_package, validate_apmk_icon
ROOT=Path(__file__).resolve().parents[1]

def run(args,**kwargs):
    subprocess.run([str(x) for x in args],check=True,**kwargs)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--source',type=Path,default=ROOT/'examples/hello/main.c')
    p.add_argument('--toolchain',type=Path,default=Path(os.environ.get('BBK9288S_TOOLCHAIN',ROOT/'.deps/toolchain')))
    p.add_argument('--output',type=Path,default=ROOT/'build/hello')
    p.add_argument('--title',default='Hello 9288S')
    p.add_argument('--icon',type=Path,help='native 528-byte Apmk icon')
    p.add_argument('--include',type=Path,action='append',default=[],help='additional application include directory')
    a=p.parse_args();tc=a.toolchain/'bin';out=a.output.resolve();out.mkdir(parents=True,exist_ok=True)
    manifest=json.loads((a.toolchain/'manifest.json').read_text())
    if manifest['abi']!='9288-gnu33-r6-r9-return-r4-reserved-r15':
        raise ValueError('Wrong LLVM ABI; use the pinned native toolchain')
    inc=out/'include';inc.mkdir(exist_ok=True)
    # Original SDK uses DOS backslashes inside #include directives.
    # Work on a generated copy, preserving the original headers byte-for-byte.
    for src in (ROOT/'vendor/Down_Include').rglob('*.h'):
        dest=inc/src.relative_to(ROOT/'vendor/Down_Include');dest.parent.mkdir(parents=True,exist_ok=True)
        raw=src.read_bytes()
        raw=re.sub(rb'(?m)^(\s*#\s*include\s*[<"])([^>"\r\n]+)',lambda m:m[1]+m[2].replace(b'\\',b'/'),raw)
        dest.write_bytes(raw)
    flags=['--target=s1c33-none-elf','-O2','-ffreestanding','-fno-builtin','-fno-stack-protector','-fno-common','-DDL_DOWN=1','-Wno-invalid-source-encoding','-I'+str(ROOT/'include'),'-I'+str(inc)]
    application_flags=flags+['-I'+str(path.resolve()) for path in a.include]
    app_sources=[ROOT/'runtime/9288s_crt.c',a.source.resolve()]
    optional_sources=[ROOT/'runtime/9288s_pcm.c',ROOT/'runtime/9288s_keys.c']
    objects=[]
    for i,src in enumerate(app_sources+optional_sources):
        src_flags=application_flags if src==app_sources[1] else flags
        obj=out/f'{i}.o';run([tc/'clang.exe',*src_flags,'-c',src,'-o',obj]);objects.append(obj)
    elf=out/'hello.elf';raw=out/'hello.bin'
    # Pull optional runtime objects only when the application calls them.
    app_count=len(app_sources)
    run([tc/'ld.lld.exe','-T',ROOT/'runtime/application.ld',*objects[:app_count],
         '--start-lib',*objects[app_count:],'--end-lib','-o',elf])
    run([tc/'llvm-objcopy.exe','-O','binary',elf,raw])
    syms={}
    for line in subprocess.check_output([str(tc/'llvm-readelf.exe'),'--symbols',str(elf)],text=True).splitlines():
        parts=line.split()
        if len(parts)>=8 and parts[0].rstrip(':').isdigit():syms[parts[7]]=int(parts[1],16)
    data=raw.read_bytes()
    assert syms['DL_AppMain']==0x02700000
    assert len(data)==syms['__payload_end__']-0x02700000
    assert syms['__bss_end__']<syms['__payload_end__']<=0x02800000
    assert 0<len(data)<=0x100000 and len(data)%4==0
    icon=a.icon or ROOT/'vendor/apmk/ico.bin';validate_apmk_icon(icon)
    with tempfile.TemporaryDirectory(prefix='bbk9288s-apmk-') as d:
        stage=Path(d);shutil.copyfile(ROOT/'vendor/apmk/Apmk.exe',stage/'Apmk.exe')
        shutil.copyfile(raw,stage/'down.bin');shutil.copyfile(icon,stage/'ico.bin')
        if any(c in a.title for c in '\r\n'):raise ValueError('Title must be a single line')
        ini='[COMMON]\r\nNAME=Hello9288S\r\nTYPE=娱乐\r\nVER=0100\r\nTITLE='+a.title+'\r\nCOPYRIGHT=HelloClyde\r\nOSVERSION=0100\r\nERRMSG=OS版本太低\r\nMAGICNUM=12345678\r\n[PROGRAM]\r\nLICON=ico.bin\r\nSICON=\r\nRESOURCE=\r\nDATA=\r\nPROG=down.bin\r\n'
        (stage/'mkap.ini').write_bytes(ini.encode('gbk'))
        run([stage/'Apmk.exe','mkap.ini'],cwd=stage)
        packages=[p for p in stage.glob('*.exe') if p.name.lower()!='apmk.exe']
        assert len(packages)==1,'Apmk did not produce exactly one fresh D300 application'
        validate_apmk_package(packages[0],data,0x12345678,expected_icon=icon.read_bytes())
        shutil.copyfile(packages[0],out/'Hello9288S.exe')
    report={'toolchain':manifest,'image_base':0x02700000,'symbols':syms,
        'raw_sha256':hashlib.sha256(data).hexdigest(),
        'd300_sha256':hashlib.sha256((out/'Hello9288S.exe').read_bytes()).hexdigest(),
        'validation':'build, loader extent and D300 metadata/icon/payload; GUI/hardware acceptance separate'}
    (out/'build-report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    print('BUILD OK',report['d300_sha256'])

if __name__=='__main__':main()
