"""Builds the ARM package. Needs the Python packages ziglang and PySide6. The last part, which makes the
repository, needs repo-tool.py of https://github.com/aaayd/SPAppstore-SampleRepo in the folder next to this one."""
from pathlib import Path
import os, subprocess, sys, shutil, tempfile

root = Path(__file__).resolve().parent
os.chdir(root)
out = root / 'out'
out.mkdir(exist_ok=True)
os.environ.setdefault('ZIG_GLOBAL_CACHE_DIR', str(out / 'zig-cache'))
sys.dont_write_bytecode = True
ihu = root/'ihu'
shared = root/'host'
sys.path.insert(0, str(ihu))
import toolchain

tc = toolchain.Ihu(str(ihu/'openihu'), str(out))
tc.imports('coredll', [ihu/'openihu/spec/coredll.spec'])
tc.cxx_imports('qt', shared/'qt.imports')
obj = str(out/'main.o')
subprocess.check_call(tc.cxx + tc.cflags + tc.cxxflags +
                      ['-I', str(shared), '-c', 'src/main.cpp', '-o', obj])
exe = tc.link('SensusCarPlay.exe',[obj],['coredll','qt'])
from concurrent.futures import ThreadPoolExecutor
br = root/'third_party/bearssl'
flags = ['-I',str(br/'inc'),'-I',str(br/'src'),'-I',str(ihu/'libc'),'-w','-DBR_USE_WIN32_RAND=0','-DBR_USE_WIN32_TIME=0','-DBR_USE_UNIX_TIME=0',
         '-DBR_USE_URANDOM=0','-DBR_USE_GETENTROPY=0','-DBR_LE_UNALIGNED=0','-DBR_BE_UNALIGNED=0']
(out/'br').mkdir(exist_ok=True)
sources = [f for d in ('int','hash','kdf','mac','codec','symcipher','ec','rand') for f in sorted((br/'src'/d).glob('*.c'))]+[root/'src/crypto.c']
def compile_one(f):
    o = out/'br'/(f.stem+'.o')
    if not o.exists() or o.stat().st_mtime < f.stat().st_mtime:
        subprocess.check_call(tc.cc+tc.cflags+flags+['-c',str(f),'-o',str(o)])
    return str(o)
with ThreadPoolExecutor(8) as pool:
    objects = list(pool.map(compile_one, sources))
helper = str(out/'receiver.o')
subprocess.check_call(tc.cxx+tc.cflags+tc.cxxflags+['-Wall','-Wframe-larger-than=3900','-c','src/receiver.cpp','-o',helper])
helper = tc.link('SensusCarPlayReceiver.exe',[helper]+objects,['coredll'])
from PySide6.QtGui import QImage, QPainter, QColor, QPolygon
from PySide6.QtCore import QPoint
with tempfile.TemporaryDirectory(dir=out) as tmp:
    pkg = Path(tmp)
    shutil.copy(exe, pkg)
    shutil.copy(helper, pkg)
    for name in ['LICENSE','LICENSE-host.txt','LICENSE-sdk.txt','NOTICE.txt']:
        shutil.copy(name,pkg/(name if name.endswith('.txt') else name+'.txt'))
    shutil.copy(br/'LICENSE.txt',pkg/'LICENSE-bearssl.txt')
    (pkg/'qml').mkdir()
    for name in ['main.qml']:
        shutil.copy(root/'qml'/name,pkg/'qml')
    for name,size in [('icon',84),('app_pane',84),('mini',80),('tile',176)]:
        image = QImage(size,size,QImage.Format_ARGB32)
        image.fill(0)
        p = QPainter(image)
        p.setRenderHint(QPainter.Antialiasing)
        p.scale(size/100,size/100)
        p.setPen(QColor('#44dec4'))
        p.setBrush(QColor('#102435'))
        p.drawRoundedRect(4,4,92,92,24,24)
        p.setBrush(QColor('#44dec4'))
        p.drawPolygon(QPolygon([QPoint(30,30),QPoint(70,30),QPoint(50,72)]))
        p.end()
        if not image.save(str(pkg/(name+'.png'))):
            raise RuntimeError(name)
    subprocess.check_call([sys.executable,root/'tools/ihu-manifest.py','app.conf',pkg])
    tool = root.parent/'SPAppstore-SampleRepo/repo-tool.py'
    repo = out/'repo'
    def run(action,*args):
        subprocess.check_call([sys.executable,tool,action,repo,*args])
    if not (repo/'spappstore.json').exists():
        run('init','--name','SensusCarPlay')
    run('add',pkg,'--ihu','3.2')
    run('check')
