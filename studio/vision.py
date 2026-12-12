"""Offline image-to-code tracing. Color quantization -> contours -> primitives.
Not an attempt to recover hidden layers or the original program uniquely.
"""
import base64, io, math, re
from PIL import Image, ImageOps
import numpy as np
import cv2
cv2.setNumThreads(1)
MAX_IMAGE=8*1024*1024

def decode_image(data):
    if not isinstance(data,str):raise ValueError('An image is required.')
    match=re.fullmatch(r'data:image/(?:png|jpeg|webp);base64,([A-Za-z0-9+/=\r\n]+)',data)
    if not match or len(match[1])>MAX_IMAGE*4//3+8:raise ValueError('Use PNG, JPEG or WebP up to 8 MiB.')
    raw=base64.b64decode(match[1],validate=True)
    if len(raw)>MAX_IMAGE:raise ValueError('Image exceeds 8 MiB.')
    with Image.open(io.BytesIO(raw)) as im:
        if im.width*im.height>24_000_000:raise ValueError('Image exceeds 24 megapixels.')
        im=ImageOps.exif_transpose(im).convert('RGBA'); im.thumbnail((768,768))
        bg=Image.new('RGBA',im.size,'white');bg.alpha_composite(im);return bg.convert('RGB')

def as_data_url(im):
    data=io.BytesIO();im.save(data,format='PNG');return 'data:image/png;base64,'+base64.b64encode(data.getvalue()).decode('ascii')

def trace(im,colors=8,detail=2):
    colors=max(2,min(20,int(colors))); detail=max(1,min(5,int(detail)))
    w,h=im.size; rgb=np.asarray(im.convert('RGB')); quant=np.asarray(im.quantize(colors=colors,method=Image.Quantize.MEDIANCUT).convert('RGB'))
    flat=quant.reshape(-1,3); palette,counts=np.unique(flat,axis=0,return_counts=True); order=np.argsort(-counts)
    edge=np.concatenate([quant[0],quant[-1],quant[:,0],quant[:,-1]])
    # Prefer a boundary-dominant background; paint other regions from largest to smallest.
    edge_colors,edge_counts=np.unique(edge,axis=0,return_counts=True); bg=edge_colors[edge_counts.argmax()]
    def color(c):return 'rgb('+','.join(map(str,map(int,c)))+')'
    regions=[]; minimum=max(4,w*h*(0.00065/(detail*detail)))
    for idx in order:
        c=palette[idx]
        if np.array_equal(c,bg):continue
        mask=np.uint8(np.all(quant==c,axis=2))*255
        contours,hierarchy=cv2.findContours(mask,cv2.RETR_CCOMP,cv2.CHAIN_APPROX_SIMPLE)
        if hierarchy is None:continue
        hier=hierarchy[0]
        for i,contour in enumerate(contours):
            if hier[i][3]!=-1:continue
            area=cv2.contourArea(contour)
            if area<minimum:continue
            eps=max(.6,cv2.arcLength(contour,True)*(.013/detail))
            approx=cv2.approxPolyDP(contour,eps,True).reshape(-1,2)
            if len(approx)<3:continue
            holes=[]; child=hier[i][2]
            while child!=-1:
                if cv2.contourArea(contours[child])>=minimum:
                    hole=cv2.approxPolyDP(contours[child],eps,True).reshape(-1,2)
                    if len(hole)>=3:holes.append(hole)
                child=hier[child][0]
            x,y,bw,bh=cv2.boundingRect(contour); peri=cv2.arcLength(contour,True); circ=4*math.pi*area/(peri*peri) if peri else 0
            tone=color(c)
            def path_part(points,reverse=False):
                # nonzero winding: outer and hole contours have opposite orientation from OpenCV.
                if reverse:points=points[::-1]
                return 'M'+' L'.join(f'{a} {b}' for a,b in points)+' Z'
            if holes:
                d=' '.join([path_part(approx)]+[path_part(p) for p in holes]); code=f'path("{d}", {tone});'
            elif len(approx)==4 and area/max(1,(bw-1)*(bh-1))>.9:
                code=f'rect({x}, {y}, {bw}, {bh}, {tone});'
            elif len(approx)==3:
                code='triangle('+', '.join(map(str,approx.flatten()))+', '+tone+');'
            elif circ>.83 and .88<bw/bh<1.13:
                (cx,cy),r=cv2.minEnclosingCircle(contour);code=f'circle({round(cx)}, {round(cy)}, {max(1,round(r))}, {tone});'
            elif len(approx)>6 and len(contour)>=5 and area/(math.pi*bw*bh/4)>.90 and area/(math.pi*bw*bh/4)<1.10:
                code=f'ellipse({round(x+bw/2)}, {round(y+bh/2)}, {max(1,bw//2)}, {max(1,bh//2)}, {tone});'
            else:code='polygon(['+', '.join(map(str,approx.flatten()))+'], '+tone+');'
            regions.append((area,code))
    regions.sort(reverse=True)
    code=f'canvas({w}, {h});\nbackground({color(bg)});\n\n// Approximate vector reconstruction; edit shapes freely.\n'+'\n'.join(c for _,c in regions[:600])+'\nsave("reconstructed.svg");\n'
    return code,{'regions':min(600,len(regions)),'width':w,'height':h,'truncated':len(regions)>600}
