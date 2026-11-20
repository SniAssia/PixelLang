"""Optional real GTK/librsvg checks, deliberately outside headless discovery."""
import os
from pathlib import Path
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET

ROOT=Path(__file__).resolve().parents[1]
VIEWER=ROOT/'build/pixellang-preview'

def gui_check():
    with tempfile.TemporaryDirectory() as directory:
        work=Path(directory)
        source=work/'sample.pxl'
        source.write_text('canvas(100,80);background(WHITE);'
                          'translate(10,20) { scale(2,1) { circle(0,0,3,RED); } }'
                          'save("actual.svg");')
        flags=shlex.split(subprocess.check_output(['pkg-config','--cflags','--libs','gtk+-3.0'],text=True))
        probe=work/'probe'
        subprocess.run([os.environ.get('CC','gcc'),'-std=c11','-Wall','-Wextra','-Wpedantic',
                        str(ROOT/'tests/preview_probe.c'),*flags,'-o',str(probe)],check=True)
        app=subprocess.Popen([str(ROOT/'pixellang'),str(source)],cwd=work,
                             stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,start_new_session=True)
        try:
            window=subprocess.check_output(['xdotool','search','--sync','--onlyvisible',
                                            '--name','^PixelLang Preview$'],text=True,timeout=15).splitlines()[0]
            first=subprocess.run([str(probe),window],capture_output=True,text=True,timeout=8)
            if first.returncode:raise AssertionError(first.stderr)
            print(first.stdout,end='')
            subprocess.run(['xdotool','windowsize','--sync',window,'200','160'],check=True,timeout=5)
            resized=subprocess.run([str(probe),window],capture_output=True,text=True,timeout=8)
            if resized.returncode:raise AssertionError(resized.stderr)
            if '200x160' not in resized.stdout:raise AssertionError(resized.stdout)
            print(resized.stdout,end='')
            subprocess.run(['xdotool','windowfocus','--sync',window],check=True,timeout=5)
            subprocess.run(['xdotool','key','Escape'],check=True,timeout=5)
            out,err=app.communicate(timeout=8)
            if app.returncode:raise AssertionError(out+err)
            if 'Artwork saved:' not in out:raise AssertionError(out)
            root=ET.parse(work/'actual.svg').getroot()
            if root.find('./{*}g/{*}g/{*}circle').attrib['fill']!='#FF0000':
                raise AssertionError('Artwork output changed')
        finally:
            if app.poll() is None:os.killpg(app.pid,signal.SIGTERM)
            app.communicate(timeout=5)

class NativePreview(unittest.TestCase):
    def test_no_display_preserves_svg_and_reports_preview_failure(self):
        with tempfile.TemporaryDirectory() as directory:
            work=Path(directory)
            source=work/'sample.pxl'
            source.write_text('canvas(100,80);circle(10,20,3,RED);save("kept.svg");')
            env=dict(os.environ,GDK_BACKEND='x11',DISPLAY=':65530')
            result=subprocess.run([str(ROOT/'pixellang'),str(source)],cwd=work,env=env,
                                  capture_output=True,text=True,timeout=15)
            self.assertEqual(result.returncode,3,result.stderr)
            self.assertIn('cannot initialize the display',result.stderr)
            self.assertIn('Artwork was generated successfully:',result.stderr)
            self.assertIn('--no-preview',result.stderr)
            self.assertEqual(ET.parse(work/'kept.svg').getroot().find('{*}circle').attrib,
                             {'cx':'10','cy':'20','r':'3','fill':'#FF0000'})

    def test_invalid_svg_is_preview_error(self):
        with tempfile.TemporaryDirectory() as directory:
            path=Path(directory)/'bad.svg'
            path.write_text('not SVG')
            result=subprocess.run([str(VIEWER),str(path)],capture_output=True,text=True,timeout=8)
            self.assertEqual(result.returncode,3)
            self.assertIn('cannot load SVG',result.stderr)
            self.assertEqual(path.read_text(),'not SVG')

    @unittest.skipUnless(shutil.which('xvfb-run') and shutil.which('xdotool'),
                         'Install xvfb and xdotool for actual-window checks')
    def test_window_pixels_resize_and_close(self):
        env=dict(os.environ,GDK_BACKEND='x11',NO_AT_BRIDGE='1')
        result=subprocess.run(['xvfb-run','-a',sys.executable,str(Path(__file__).resolve()),'--gui'],
                              env=env,capture_output=True,text=True,timeout=40)
        self.assertEqual(result.returncode,0,result.stdout+result.stderr)
        self.assertIn('Verified rendered pixels at 200x160',result.stdout)

if __name__=='__main__':
    if sys.argv[1:]==['--gui']:gui_check()
    else:unittest.main(verbosity=2)
