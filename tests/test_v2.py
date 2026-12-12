import base64,io,sys,unittest,xml.etree.ElementTree as ET
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from studio.engine import run
from studio.vision import trace,decode_image,as_data_url
from studio.ai import synthesize,AIError
from PIL import Image,ImageDraw
NS='{http://www.w3.org/2000/svg}'
ROOT=Path(__file__).resolve().parents[1]

def program(body):return 'canvas(240,200);\n'+body+'\nsave("test.svg");'
class Extended(unittest.TestCase):
 def good(self,body):
    r=run(program(body));self.assertTrue(r['ok'],r.get('error'));return ET.fromstring(r['svg'])
 def bad(self,body,expected):
    r=run(program(body));self.assertFalse(r['ok']);self.assertIn(expected,r['error'])
 def test_showcase(self):
    r=run((ROOT/'examples/showcase.pxl').read_text());self.assertTrue(r['ok'],r.get('error'));self.assertIn('animateTransform',r['svg']);self.assertIn('Struct Star',r['ast'])
 def test_shapes(self):
    root=self.good('ellipse(20,20,5,9,RED); triangle(0,0,20,0,5,20,BLUE); polygon([0,0,5,10,10,0],RED); polyline([0,0,10,10],BLUE); bezier(0,0,10,20,30,40,50,60,BLUE); arc(30,30,20,0,90,BLUE); path("M0 0 L10 10 Z",RED); text("A & B < C",10,20,12,BLACK);')
    for tag,count in [('ellipse',1),('polygon',2),('polyline',1),('path',3),('text',1)]:self.assertEqual(len(root.findall(NS+tag)),count)
    self.assertEqual(root.find(NS+'text').text,'A & B < C')
 def test_styles(self):
    root=self.good('opacity(0.5){gradient(RED,BLUE,45){stroke(BLACK,2){shadow(1,2,3,GRAY){circle(30,30,20,WHITE);}}}} circle(90,90,5,RED);move(0,0,20,0,1){rect(10,10,5,5,BLUE);}spin(0,360,2){line(10,10,20,20,RED);}')
    circs=root.findall('.//'+NS+'circle');self.assertTrue(circs[0].attrib['fill'].startswith('url(#'));self.assertEqual(circs[0].attrib['stroke-width'],'2');self.assertEqual(circs[1].attrib['fill'],'#FF0000');self.assertNotIn('stroke',circs[1].attrib);self.assertEqual(len(root.findall('.//'+NS+'animateTransform')),2)
 def test_data_types(self):
    root=self.good('struct Dot { at:point; radius:int; tone:color; } fn value(x:int):int {if(x>1){return x*2;}else{return 1;}} let d=Dot(point(25,30),8,RED); d.radius=value(5); let a=[1,2,3]; a[2]=d.radius; for(let i=0;i<len(a);i=i+1){circle(d.at.x+i*20,d.at.y,a[i],d.tone);} let s="abc"; if(s=="abc" && len(s)==3){rect(1,1,2,2,BLUE);}')
    self.assertEqual([x.attrib['r'] for x in root.findall(NS+'circle')],['1','2','10']);self.assertIsNotNone(root.find(NS+'rect'))
 def test_checks(self):
    for b,e in [('let a=[1,true];','array elements'),('let a=[1,2]; let x=a[5];','out of bounds'),('fn f(x:int):int {let y=x;}','without returning'),('opacity(1.5){circle(1,1,1,RED);}','opacity'),('ellipse(1,1,1,1,7);','expected color'),('struct Dot {x:int;} let d=Dot(2);let x=d.y;','unknown field'),('let x=sqrt(-1);','non-finite')]:
        with self.subTest(b=b):self.bad(b,e)
 def test_raster(self):
    url=as_data_url(Image.new('RGB',(3,3),'blue'));r=self.good(f'image("{url}",0,0,30,30);');self.assertEqual(r.find(NS+'image').attrib['href'],url)
 def test_offline_trace(self):
    im=Image.new('RGB',(240,200),'white');d=ImageDraw.Draw(im);d.rectangle((20,20,85,85),fill='blue');d.ellipse((130,70,200,140),fill='red');decoded=decode_image(as_data_url(im));source,stats=trace(decoded);self.assertGreaterEqual(stats['regions'],2);self.assertIn('rect(',source);self.assertIn('circle(',source);r=run(source);self.assertTrue(r['ok'],r.get('error'))
 def test_mock_ai_repair(self):
    calls=[]
    def mock(content,instructions):
        calls.append(content);self.assertIn('PixelLang',instructions)
        return program('circle(1,2,true,RED);') if len(calls)==1 else '```pxl\n'+program('circle(50,50,20,RED);')+'\n```'
    r=synthesize('Draw a circle',call=mock);self.assertTrue(r['ok']);self.assertEqual(r['attempts'],2);self.assertIn('expected int',str(calls[-1]))
 def test_mock_vision(self):
    im=Image.new('RGB',(50,50),'white')
    def mock(content,instructions):
        self.assertTrue(any(c['type']=='input_image' for c in content));return program('rect(0,0,10,10,BLUE);')
    self.assertTrue(synthesize('Trace image',image=im,call=mock)['ok'])
 def test_http(self):
    import subprocess,os,time,json,urllib.request,urllib.error,socket
    with socket.socket() as sock:
        sock.bind(('127.0.0.1',0));port=sock.getsockname()[1]
    env=dict(os.environ,PIXELLANG_PORT=str(port))
    process=subprocess.Popen([sys.executable,'-m','studio.server'],cwd=ROOT,env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    url=f'http://127.0.0.1:{port}'
    def req(path,body=None,headers=None):
        payload=json.dumps(body).encode() if body is not None else None
        request=urllib.request.Request(url+path,data=payload,headers={'Content-Type':'application/json',**(headers or {})})
        with urllib.request.urlopen(request,timeout=8) as r:return r.read()
    try:
        for _ in range(60):
            try:status=json.loads(req('/api/status'));break
            except OSError:time.sleep(.1)
        else:self.fail('Studio did not start')
        self.assertTrue(status['compiler']);self.assertIn(b'PixelLang Studio',req('/'));self.assertIn('showcase',json.loads(req('/api/examples')))
        code=program('circle(20,20,10,RED);');self.assertTrue(json.loads(req('/api/compile',{'source':code}))['ok'])
        for f,m in [('svg',b'<svg'),('png',b'\x89PNG'),('pdf',b'%PDF')]:self.assertTrue(req('/api/export',{'source':code,'format':f}).startswith(m))
        im=as_data_url(Image.new('RGB',(50,50),'white'));self.assertTrue(json.loads(req('/api/reconstruct',{'image':im,'mode':'local'}))['result']['ok'])
        with self.assertRaises(urllib.error.HTTPError) as cm:req('/api/compile',{'source':code},{'Origin':'http://evil.example'})
        self.assertEqual(cm.exception.code,403)
    finally:
        process.terminate()
        try:process.wait(timeout=3)
        except subprocess.TimeoutExpired:process.kill();process.wait()
if __name__=='__main__':unittest.main(verbosity=2)
