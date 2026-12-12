"""PixelLang Studio local FastAPI app. Start: python -m studio.server."""
import os, io, base64
from pathlib import Path
from fastapi import FastAPI, Request, HTTPException
from fastapi.responses import FileResponse, Response, JSONResponse
from fastapi.staticfiles import StaticFiles
from pydantic import BaseModel, Field
from .engine import run, ROOT
from .vision import decode_image,trace
from .ai import synthesize,AIError
from PIL import Image
app=FastAPI(title='PixelLang Studio',docs_url=None,redoc_url=None)
static=Path(__file__).parent/'static'
app.mount('/static',StaticFiles(directory=static),name='static')

@app.middleware('http')
async def local_only(request:Request,call_next):
    # Reject cross-origin browser requests and unbounded JSON body sizes.
    host=request.headers.get('host','').split(':')[0]
    if host not in ('localhost','127.0.0.1','testserver'):
        return JSONResponse({'error':'Local access only.'},status_code=403)
    origin=request.headers.get('origin')
    if origin and origin not in ('http://'+request.headers.get('host',''),'https://'+request.headers.get('host','')):
        return JSONResponse({'error':'Cross-origin requests are disabled.'},status_code=403)
    if request.method=='POST':
        try:
            if int(request.headers.get('content-length','0'))>12*1024*1024:return JSONResponse({'error':'Request too large.'},status_code=413)
        except ValueError:return JSONResponse({'error':'Invalid content length.'},status_code=400)
    response=await call_next(request)
    response.headers['X-Content-Type-Options']='nosniff'
    response.headers['Referrer-Policy']='no-referrer'
    return response

class Source(BaseModel): source:str
class Prompt(BaseModel): prompt:str=Field(max_length=12000)
class Vision(BaseModel): image:str; colors:int=Field(8,ge=2,le=20); detail:int=Field(2,ge=1,le=5); mode:str='local'; prompt:str=Field('',max_length=12000)
class Export(BaseModel): source:str; format:str='png'
@app.get('/')
def home():return FileResponse(static/'index.html')
@app.get('/api/status')
def status():return {'ai':bool(os.environ.get('GEMINI_API_KEY','').strip()),'model':os.environ.get('PIXELLANG_GEMINI_MODEL','gemini-3.1-flash-lite'),'compiler':(ROOT/'pixellang').exists()}
@app.get('/api/examples')
def examples():return {p.stem:p.read_text() for p in sorted((ROOT/'examples').glob('*.pxl'))}
@app.post('/api/compile')
def compile_code(body:Source):return run(body.source)
@app.post('/api/generate')
def generate(body:Prompt):
    try:return synthesize(body.prompt)
    except AIError as e:return JSONResponse({'ok':False,'error':str(e)},status_code=503)
@app.post('/api/reconstruct')
def reconstruct(body:Vision):
    try:
        im=decode_image(body.image);source,stats=trace(im,body.colors,body.detail)
        if body.mode=='local':return {'ok':True,'source':source,'stats':stats,'result':run(source)}
        if body.mode=='ai':return synthesize(body.prompt or 'Reconstruct this image as accurately as possible, factoring repeated geometry into loops.',image=im,initial=source)
        raise ValueError('Unknown reconstruction mode.')
    except AIError as e:return JSONResponse({'ok':False,'error':str(e)},status_code=503)
    except (ValueError,OSError,Image.DecompressionBombError) as e:return JSONResponse({'ok':False,'error':str(e)},status_code=400)
@app.post('/api/export')
def export(body:Export):
    if body.format not in ('svg','png','pdf'):raise HTTPException(400,'Choose svg, png or pdf.')
    result=run(body.source)
    if not result.get('ok'):return JSONResponse(result,status_code=400)
    svg=result['svg'].encode()
    if body.format=='svg':data=svg;mime='image/svg+xml'
    else:
        import cairosvg
        # Bound raster resolution; no external resource references are emitted by the native runtime.
        import xml.etree.ElementTree as ET
        el=ET.fromstring(svg);w=int(el.attrib['width']);h=int(el.attrib['height']);scale=min(1,2048/max(w,h))
        try:
            if body.format=='png':data=cairosvg.svg2png(bytestring=svg,output_width=max(1,round(w*scale)),output_height=max(1,round(h*scale)));mime='image/png'
            else:data=cairosvg.svg2pdf(bytestring=svg,output_width=max(1,round(w*scale)),output_height=max(1,round(h*scale)));mime='application/pdf'
        except Exception as e:return JSONResponse({'error':'Export failed: '+str(e)},status_code=400)
    return Response(data,media_type=mime,headers={'Content-Disposition':f'attachment; filename="pixellang.{body.format}"'})

if __name__=='__main__':
    import uvicorn
    uvicorn.run(app,host='127.0.0.1',port=int(os.environ.get('PIXELLANG_PORT','8000')))
