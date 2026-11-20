#!/usr/bin/env python3
"""Integration test runner. Python is only used for tests, not the compiler."""
import os
import json
from pathlib import Path
import re
import shutil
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

    def compile(self, text, filename='sample.pxl', extra_args=()):
        p = self.work / filename
        p.write_text(text, encoding='utf-8')
        target = self.work / 'program.c'
        done = subprocess.run([str(COMPILER), str(p), '-o', str(target), *extra_args],
                              capture_output=True, text=True, timeout=8)
        return done, target

    def execute(self, source, extra_args=()):
        compiler, dest = self.compile(source, extra_args=extra_args)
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

    def dot_graph(self, path):
        text=path.read_text(encoding='utf-8')
        quoted=r'"((?:\\.|[^"\\])*)"'
        nodes={node:json.loads('"'+label+'"') for node,label in
               re.findall(r'^\s*(n\d+) \[label='+quoted+r'\];$',text,re.MULTILINE)}
        edges=[(parent,child,json.loads('"'+label+'"')) for parent,child,label in
               re.findall(r'^\s*(n\d+) -> (n\d+) \[label='+quoted+r'\];$',text,re.MULTILINE)]
        self.assertIn('digraph PixelLangAST {',text)
        self.assertIn('Program',nodes.values())
        for parent,child,_ in edges:
            self.assertIn(parent,nodes)
            self.assertIn(child,nodes)
        return nodes,edges

    def test_ast_dot_precedence_and_determinism(self):
        source='canvas(100,100);let x=2+3*4;circle(x,20,3,RED);save("a.svg");'
        dot=self.work/'program.dot'
        result,_=self.compile(source,extra_args=['--ast-dot',str(dot)])
        self.assertEqual(result.returncode,0,result.stderr)
        nodes,edges=self.dot_graph(dot)
        labels={node:label.split('\n')[0] for node,label in nodes.items()}
        relations={(labels[a],role,labels[b]) for a,b,role in edges}
        self.assertIn(('binary +','left','int 2'),relations)
        self.assertIn(('binary +','right','binary *'),relations)
        self.assertIn(('binary *','left','int 3'),relations)
        self.assertIn(('binary *','right','int 4'),relations)
        self.assertTrue(any(label.startswith('let x\n@1:') for label in nodes.values()))
        previous=dot.read_bytes()
        result,_=self.compile(source,extra_args=['--ast-dot',str(dot)])
        self.assertEqual(result.returncode,0,result.stderr)
        self.assertEqual(dot.read_bytes(),previous)

    def test_ast_dot_nested_control_and_supported_nodes(self):
        source='''canvas(100,100);background(WHITE);
fn draw(x:int,tone:color,size:float,enabled:bool) {
    translate(x,20) { rotate(45) { scale(size,1) {
        if (!enabled || false) { rect(-1,2,3,4,tone); }
        else { line(1,2,3,4,tone); }
    } } }
}
let x=0;
while (x<1) { { draw(10,rgb(0,255,128),0.5,true); x=x+1; } }
save("nodes.svg");'''
        dot=self.work/'nodes.dot'
        run=self.execute(source,extra_args=['--ast-dot',str(dot)])
        self.assertEqual(run.returncode,0,run.stderr)
        nodes,edges=self.dot_graph(dot)
        labels={node:label.split('\n')[0] for node,label in nodes.items()}
        for expected in ['Canvas','Background','Save nodes.svg','fn draw','param x: int',
                         'param tone: color','param size: float','param enabled: bool',
                         'translate','rotate','scale','if','while','block','assign x',
                         'rect','line','rgb','unary -','unary !','binary ||',
                         'float 0.5','bool true','bool false','var x','color #FFFFFF']:
            self.assertIn(expected,labels.values())
        call=next(node for node,label in labels.items() if label=='call draw')
        self.assertEqual([(role,labels[child]) for parent,child,role in edges if parent==call],
                         [('arg[1]','int 10'),('arg[2]','rgb'),
                          ('arg[3]','float 0.5'),('arg[4]','bool true')])
        relations={(labels[a],role,labels[b]) for a,b,role in edges}
        self.assertIn(('while','body','Statements'),relations)
        self.assertIn(('if','then','Statements'),relations)
        self.assertIn(('if','else','Statements'),relations)
        groups=self.svg('nodes.svg').findall('./{*}g/{*}g/{*}g')
        self.assertEqual([g.attrib for g in groups],[{'transform':'scale(0.5 1)'}])
        self.assertEqual([child.attrib for child in groups[0]],
                         [{'x1':'1','y1':'2','x2':'3','y2':'4','stroke':'#00FF80'}])

    def test_ast_dot_preserves_c_and_svg(self):
        source='canvas(100,100);circle(2+3*4,20,5,RED);save("a.svg");'
        normal=self.execute(source)
        self.assertEqual(normal.returncode,0,normal.stderr)
        c_before=(self.work/'program.c').read_bytes()
        svg_before=(self.work/'a.svg').read_bytes()
        dot=self.work/'program.dot'
        exported=self.execute(source,extra_args=['--ast-dot',str(dot)])
        self.assertEqual(exported.returncode,0,exported.stderr)
        self.assertEqual((self.work/'program.c').read_bytes(),c_before)
        self.assertEqual((self.work/'a.svg').read_bytes(),svg_before)
        nodes,_=self.dot_graph(dot)
        self.assertTrue(any(label.startswith('circle\n') for label in nodes.values()))

    def test_ast_dot_before_semantics(self):
        dot=self.work/'program.dot'
        target=self.work/'program.c'
        target.write_text('previous C',encoding='utf-8')
        result,_=self.compile('canvas(100,100);circle(missing,2,3,RED);save("a.svg");',
                              extra_args=['--ast-dot',str(dot)])
        self.assertNotEqual(result.returncode,0)
        self.assertIn('semantic error:',result.stderr)
        nodes,_=self.dot_graph(dot)
        self.assertTrue(any(label.startswith('var missing\n') for label in nodes.values()))
        self.assertEqual(target.read_text(encoding='utf-8'),'previous C')

    def test_ast_dot_parse_failure_preserves_outputs(self):
        dot=self.work/'program.dot'
        target=self.work/'program.c'
        for source,stage in [('canvas(100,100) save("a.svg");','syntax'),
                             ('canvas(100,100);@save("a.svg");','lexical')]:
            with self.subTest(stage=stage):
                dot.write_text('previous DOT',encoding='utf-8')
                target.write_text('previous C',encoding='utf-8')
                result,_=self.compile(source,extra_args=['--ast-dot',str(dot)])
                self.assertNotEqual(result.returncode,0)
                self.assertIn(stage+' error:',result.stderr)
                self.assertEqual(dot.read_text(encoding='utf-8'),'previous DOT')
                self.assertEqual(target.read_text(encoding='utf-8'),'previous C')

    def test_ast_dot_output_failure(self):
        source='canvas(100,100);save("a.svg");'
        target=self.work/'program.c'
        target.write_text('previous C',encoding='utf-8')
        (self.work/'blocked').write_text('blocker',encoding='utf-8')
        dot=self.work/'destination.dot'
        dot.mkdir()
        (dot/'keep').write_text('previous data',encoding='utf-8')
        for destination in [self.work/'blocked'/'program.dot',dot]:
            with self.subTest(destination=destination):
                result,_=self.compile(source,extra_args=['--ast-dot',str(destination)])
                self.assertNotEqual(result.returncode,0)
                self.assertIn('failed to emit AST',result.stderr)
                self.assertEqual(target.read_text(encoding='utf-8'),'previous C')
                self.assertEqual(list(self.work.glob('*.tmp*')),[])
        self.assertEqual((self.work/'blocked').read_text(encoding='utf-8'),'blocker')
        self.assertEqual((dot/'keep').read_text(encoding='utf-8'),'previous data')

    def test_ast_dot_conflicting_paths(self):
        source='canvas(100,100);save("a.svg");'
        target=self.work/'program.c'
        for destination in [self.work/'sample.pxl',self.work/'program.c',
                            str(self.work)+'/./program.c']:
            with self.subTest(destination=destination):
                target.write_text('previous C',encoding='utf-8')
                result,_=self.compile(source,extra_args=['--ast-dot',str(destination)])
                self.assertNotEqual(result.returncode,0)
                self.assertIn('AST output path conflicts',result.stderr)
                self.assertEqual((self.work/'sample.pxl').read_text(encoding='utf-8'),source)
                self.assertEqual(target.read_text(encoding='utf-8'),'previous C')
        target.unlink()
        result,_=self.compile(source,extra_args=['--ast-dot',str(self.work)+'/./program.c'])
        self.assertNotEqual(result.returncode,0)
        self.assertIn('AST output path conflicts',result.stderr)

    def test_ast_dot_missing_argument(self):
        result,_=self.compile('canvas(100,100);save("a.svg");',extra_args=['--ast-dot'])
        self.assertEqual(result.returncode,2)
        self.assertIn('--ast-dot',result.stderr)

    def test_ast_dot_hardlink_conflict(self):
        source='canvas(100,100);save("a.svg");'
        original=self.work/'sample.pxl'
        original.write_text(source,encoding='utf-8')
        alias=self.work/'alias.dot'
        os.link(original,alias)
        result,_=self.compile(source,extra_args=['--ast-dot',str(alias)])
        self.assertNotEqual(result.returncode,0)
        self.assertIn('AST output path conflicts',result.stderr)
        self.assertEqual(alias.read_text(encoding='utf-8'),source)
        self.assertEqual(original.read_text(encoding='utf-8'),source)

    def test_ast_dot_label_escaping(self):
        # Exercise the exporter API directly, without extending string syntax.
        fixture=self.work/'labels.c'
        fixture.write_text(r'''#include "ast_dot.h"
int main(void) {
    Expr size = {.kind=EX_INT, .loc={1,1}, .integer=10};
    Program p = {.width=&size, .height=&size,
                 .save_path="quote\"slash\\line\n.svg", .loc={1,1}};
    return ast_dot_emit(&p, stdout);
}
''',encoding='utf-8')
        executable=self.work/'labels'
        built=subprocess.run([CC,'-std=c11','-Wall','-Wextra','-Wpedantic',
                              '-I'+str(ROOT/'include'),str(fixture),str(ROOT/'src/ast_dot.c'),
                              '-o',str(executable)],capture_output=True,text=True,timeout=12)
        self.assertEqual(built.returncode,0,built.stderr)
        run=subprocess.run([str(executable)],capture_output=True,text=True,timeout=8)
        self.assertEqual(run.returncode,0,run.stderr)
        dot=self.work/'labels.dot'
        dot.write_text(run.stdout,encoding='utf-8')
        nodes,_=self.dot_graph(dot)
        self.assertIn('Save quote"slash\\line\n.svg',nodes.values())
        if shutil.which('dot'):
            rendered=subprocess.run(['dot','-Tsvg',str(dot)],capture_output=True,text=True,timeout=8)
            self.assertEqual(rendered.returncode,0,rendered.stderr)
            labels=[node.text for node in ET.fromstring(rendered.stdout).findall('.//{*}text')]
            self.assertIn('Save quote"slash\\line',labels)

    @unittest.skipUnless(shutil.which('dot'),'Graphviz dot is optional and not installed')
    def test_ast_dot_graphviz_render(self):
        dot=self.work/'program.dot'
        result,_=self.compile('canvas(100,100);let x=2+3*4;save("a.svg");',
                              extra_args=['--ast-dot',str(dot)])
        self.assertEqual(result.returncode,0,result.stderr)
        rendered=subprocess.run(['dot','-Tsvg',str(dot)],capture_output=True,text=True,timeout=8)
        self.assertEqual(rendered.returncode,0,rendered.stderr)
        root=ET.fromstring(rendered.stdout)
        self.assertEqual(root.tag,'{http://www.w3.org/2000/svg}svg')
        labels=[node.text for node in root.findall('.//{http://www.w3.org/2000/svg}text')]
        self.assertIn('binary +',labels)
        self.assertIn('binary *',labels)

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
                root=self.svg(output)
                if name=='function_forward':
                    circles=root.findall('{http://www.w3.org/2000/svg}circle')
                    self.assertEqual([c.attrib for c in circles],
                                     [{'cx':'50','cy':'40','r':'12','fill':'#1450C8'}])
                else:
                    rects=root.findall('./{*}g/{*}g/{*}g/{*}rect')
                    self.assertEqual([r.attrib for r in rects],
                                     [{'x':'-10','y':'-10','width':'20','height':'20',
                                       'fill':'#0000FF'}])

    def test_six_argument_function(self):
        source='''canvas(100,100);
fn draw(a:int,b:int,c:int,d:int,e:int,f:int) {
    circle(a+b,c+d,e+f,RED);
}
draw(1,2,3,4,5,6);
save("six.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('six.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual(len(circles),1)
        self.assertEqual([circles[0].attrib[k] for k in ('cx','cy','r','fill')],
                         ['3','7','11','#FF0000'])

    def test_nested_function_arguments(self):
        source='''canvas(100,100);
