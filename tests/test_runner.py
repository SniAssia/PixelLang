"""Native driver tests; no display server or GUI libraries required."""
import os
from pathlib import Path
import shutil
import signal
import subprocess
import tempfile
import time
import unittest
import xml.etree.ElementTree as ET

ROOT=Path(__file__).resolve().parents[1]

class NativeRunner(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.shared=tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.shared.cleanup)
        cls.fixture=Path(cls.shared.name)/'fixture'
        cls.cc=shutil.which(os.environ.get('CC','gcc'))
        built=subprocess.run([cls.cc,'-std=c11','-Wall','-Wextra','-Wpedantic',
                              str(ROOT/'tests/runner_fixture.c'),'-o',str(cls.fixture)],
                             capture_output=True,text=True,timeout=15)
        if built.returncode:
            raise RuntimeError(built.stderr)

    def setUp(self):
        self.temp=tempfile.TemporaryDirectory(prefix='pixellang runner ')
        self.addCleanup(self.temp.cleanup)
        self.work=Path(self.temp.name)
        self.install=self.work/'installation with spaces'
        self.install.mkdir()
        self.compiler=self.install/'pixellang'
        shutil.copy2(ROOT/'pixellang',self.compiler)
        shutil.copytree(ROOT/'runtime',self.install/'runtime')
        (self.install/'build').mkdir()
        self.viewer=self.install/'build/pixellang-preview'
        shutil.copy2(self.fixture,self.viewer)
        self.cc_wrapper=self.work/'native compiler'
        shutil.copy2(self.fixture,self.cc_wrapper)
        self.cc_log=self.work/'cc.log'
        self.viewer_log=self.work/'viewer.log'
        self.env=dict(os.environ,CC=str(self.cc_wrapper),TEST_REAL_CC=self.cc,
                      TEST_CC_LOG=str(self.cc_log),TEST_VIEWER_LOG=str(self.viewer_log),
                      TMPDIR=str(self.work))

    def invoke(self,body='circle(10,20,3,RED);',output='actual artwork.svg',args=()):
        source=self.work/'different source name.pxl'
        source.write_text('canvas(100,80);'+body+'save("'+output+'");',encoding='utf-8')
        return subprocess.run([str(self.compiler),str(source),*args],cwd=self.work,
                              env=self.env,capture_output=True,text=True,timeout=20)

    def check_artwork(self,path):
        root=ET.parse(path).getroot()
        self.assertEqual(root.attrib,{'width':'100','height':'80','viewBox':'0 0 100 80'})
        self.assertEqual([node.attrib for node in root.findall('{*}circle')],
                         [{'cx':'10','cy':'20','r':'3','fill':'#FF0000'}])

    def test_default_executes_then_previews_actual_path(self):
        result=self.invoke()
        self.assertEqual(result.returncode,0,result.stderr)
        self.check_artwork(self.work/'actual artwork.svg')
        self.assertEqual(self.viewer_log.read_text().splitlines(),
                         [str(self.work/'actual artwork.svg')])
        for flag in ['-std=c11','-Wall','-Wextra','-Wpedantic']:
            self.assertIn(flag,self.cc_log.read_text().splitlines())
        self.assertEqual(list(self.work.glob('pixellang-run-*')),[])
        # Resource discovery also works when the driver is found through PATH.
        env=dict(self.env,PATH=str(self.install)+os.pathsep+self.env.get('PATH',''))
        result=subprocess.run(['pixellang',str(self.work/'different source name.pxl'),'--no-preview'],
                              cwd=self.work,env=env,capture_output=True,text=True,timeout=20)
        self.assertEqual(result.returncode,0,result.stderr)
        self.check_artwork(self.work/'actual artwork.svg')

    def test_headless_relative_absolute_and_shell_punctuation(self):
        (self.work/'images').mkdir()
        self.viewer.unlink()
        for output in ['images/custom.svg',str(self.work/'absolute.svg'),'artwork.data',
                       "art;touch INJECTED.svg"]:
            with self.subTest(output=output):
                result=self.invoke(output=output,args=['--no-preview'])
                self.assertEqual(result.returncode,0,result.stderr)
                self.check_artwork(self.work/output)
        self.assertEqual(list(self.work.glob('INJECTED*')),[])
        self.assertFalse(self.viewer_log.exists())

    def test_explicit_output_remains_c_only(self):
        result=self.invoke(args=['-o',str(self.work/'program.c')])
        self.assertEqual(result.returncode,0,result.stderr)
        self.assertIn('px_svg_circle(', (self.work/'program.c').read_text())
        self.assertFalse(self.cc_log.exists())
        self.assertFalse(self.viewer_log.exists())
        self.assertFalse((self.work/'actual artwork.svg').exists())

    def test_compile_failure_never_executes_or_previews(self):
        self.env['TEST_CC_FAIL']='1'
        result=self.invoke()
        self.assertEqual(result.returncode,1)
        self.assertIn('C compilation',result.stderr)
        self.assertFalse(self.viewer_log.exists())
        self.assertFalse((self.work/'actual artwork.svg').exists())
        self.assertEqual(list(self.work.glob('pixellang-run-*')),[])
        self.env['CC']=str(self.work/'missing compiler')
        result=self.invoke()
        self.assertEqual(result.returncode,1)
        self.assertIn('C compilation failed',result.stderr)
        self.assertFalse(self.viewer_log.exists())

    def test_runtime_failure_never_previews(self):
        result=self.invoke(body='circle(1/0,20,3,RED);')
        self.assertEqual(result.returncode,1)
        self.assertIn('division by zero',result.stderr)
        self.assertIn('execution',result.stderr)
        self.assertFalse(self.viewer_log.exists())

        result=self.invoke(output='missing-parent/art.svg')
        self.assertEqual(result.returncode,1)
        self.assertIn('cannot open SVG output path',result.stderr)
        self.assertFalse(self.viewer_log.exists())

    def test_frontend_failure_never_invokes_native_compiler(self):
        result=self.invoke(body='circle(missing,20,3,RED);')
        self.assertEqual(result.returncode,1)
        self.assertIn('semantic error:',result.stderr)
        self.assertFalse(self.cc_log.exists())
        self.assertFalse(self.viewer_log.exists())

    def test_preview_failure_preserves_artwork(self):
        for missing in [False,True]:
            with self.subTest(missing=missing):
                self.env['TEST_VIEWER_FAIL']='1'
                if missing:self.viewer.unlink()
                result=self.invoke()
                self.assertEqual(result.returncode,3,result.stderr)
                self.assertIn('preview',result.stderr)
                self.assertIn('Artwork was generated successfully:',result.stderr)
                self.assertIn('--no-preview',result.stderr)
                self.check_artwork(self.work/'actual artwork.svg')

    def test_conflicting_modes(self):
        result=self.invoke(args=['--no-preview','-o',str(self.work/'program.c')])
        self.assertEqual(result.returncode,2)
        self.assertIn('Usage:',result.stderr)
        self.assertFalse(self.cc_log.exists())

    def test_headless_ast_export(self):
        dot=self.work/'tree.dot'
        result=self.invoke(args=['--no-preview','--ast-dot',str(dot)])
        self.assertEqual(result.returncode,0,result.stderr)
        self.assertIn('digraph PixelLangAST',dot.read_text())
        self.check_artwork(self.work/'actual artwork.svg')

    def test_interrupt_execution_and_preview_cleanup(self):
        cases=[(phase,sig,False,group) for phase in ['EXEC','VIEWER']
               for sig in [signal.SIGINT,signal.SIGTERM] for group in [False,True]]
        cases.append(('VIEWER',signal.SIGTERM,True,False))
        for phase,sig,ignore,group in cases:
                with self.subTest(phase=phase,signal=sig,ignored=ignore,group=group):
                    ready=self.work/'ready'
                    ready.unlink(missing_ok=True)
                    source=self.work/'interrupt.pxl'
                    source.write_text('canvas(100,80);circle(10,20,3,RED);save("kept.svg");')
                    env=dict(self.env,**{'TEST_BLOCK_'+phase:'1','TEST_READY':str(ready)})
                    if ignore:env['TEST_IGNORE_SIGNALS']='1'
                    sentinel_ready=self.work/'sentinel-ready'
                    sentinel=subprocess.Popen([str(self.fixture)],env=dict(self.env,TEST_SENTINEL='1',
                                              TEST_READY=str(sentinel_ready)))
                    app=subprocess.Popen([str(self.compiler),str(source)],cwd=self.work,env=env,
                                         stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,
                                         start_new_session=True)
                    try:
                        deadline=time.monotonic()+10
                        while not ready.exists() or not ready.read_text().strip():
                            if app.poll() is not None:self.fail(str(app.communicate()))
                            if time.monotonic()>deadline:self.fail('Child did not reach blocking phase')
                            time.sleep(0.01)
                        child=int(ready.read_text())
                        # Exercise both parent-only signals and terminal-style delivery.
                        if group:os.killpg(app.pid,sig)
                        else:os.kill(app.pid,sig)
                        out,err=app.communicate(timeout=6)
                        self.assertEqual(app.returncode,128+sig,out+err)
                        self.assertEqual(list(self.work.glob('pixellang-run-*')),[])
                        with self.assertRaises(ProcessLookupError):os.kill(child,0)
                        self.assertIsNone(sentinel.poll())
                        if phase=='VIEWER':self.check_artwork(self.work/'kept.svg')
                    finally:
                        if app.poll() is None and ready.exists() and ready.read_text().strip():
                            try:os.killpg(int(ready.read_text()),signal.SIGKILL)
                            except ProcessLookupError:pass
                        try:os.killpg(app.pid,signal.SIGKILL)
                        except ProcessLookupError:pass
                        app.communicate(timeout=5)
                        sentinel.terminate();sentinel.wait(timeout=5)

    def test_output_collisions_preserve_source_c_and_dot(self):
        source=self.work/'protected.pxl'
        target=self.work/'protected.c'
        dot=self.work/'protected.dot'
        (self.work/'subdir').mkdir()
        for save,args in [
            (str(source),['--no-preview']),
            ('./protected.pxl',['--no-preview']),
            ('subdir/../protected.dot',['--no-preview']),
            (str(target),['-o',str(target)]),
        ]:
            with self.subTest(save=save):
                original='canvas(100,80);save("'+save+'");'
                source.write_text(original)
                target.write_text('previous C')
                dot.write_text('previous DOT')
                result=subprocess.run([str(self.compiler),str(source),*args,'--ast-dot',str(dot)],
                                      cwd=self.work,env=self.env,capture_output=True,text=True,timeout=10)
                self.assertNotEqual(result.returncode,0)
                self.assertIn('output path conflicts',result.stderr)
                self.assertEqual(source.read_text(),original)
                self.assertEqual(target.read_text(),'previous C')
                self.assertEqual(dot.read_text(),'previous DOT')
                self.assertFalse(self.cc_log.exists())
        result=subprocess.run([str(self.compiler),str(source),'-o',str(source)],
                              cwd=self.work,env=self.env,capture_output=True,text=True,timeout=10)
        self.assertNotEqual(result.returncode,0)
        self.assertIn('output path conflicts',result.stderr)
        self.assertEqual(source.read_text(),original)

    def test_output_collision_aliases_and_missing_destination(self):
        source=self.work/'aliases.pxl'
        dot=self.work/'saved.dot'
        hardlink=self.work/'hardlink.svg'
        symlink=self.work/'symlink.svg'
        dot.write_text('previous DOT')
        os.link(dot,hardlink)
        symlink.symlink_to(dot)
        for save in [str(hardlink),str(symlink)]:
            with self.subTest(save=save):
                original='canvas(100,80);save("'+save+'");'
                source.write_text(original)
                result=subprocess.run([str(self.compiler),str(source),'--no-preview','--ast-dot',str(dot)],
                                      cwd=self.work,env=self.env,capture_output=True,text=True,timeout=10)
                self.assertNotEqual(result.returncode,0)
                self.assertIn('output path conflicts',result.stderr)
                self.assertEqual(dot.read_text(),'previous DOT')
                self.assertEqual(source.read_text(),original)
        dot.unlink();hardlink.unlink()
        # A dangling save-path symlink would create the not-yet-existing DOT file.
        source.write_text('canvas(100,80);save("'+str(symlink)+'");')
        result=subprocess.run([str(self.compiler),str(source),'--no-preview','--ast-dot',str(dot)],
                              cwd=self.work,env=self.env,capture_output=True,text=True,timeout=10)
        self.assertNotEqual(result.returncode,0)
        self.assertIn('output path conflicts',result.stderr)
        self.assertFalse(dot.exists())
