#!/usr/bin/env python3
"""Integration test runner. Python is only used for tests, not the compiler."""
import os
from pathlib import Path
import re
import subprocess
import tempfile
import unittest
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
COMPILER = ROOT / 'pixellang'
RUNTIME = ROOT / 'runtime/svg_runtime.c'
CC = os.environ.get('CC', 'cc')

class NativePixelLang(unittest.TestCase):
    def setUp(self):
        self.t = tempfile.TemporaryDirectory()
        self.addCleanup(self.t.cleanup)
        self.work = Path(self.t.name)

    def compile(self, text, filename='sample.pxl'):
        p = self.work / filename
        p.write_text(text, encoding='utf-8')
        target = self.work / 'program.c'
        done = subprocess.run([str(COMPILER), str(p), '-o', str(target)],
                              capture_output=True, text=True, timeout=8)
        return done, target

    def execute(self, source):
        compiler, dest = self.compile(source)
        self.assertEqual(compiler.returncode, 0, compiler.stderr)
        exe = self.work / 'art'
        built = subprocess.run([CC, '-std=c11', '-Wall', '-Wextra', '-Wpedantic',
                                str(dest), str(RUNTIME), '-I'+str(ROOT / 'runtime'),
                                '-lm', '-o', str(exe)],capture_output=True,text=True,timeout=12)
        self.assertEqual(built.returncode, 0, built.stderr)
        run = subprocess.run([str(exe)], cwd=self.work, capture_output=True,text=True,timeout=8)
        return run

    def svg(self, name):
        return ET.parse(self.work / name).getroot()

    def test_circle(self):
        run = self.execute((ROOT/'examples/circle.pxl').read_text())
        self.assertEqual(run.returncode, 0, run.stderr)
        root = self.svg('circle.svg')
        self.assertEqual(root.attrib['width'], '400')
        circ = root.findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual(len(circ), 1)
        self.assertEqual(circ[0].attrib['fill'],'#FF0000')
        self.assertEqual(circ[0].attrib['r'],'50')

    def test_pattern(self):
        run = self.execute((ROOT/'examples/pattern.pxl').read_text())
        self.assertEqual(run.returncode, 0,run.stderr)
        circles = self.svg('pattern.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual(len(circles),9)
        self.assertEqual([c.attrib['cx'] for c in circles], list(map(str,range(60,600,60))))
        self.assertEqual([c.attrib['r'] for c in circles],['12','24']*4+['12'])

    def test_grid(self):
        run=self.execute((ROOT/'examples/grid.pxl').read_text())
        self.assertEqual(run.returncode,0,run.stderr)
        root=self.svg('grid.svg')
        self.assertEqual(len(root.findall('{http://www.w3.org/2000/svg}line')),16)
        self.assertEqual(len(root.findall('{http://www.w3.org/2000/svg}rect')),17)

    def test_flower_extensions(self):
        run=self.execute((ROOT/'examples/flower.pxl').read_text())
        self.assertEqual(run.returncode,0,run.stderr)
        root=self.svg('flower.svg')
        self.assertEqual(len(root.findall('.//{http://www.w3.org/2000/svg}circle')),13)
        self.assertEqual(len(root.findall('.//{http://www.w3.org/2000/svg}rect')),13)
        groups=root.findall('.//{http://www.w3.org/2000/svg}g')
        self.assertEqual(len(groups),36)
        self.assertTrue(any('scale' in g.attrib.get('transform','') for g in groups))

    def test_forward_fn_and_transform(self):
        for name, output in [('function_forward','forward.svg'),('scoped_transform','transform.svg')]:
            with self.subTest(name=name):
                run=self.execute((ROOT/f'tests/valid/{name}.pxl').read_text())
                self.assertEqual(run.returncode,0,run.stderr)
                self.assertTrue((self.work/output).exists())

    def test_precedence_and_shadowing(self):
        source='''canvas(100,100); let x=2+3*4; { let x=(2+3)*4; circle(x,20,5,RED); } circle(x,40,5,BLUE);save("order.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circs=self.svg('order.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual([c.attrib['cx'] for c in circs],['20','14'])

    def test_short_circuit(self):
        source='''canvas(100,100); if (false && (1/0==0)) { circle(1,1,2,RED); } if (true || (1/0==0)) { circle(20,20,5,BLUE); } save("short.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        self.assertEqual(len(self.svg('short.svg').findall('{http://www.w3.org/2000/svg}circle')),1)

    def test_runtime_failure(self):
        for src, problem in [
            ('canvas(100,100); let x=1/0; save("a.svg");','division by zero'),
            ('canvas(100,100); let x=1%0; save("a.svg");','remainder by zero'),
            ('canvas(0,100); save("a.svg");','dimensions'),
            ('canvas(100,100);circle(1,1,0,RED);save("a.svg");','radius'),
            ('canvas(100,100);circle(1,1,3,rgb(256,0,0));save("a.svg");','rgb channel')]:
            with self.subTest(src=src):
                run=self.execute(src)
                self.assertNotEqual(run.returncode,0)
                self.assertIn(problem,run.stderr)

    def test_invalid_compiler_inputs(self):
        bad=[
            ('canvas(100,100);circle(1,2,true,RED);save("a.svg");','semantic'),
            ('canvas(100,100);circle(q,2,1,RED);save("a.svg");','semantic'),
            ('canvas(100,100);let x=1;let x=2;save("a.svg");','semantic'),
            ('canvas(100,100); let x=2; x=RED;save("a.svg");','semantic'),
            ('canvas(100,100);if (1) {} save("a.svg");','semantic'),
            ('canvas(100,100);missing(10);save("a.svg");','semantic'),
            ('canvas(100,100);@ save("a.svg");','lexical'),
            ('canvas(100,100) save("a.svg");','syntax'),
            ('canvas(100,100);save("a.svg"); circle(1,1,2,RED);','syntax'),
            ('canvas(100,100);save("a.svg"); /*','lexical'),
        ]
        for src, stage in bad:
            with self.subTest(src=src):
                result,target=self.compile(src)
                self.assertNotEqual(result.returncode,0)
                self.assertIn(stage,result.stderr)
                self.assertRegex(result.stderr,r'sample\.pxl:\d+:\d+:')
                self.assertFalse(target.exists())

    def test_block_comment_closures(self):
        for comment in ['/* hello */', '/* hello **/', '/***/',
                        '/* hello *****/', '/* first\n ** second\n***/']:
            with self.subTest(comment=comment):
                result,target=self.compile(comment+'canvas(100,100);save("a.svg");')
                self.assertEqual(result.returncode,0,result.stderr)
                self.assertTrue(target.exists())

    def test_block_comment_resumes_scanning(self):
        result,target=self.compile('/***/@canvas(100,100);save("a.svg");')
        self.assertNotEqual(result.returncode,0)
        self.assertIn('sample.pxl:1:6: lexical error: unexpected character',result.stderr)
        self.assertFalse(target.exists())

    def test_unterminated_block_comment_location(self):
        for source,location in [('/* unterminated','1:1'),
                                ('/* unterminated **','1:1'),
                                ('\n  /* unterminated\n **','2:3')]:
            with self.subTest(source=source):
                result,target=self.compile(source)
                self.assertNotEqual(result.returncode,0)
                self.assertIn('sample.pxl:'+location+
                              ': lexical error: unterminated block comment',result.stderr)
                self.assertFalse(target.exists())

    def test_atomic_output_on_failure(self):
        result,target=self.compile('canvas(100,100);save("x.svg");')
        self.assertEqual(result.returncode,0,result.stderr)
        old=target.read_bytes()
        result,target=self.compile('canvas(100,100);let x=RED+1;save("x.svg");')
        self.assertNotEqual(result.returncode,0)
        self.assertEqual(target.read_bytes(),old)

    def test_wrong_fn_arguments(self):
        src='canvas(100,100); fn draw(x:int,p:color){circle(x,2,4,p);} draw(20,1);save("a.svg");'
        result,_=self.compile(src)
        self.assertNotEqual(result.returncode,0)
        self.assertIn('expected color',result.stderr)

if __name__=='__main__':
    unittest.main(verbosity=2)