fn draw(x:int,y:int) { circle(x,y,5,BLUE); }
draw((1+2)*(3+4),(5+6)+(7*8));
save("nested.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('nested.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual(len(circles),1)
        self.assertEqual([circles[0].attrib[k] for k in ('cx','cy')],['21','67'])

    def test_function_argument_evaluation_order(self):
        source='''canvas(100,100);
fn draw(x:int,y:int) { circle(x,y,5,BLUE); }
draw((1/0)+2,(1%0)+3);
save("order.svg");'''
        run=self.execute(source)
        self.assertNotEqual(run.returncode,0)
        self.assertIn('division by zero',run.stderr)
        self.assertNotIn('remainder by zero',run.stderr)
        self.assertFalse((self.work/'order.svg').exists())

    def test_zero_argument_call_and_short_circuit_argument(self):
        source='''canvas(100,100);
fn draw(enabled:bool,x:int) {
    if (!enabled) { circle(x,20,5,BLUE); }
}
fn start() { draw(false && (1/0==0),(2+3)*4); }
start();
save("arguments.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('arguments.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual(len(circles),1)
        self.assertEqual(circles[0].attrib['cx'],'20')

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
                run=self.execute(comment+'canvas(100,100);circle(10,20,3,RED);save("a.svg");')
                self.assertEqual(run.returncode,0,run.stderr)
                circles=self.svg('a.svg').findall('{http://www.w3.org/2000/svg}circle')
                self.assertEqual([c.attrib for c in circles],
                                 [{'cx':'10','cy':'20','r':'3','fill':'#FF0000'}])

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

    # Original specification, sections 2 and 5: geometry, color and draw order.
    def test_drawing_attributes_and_execution_order(self):
        source='''canvas(120,80); background(BLACK);
circle(10,20,3,RED);
rect(-4,5,30,40,GREEN);
line(1,2,100,70,BLUE);
save("drawing.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        root=self.svg('drawing.svg')
        self.assertEqual(root.tag,'{http://www.w3.org/2000/svg}svg')
        self.assertEqual(root.attrib,{'width':'120','height':'80','viewBox':'0 0 120 80'})
        self.assertEqual([(child.tag.rsplit('}',1)[-1],child.attrib) for child in root],[
            ('rect',{'x':'0','y':'0','width':'100%','height':'100%','fill':'#000000'}),
            ('circle',{'cx':'10','cy':'20','r':'3','fill':'#FF0000'}),
            ('rect',{'x':'-4','y':'5','width':'30','height':'40','fill':'#00FF00'}),
            ('line',{'x1':'1','y1':'2','x2':'100','y2':'70','stroke':'#0000FF'}),
        ])

    # docs/language.md lists the supported palette explicitly.
    def test_named_palette_colors(self):
        palette=[('BLACK','#000000'),('WHITE','#FFFFFF'),('RED','#FF0000'),
                 ('GREEN','#00FF00'),('BLUE','#0000FF'),('YELLOW','#FFFF00'),
                 ('CYAN','#00FFFF'),('MAGENTA','#FF00FF'),('ORANGE','#FFA500'),
                 ('PURPLE','#800080'),('PINK','#FFC0CB'),('GRAY','#808080')]
        source='canvas(200,100);'+''.join(
            f'circle({i*10},20,3,{name});' for i,(name,_) in enumerate(palette)
        )+'save("palette.svg");'
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('palette.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual([(c.attrib['cx'],c.attrib['fill']) for c in circles],
                         [(str(i*10),color) for i,(_,color) in enumerate(palette)])

    # Specification section 2; docs/grammar.md defines left associativity.
    def test_integer_arithmetic_results(self):
        cases=[('20-5-3',12),('24/4/2',3),('2+3*4',14),('(2+3)*4',20),
               ('17%5',2),('-7/3',-2),('-7%3',-1),('7%-3',1),
               ('(-2147483647-1)%-1',0)]
        source='canvas(100,100);'+''.join(
            f'circle({expression},{i*10},1,RED);' for i,(expression,_) in enumerate(cases)
        )+'save("arithmetic.svg");'
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('arithmetic.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual([(c.attrib['cx'],c.attrib['cy']) for c in circles],
                         [(str(value),str(i*10)) for i,(_,value) in enumerate(cases)])

    def test_boolean_and_comparison_results(self):
        cases=[('1<2',True),('2<=2',True),('3>2',True),('2>=3',False),
               ('2==2',True),('2!=2',False),('true==false',False),
               ('RED!=BLUE',True),('!true',False),('true || false && false',True),
               ('(true || false) && false',False)]
        source='canvas(120,100);'+''.join(
            f'if ({expression}) {{ circle({i*10},20,2,RED); }} '
            f'else {{ circle({i*10},20,2,BLUE); }}'
            for i,(expression,_) in enumerate(cases)
        )+'save("boolean.svg");'
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('boolean.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual([(c.attrib['cx'],c.attrib['fill']) for c in circles],
                         [(str(i*10),'#FF0000' if value else '#0000FF')
                          for i,(_,value) in enumerate(cases)])

    # docs/language.md: initializers resolve before the new binding exists.
    def test_shadowing_initializer_and_outer_assignment(self):
        source='''canvas(100,100); let x=10;
{ let x=x+5; circle(x,10,2,RED); x=x+1; circle(x,20,2,GREEN); }
{ x=x+2; }
circle(x,30,2,BLUE); save("scope.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('scope.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual([(c.attrib['cx'],c.attrib['cy'],c.attrib['fill']) for c in circles],
                         [('15','10','#FF0000'),('16','20','#00FF00'),('12','30','#0000FF')])

    # Original specification, sprint 3: nested blocks and loops, optional else.
    def test_nested_loops_and_optional_else(self):
        source='''canvas(100,100); let row=0;
while (row<2) {
    let col=0;
    while (col<2) {
        if (row==col) { circle(col*20+10,row*20+10,3,RED); }
        else { rect(col*20+10,row*20+10,4,5,BLUE); }
        col=col+1;
    }
    row=row+1;
}
if (false) { circle(90,90,3,GREEN); }
save("loops.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        shapes=list(self.svg('loops.svg'))
        self.assertEqual([s.tag.rsplit('}',1)[-1] for s in shapes],
                         ['circle','rect','rect','circle'])
        self.assertEqual([s.attrib for s in shapes],[
            {'cx':'10','cy':'10','r':'3','fill':'#FF0000'},
            {'x':'30','y':'10','width':'4','height':'5','fill':'#0000FF'},
            {'x':'10','y':'30','width':'4','height':'5','fill':'#0000FF'},
            {'cx':'30','cy':'30','r':'3','fill':'#FF0000'},
        ])

    # Supported extensions are specified in docs/language.md, not spec section 6.
    def test_recursive_function_and_function_keyword(self):
        source='''canvas(100,100);
function draw(n:int) {
    if (n>0) { circle(n*20,30,n,RED); draw(n-1); }
}
draw(3); save("recursive.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        circles=self.svg('recursive.svg').findall('{http://www.w3.org/2000/svg}circle')
        self.assertEqual([(c.attrib['cx'],c.attrib['r']) for c in circles],
                         [('60','3'),('40','2'),('20','1')])

    def test_float_parameters_rgb_and_scoped_transforms(self):
        source='''canvas(100,100);
fn draw(size:float,tone:color) {
    translate(10,20) { rotate(90) { scale(size,2) { circle(1,2,3,tone); } } }
}
if (-1.5 < -1.0 && 2.0/4.0==0.5) {
    draw((1.5+0.5)*2.0/2.0,rgb(0,255,128));
}
circle(40,50,6,BLUE); save("extensions.svg");'''
        run=self.execute(source)
        self.assertEqual(run.returncode,0,run.stderr)
        root=self.svg('extensions.svg')
        self.assertEqual([child.tag.rsplit('}',1)[-1] for child in root],['g','circle'])
        group=root[0]
        for transform in ['translate(10 20)','rotate(90)','scale(2 2)']:
            self.assertEqual(group.tag,'{http://www.w3.org/2000/svg}g')
            self.assertEqual(group.attrib,{'transform':transform})
            self.assertEqual(len(group),1)
            group=group[0]
        self.assertEqual(group.tag,'{http://www.w3.org/2000/svg}circle')
        self.assertEqual(group.attrib,{'cx':'1','cy':'2','r':'3','fill':'#00FF80'})
        self.assertEqual(root[1].attrib,{'cx':'40','cy':'50','r':'6','fill':'#0000FF'})

    # Required rejection behavior: specification sections 2/5 and documented types.
    def test_documented_semantic_rejections(self):
        cases=[
            ('block scope','{ let hidden=1; } circle(hidden,2,3,RED);','undeclared variable'),
            ('branch scope','if (true) { let hidden=1; } circle(hidden,2,3,RED);','undeclared variable'),
            ('loop scope','while (false) { let hidden=1; } circle(hidden,2,3,RED);','undeclared variable'),
            ('while condition','while (1) {}','expected bool'),
            ('circle arity','circle(1,2,3);','expects 4 arguments'),
            ('rect arity','rect(1,2,3,4,RED,5);','expects 5 arguments'),
            ('line color','line(1,2,3,4,5);','expected color'),
            ('background type','background(1);','expected color'),
            ('mixed arithmetic','let x=1+2.0;','matching numeric operands'),
            ('mixed equality','let x=1==true;','matching operand types'),
            ('color ordering','let x=RED<BLUE;','matching numeric operands'),
            ('boolean arithmetic','let x=true+false;','matching numeric operands'),
            ('float remainder','let x=1.0%2.0;','requires two ints'),
            ('function arity','fn draw(x:int) {} draw();','expects 1 arguments'),
            ('duplicate function','fn draw() {} fn draw() {}','duplicate function'),
            ('parameter scope','fn draw(x:int) {} circle(x,2,3,RED);','undeclared variable'),
            ('no capture','let x=10; fn draw() { circle(x,2,3,RED); }','undeclared variable'),
            ('rgb arity','let tone=rgb(1,2);','expects 3 arguments'),
            ('rgb channel type','let tone=rgb(1,true,3);','requires int channels'),
            ('transform arity','translate(1) {}','expects 2 arguments'),
            ('transform type','rotate(1.0) {}','expected int'),
        ]
        for name,body,diagnostic in cases:
            with self.subTest(name=name):
                result,_=self.compile('canvas(100,100);'+body+'save("a.svg");')
                self.assertNotEqual(result.returncode,0)
                self.assertRegex(result.stderr,r'sample\.pxl:\d+:\d+: semantic error:')
                self.assertIn(diagnostic,result.stderr)

    def test_documented_lexical_rejections(self):
        for source in [
            'canvas(100,100); let x=2147483648; save("a.svg");',
            'canvas(100,100); let x=12abc; save("a.svg");',
            'canvas(100,100); save("unterminated);',
            r'canvas(100,100); save("unsupported\n.svg");',
        ]:
            with self.subTest(source=source):
                result,_=self.compile(source)
                self.assertNotEqual(result.returncode,0)
                self.assertRegex(result.stderr,r'sample\.pxl:\d+:\d+: lexical error:')

    def test_required_program_structure(self):
        for source in [
            'circle(1,2,3,RED);save("a.svg");',
            'canvas(100,100);circle(1,2,3,RED);',
            'canvas(100,100);canvas(100,100);save("a.svg");',
            'canvas(100,100);circle(1,2,3,RED);background(BLACK);save("a.svg");',
            'canvas(100,100);if (true) circle(1,2,3,RED);save("a.svg");',
        ]:
            with self.subTest(source=source):
                result,_=self.compile(source)
                self.assertNotEqual(result.returncode,0)
                self.assertRegex(result.stderr,r'sample\.pxl:\d+:\d+: syntax error:')

    # Original specification section 5 requires nonpositive size/write failures.
    def test_runtime_nonpositive_geometry_and_scale(self):
        cases=[('canvas(100,0);','dimensions'),('canvas(-1,100);','dimensions')]
        cases += [('canvas(100,100);'+body,diagnostic) for body,diagnostic in [
            ('circle(1,2,-1,RED);','radius'),
            ('rect(1,2,0,4,RED);','width and height'),
            ('rect(1,2,3,0,RED);','width and height'),
            ('rect(1,2,-3,4,RED);','width and height'),
            ('rect(1,2,3,-4,RED);','width and height'),
            ('scale(0,1) {}','scale factors'),
            ('scale(1.0,-0.5) {}','scale factors'),
            ('circle(1,2,3,rgb(-1,0,0));','rgb channel'),
        ]]
        for source,diagnostic in cases:
            with self.subTest(source=source):
                run=self.execute(source+'save("invalid.svg");')
                self.assertNotEqual(run.returncode,0)
                self.assertIn('PixelLang runtime error:',run.stderr)
                self.assertIn(diagnostic,run.stderr)

    def test_svg_destination_open_failure(self):
        # A regular file cannot be used as the parent directory on any platform.
        (self.work/'blocked').write_text('not a directory',encoding='utf-8')
        run=self.execute('canvas(100,100);circle(1,2,3,RED);save("blocked/art.svg");')
        self.assertNotEqual(run.returncode,0)
        self.assertIn('PixelLang runtime error:',run.stderr)
        self.assertIn('cannot open SVG output path',run.stderr)
        self.assertEqual((self.work/'blocked').read_text(encoding='utf-8'),'not a directory')

    # docs/language.md: checked signed arithmetic and loop/recursion limits.
    def test_checked_integer_overflow(self):
        for expression in ['2147483647+1','(-2147483647-1)-1','50000*50000',
                           '-(-2147483647-1)','(-2147483647-1)/-1']:
            with self.subTest(expression=expression):
                run=self.execute('canvas(100,100);let x='+expression+';save("overflow.svg");')
                self.assertNotEqual(run.returncode,0)
                self.assertIn('PixelLang runtime error: signed 32-bit integer overflow',run.stderr)

    def test_documented_execution_limits(self):
        for body,diagnostic in [
            ('while (true) {}','loop iteration limit exceeded'),
            ('fn recurse() { recurse(); } recurse();','function recursion limit exceeded'),
        ]:
            with self.subTest(body=body):
                run=self.execute('canvas(100,100);'+body+'save("limit.svg");')
                self.assertNotEqual(run.returncode,0)
                self.assertIn('PixelLang runtime error:',run.stderr)
                self.assertIn(diagnostic,run.stderr)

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
