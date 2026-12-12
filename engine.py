"""Native compiler bridge: isolated working directories and bounded subprocesses.
Local development only, not a security boundary for a public multi-user service.
"""
import os, sys, re, subprocess, tempfile, shutil, xml.etree.ElementTree as ET
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
MAX_SOURCE = 250_000
TOKEN = re.compile(r'(?P<comment>//[^\n]*|/\*[\s\S]*?\*/)|(?P<string>"[^"\\\r\n]*")|(?P<float>\d+\.\d+)|(?P<int>\d+)|(?P<identifier>[A-Za-z_][A-Za-z0-9_]*)|(?P<operator>==|!=|<=|>=|&&|\|\||[+*/%<>!=\-])|(?P<punct>[(){}\[\],;:.])|(?P<space>\s+)|(?P<invalid>.)')
KEYWORDS=set('canvas background save let if else while for fn function return struct true false'.split())
COLORS=set('BLACK WHITE RED GREEN BLUE YELLOW CYAN MAGENTA ORANGE PURPLE PINK GRAY'.split())

def token_preview(source):
    """Studio lexical preview; native parser remains authoritative."""
    rows=[]; line=col=1
    for m in TOKEN.finditer(source):
        kind=m.lastgroup; value=m.group()
        if kind not in ('space','comment'):
            if value in KEYWORDS: kind='keyword'
            if value in COLORS: kind='color'
            rows.append(f'{line}:{col:<4} {kind.upper():12} {value[:100]}')
        if '\n' in value: line+=value.count('\n'); col=len(value.rsplit('\n',1)[-1])+1
        else: col+=len(value)
        if len(rows)>=10000: rows.append('… preview limited to 10,000 tokens'); break
    return '\n'.join(rows)

def child_limits():
    # POSIX only. The local server must not be exposed to untrusted networks.
    import resource
    resource.setrlimit(resource.RLIMIT_CPU,(8,8))
    resource.setrlimit(resource.RLIMIT_FSIZE,(16*1024*1024,16*1024*1024))
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    if hasattr(resource,'RLIMIT_AS') and os.uname().sysname!='Darwin':
        resource.setrlimit(resource.RLIMIT_AS,(512*1024*1024,512*1024*1024))

def run(source):
    if not isinstance(source,str) or not source.strip() or len(source.encode('utf-8'))>MAX_SOURCE:
        return {'ok':False,'stage':'input','error':'Provide 1–250,000 bytes of PixelLang source.'}
    result={'ok':False,'tokens':token_preview(source)}
    compiler=ROOT/'pixellang'
    if not compiler.exists(): return dict(result,stage='setup',error='Compiler missing. Run make in the project root.')
    cc=shutil.which(os.environ.get('CC','cc'))
    if not cc:return dict(result,stage='setup',error='C compiler not found.')
    with tempfile.TemporaryDirectory(prefix='pixellang-') as folder:
        p=Path(folder); (p/'source.pxl').write_text(source,encoding='utf-8')
        # Do not pass API keys to any native child process.
        env={'PATH':os.environ.get('PATH','/usr/bin:/bin'),'HOME':folder,'TMPDIR':folder,'LANG':'C','PIXELLANG_STUDIO':'1'}
        def execute(cmd,stage,timeout):
            try:
                if os.name=="posix": cmd=[sys.executable,str(ROOT/"studio/limits.py"),*cmd]
                r=subprocess.run(cmd,cwd=folder,env=env,capture_output=True,text=True,errors="replace",timeout=timeout,start_new_session=True)
                if r.returncode: return None,dict(result,stage=stage,error=(r.stderr or r.stdout or f'Process exited {r.returncode}')[-12000:])
                return r,None
            except (subprocess.TimeoutExpired,OSError,subprocess.SubprocessError) as e:return None,dict(result,stage=stage,error=str(e))
        r,err=execute([str(compiler),'source.pxl','-o','source.c','--ast'],'compiler',10)
        if err:return err
        result.update(ast=r.stdout,c=(p/'source.c').read_text())
        r,err=execute([cc,'-std=c11','-O1','source.c',str(ROOT/'runtime/svg_runtime.c'),'-I'+str(ROOT/'runtime'),'-lm','-o','art'],'C build',15)
        if err:return err
        r,err=execute([str(p/'art')],'runtime',10)
        if err:return err
        try:
            svg=(p/'art.svg').read_text(encoding='utf-8'); ET.fromstring(svg)
        except (OSError,ValueError,ET.ParseError) as e:return dict(result,stage='SVG',error=str(e))
        return dict(result,ok=True,stage='complete',svg=svg)
