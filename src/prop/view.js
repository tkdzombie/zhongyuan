'use strict';
const $=id=>document.getElementById(id),notice=$('notice'),canvas=$('water');
const gl=canvas.getContext('webgl2',{antialias:false,alpha:false,depth:true,powerPreference:'default',preserveDrawingBuffer:false});
const low=matchMedia('(prefers-reduced-motion: reduce)').matches;
const press=(key,active)=>$(key).setAttribute('aria-pressed',String(active));
const clamp=(x,a,b)=>Math.max(a,Math.min(b,x)),mix=(a,b,t)=>a+(b-a)*t;
const settings={kind:0,light:true,spin:false,pause:low};
const target=[-.237,.179,.64,.0,.09,0],now=target.slice();
const panes=['night','clay','wire'],views=['home','crane','wick'];
function consume(k){
 const n=$(k),s=n.textContent.trim();n.remove();
 return s;
}
function binary(k){
 const d=consume(k);
 if(Uint8Array.fromBase64)return Uint8Array.fromBase64(d);
 const s=atob(d),out=new Uint8Array(s.length);
 for(let i=0;i<s.length;i++)out[i]=s.charCodeAt(i);return out;
}
function shader(t,s){
 const sh=gl.createShader(t);gl.shaderSource(sh,s);gl.compileShader(sh);
 if(!gl.getShaderParameter(sh,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(sh));
 return sh;
}
function link(s,v,f){
 const p=gl.createProgram();
 gl.attachShader(p,shader(gl.VERTEX_SHADER,s[v]));
 gl.attachShader(p,shader(gl.FRAGMENT_SHADER,s[f]));
 gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p));
 const loc={p};
 for(let i=0;i<gl.getProgramParameter(p,gl.ACTIVE_UNIFORMS);i++){
   const n=gl.getActiveUniform(p,i).name;loc[n]=gl.getUniformLocation(p,n);
 }
 return loc;
}
function texture(ambient=false){
 const t=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D,t);
 gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);
 gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
 gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,ambient?gl.REPEAT:gl.CLAMP_TO_EDGE);
 gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
 return t;
}
async function loadMap(bytes,world=false){
 const uri=URL.createObjectURL(new Blob([bytes],{type:world?'image/webp':'image/png'}));
 const img=new Image();img.src=uri;await img.decode();
 const t=texture(world);
 gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL,false);
 gl.pixelStorei(gl.UNPACK_COLORSPACE_CONVERSION_WEBGL,gl.NONE);
 let src=img;
 const max=gl.getParameter(gl.MAX_TEXTURE_SIZE);
 if(img.naturalWidth>max){
    src=document.createElement('canvas');src.width=max;src.height=Math.round(max*img.naturalHeight/img.naturalWidth);
    src.getContext('2d').drawImage(img,0,0,src.width,src.height);
 }
 gl.texImage2D(gl.TEXTURE_2D,0,gl.SRGB8_ALPHA8,gl.RGBA,gl.UNSIGNED_BYTE,src);
 gl.generateMipmap(gl.TEXTURE_2D);URL.revokeObjectURL(uri);return t;
}
function buffer(type,d){
 const buf=gl.createBuffer();gl.bindBuffer(type,buf);gl.bufferData(type,d,gl.STATIC_DRAW);return buf;
}
async function asset(bytes,coeff){
 const d=new DataView(bytes.buffer);
 if(d.getUint32(0,true)!==0x46546c67||d.getUint32(4,true)!==2||d.getUint32(8,true)!==bytes.length)throw Error('GLB header');
 const length=d.getUint32(12,true),base=28+length;
 const g=JSON.parse(new TextDecoder().decode(bytes.subarray(20,20+length)));
 const range=i=>{const x=g.bufferViews[i],offset=base+(x.byteOffset||0);return bytes.subarray(offset,offset+x.byteLength)};
 const raw=i=>range(g.accessors[i].bufferView);
 const maps=await Promise.all(g.images.map(i=>loadMap(range(i.bufferView))));
 const sampler=a=>a?maps[g.textures[a.index].source]:maps[0];
 let offset=0;
 const shapes=g.meshes.map(q=>{
   const e=q.primitives[0],a=e.attributes,s=g.materials[e.material],m=s.pbrMetallicRoughness;
   const name=q.name,group=name.startsWith('Silk')?1:name.startsWith('Wax')?2:name==='Fire'||name==='Ember'?3:['Wing','Vermilion','Paper'].includes(name)?4:0;
   const vao=gl.createVertexArray();gl.bindVertexArray(vao);
   const n=g.accessors[a.POSITION].count;
   for(const [i,k,w]of[[0,a.POSITION,3],[1,a.NORMAL,3],[2,a.TEXCOORD_0,2]]){
       if(k===undefined)continue;
       buffer(gl.ARRAY_BUFFER,raw(k));
       gl.vertexAttribPointer(i,w,gl.FLOAT,false,0,0);gl.enableVertexAttribArray(i);
   }
   buffer(gl.ARRAY_BUFFER,coeff.subarray(offset,offset+n*8));offset+=n*8;
   for(let d=3;d<5;d++){
      gl.vertexAttribPointer(d,4,gl.UNSIGNED_BYTE,true,8,(d-3)*4);gl.enableVertexAttribArray(d);
   }
   const idx=raw(e.indices),triangles=new Uint16Array(idx.buffer,idx.byteOffset,idx.byteLength/2);
   const edges=new Uint16Array(triangles.length*2);
   for(let i=0,j=0;i<triangles.length;i+=3){
     edges[j++]=triangles[i];edges[j++]=triangles[i+1];
     edges[j++]=triangles[i+1];edges[j++]=triangles[i+2];
     edges[j++]=triangles[i+2];edges[j++]=triangles[i];
   }
   const wire=buffer(gl.ELEMENT_ARRAY_BUFFER,edges),faces=buffer(gl.ELEMENT_ARRAY_BUFFER,idx);
   gl.bindVertexArray(null);
   return {vao,name,group,wire,faces,count:triangles.length,rough:m.roughnessFactor,metal:m.metallicFactor,base:(m.baseColorFactor||[1,1,1]).slice(0,3),
     diffuse:sampler(m.baseColorTexture),mapped:!!m.baseColorTexture,light:sampler(s.emissiveTexture),emission:s.emissiveFactor||[0,0,0]};
 });
 if(offset!==coeff.length)throw Error('Occlusion buffer');
 return shapes;
}
function targetFrame(w,h,aa=false){
 const fb=gl.createFramebuffer();
 gl.bindFramebuffer(gl.FRAMEBUFFER,fb);
 const tex=texture();
 gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA8,w,h,0,gl.RGBA,gl.UNSIGNED_BYTE,null);
 gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,tex,0);
 const depth=gl.createRenderbuffer();gl.bindRenderbuffer(gl.RENDERBUFFER,depth);
 gl.renderbufferStorage(gl.RENDERBUFFER,gl.DEPTH_COMPONENT24,w,h);
 gl.framebufferRenderbuffer(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.RENDERBUFFER,depth);
 if(gl.checkFramebufferStatus(gl.FRAMEBUFFER)!==gl.FRAMEBUFFER_COMPLETE)throw Error('Canvas');
 gl.bindFramebuffer(gl.FRAMEBUFFER,null);
 const q={fb,w,h,tex,depth};
 if(aa&&gl.getParameter(gl.MAX_SAMPLES)>=4){
    q.aa=gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,q.aa);
    for(const [key,format,slot] of [['lit',gl.RGBA8,gl.COLOR_ATTACHMENT0],['z',gl.DEPTH_COMPONENT24,gl.DEPTH_ATTACHMENT]]){
       const b=gl.createRenderbuffer();gl.bindRenderbuffer(gl.RENDERBUFFER,b);
       gl.renderbufferStorageMultisample(gl.RENDERBUFFER,4,format,w,h);
       gl.framebufferRenderbuffer(gl.FRAMEBUFFER,slot,gl.RENDERBUFFER,b);q[key]=b;
    }
    if(gl.checkFramebufferStatus(gl.FRAMEBUFFER)!==gl.FRAMEBUFFER_COMPLETE)throw Error('Multisample target');
    gl.bindFramebuffer(gl.FRAMEBUFFER,null);
 }
 return q;
}
function drop(stage){if(stage){if(stage.aa){gl.deleteRenderbuffer(stage.z);gl.deleteRenderbuffer(stage.lit);gl.deleteFramebuffer(stage.aa)}gl.deleteFramebuffer(stage.fb);gl.deleteRenderbuffer(stage.depth);gl.deleteTexture(stage.tex)}}
function bind(stage){
 gl.bindFramebuffer(gl.FRAMEBUFFER,stage.aa||stage.fb);gl.viewport(0,0,stage.w,stage.h);
 gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
}
function mip(stage){
 if(stage.aa){
    gl.bindFramebuffer(gl.READ_FRAMEBUFFER,stage.aa);
    gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER,stage.fb);
    gl.blitFramebuffer(0,0,stage.w,stage.h,0,0,stage.w,stage.h,gl.COLOR_BUFFER_BIT,gl.NEAREST);
 }
 gl.bindFramebuffer(gl.FRAMEBUFFER,null);
 gl.activeTexture(gl.TEXTURE0);gl.bindTexture(gl.TEXTURE_2D,stage.tex);gl.generateMipmap(gl.TEXTURE_2D);
}
function tex(slot,id,t){
 gl.activeTexture(gl.TEXTURE0+slot);gl.bindTexture(gl.TEXTURE_2D,t);gl.uniform1i(id,slot);
}
let plate,mirror,item,surface,film,meshes,world;
let changed=true,size=true,clock=0,heat=1,start=0;
function resize(){
 const ratio=canvas.clientWidth/canvas.clientHeight;
 const budget=innerWidth<770?1640000:3490000;
 const dpi=Math.min(Math.max(1.14,devicePixelRatio),2.2,Math.sqrt(budget/(canvas.clientWidth*canvas.clientHeight)));
 const w=canvas.width=Math.max(2,Math.round(dpi*canvas.clientWidth)),h=canvas.height=Math.max(2,Math.round(dpi*canvas.clientHeight));
 drop(plate);drop(mirror);plate=targetFrame(w,h,true);mirror=targetFrame(Math.round(w*.67),Math.round(h*.67));
 size=false;
}
function paint(){
 if(size)resize();
 const [theta,alt,d,x,y,z]=now;
 const c=Math.cos(theta),s=Math.sin(theta),u=Math.cos(alt),v=Math.sin(alt),a=-s*u,b=-v,k=-c*u;
 const origin=[x-d*a,y-d*b,z-d*k],matrix=[c,0,-s,-s*v,u,-c*v,a,b,k];
 const aspect=plate.w/plate.h;
 const span=Math.max(.231,.332/aspect,Math.min(.263,.265*aspect-.174));
 const lens=[1/(span*aspect),1/span];
 const flicker=heat*(.95+.048*Math.sin(10.11*clock)+.034*Math.sin(14.31*clock)+.027*Math.cos(23.514*clock));
 function use(u){
   gl.useProgram(u.p);
   if(u.eye)gl.uniform3fv(u.eye,origin);if(u.camera)gl.uniformMatrix3fv(u.camera,false,matrix);
   if(u.lens)gl.uniform2fv(u.lens,lens);if(u.kind)gl.uniform1i(u.kind,settings.kind);
   if(u.time)gl.uniform1f(u.time,clock);if(u.fire)gl.uniform1f(u.fire,flicker);
 }
 function model(sign,outlines=false){
   gl.enable(gl.DEPTH_TEST);gl.depthFunc(gl.LEQUAL);gl.disable(gl.CULL_FACE);
   if(settings.kind===2&&!outlines){gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(1.34,1)}
   use(item);gl.uniform1i(item.drawing,outlines?1:0);gl.uniform1f(item.mirror,sign);
   for(const m of meshes){
     if(m.group===3&&heat<.09&&settings.kind===0)continue;
     gl.bindVertexArray(m.vao);
     gl.uniform1i(item.mapped,m.mapped?1:0);gl.uniform1i(item.coat,m.group);
     gl.uniform1f(item.rough,m.rough);gl.uniform1f(item.metal,m.metal);
     gl.uniform3fv(item.base,m.base);gl.uniform3fv(item.emitted,m.emission);
     tex(0,item.paint,m.diffuse);tex(1,item.glow,m.light);
     gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,outlines?m.wire:m.faces);
     gl.drawElements(outlines?gl.LINES:gl.TRIANGLES,m.count*(outlines?2:1),gl.UNSIGNED_SHORT,0);
   }
   gl.bindVertexArray(null);gl.disable(gl.POLYGON_OFFSET_FILL);gl.disable(gl.DEPTH_TEST);
 }
 bind(mirror);if(settings.kind===0)model(-1);mip(mirror);
 bind(plate);use(surface);tex(0,surface.bank,world);tex(1,surface.reflection,mirror.tex);
 gl.drawArrays(gl.TRIANGLES,0,3);model(1);if(settings.kind===2)model(1,true);mip(plate);
 gl.viewport(0,0,plate.w,plate.h);
 use(film);tex(0,film.plate,plate.tex);gl.uniform2f(film.pixel,1/plate.w,1/plate.h);
 gl.drawArrays(gl.TRIANGLES,0,3);
}
function animate(t){
 const ms=t-start;
 if(ms<29&&start&&!changed){requestAnimationFrame(animate);return}
 const dt=Math.min(.066,ms*.001);start=t;
 if(!settings.pause){clock+=dt;if(settings.spin)target[0]+=dt*.221}
 const step=low?1:1-Math.exp(-dt*10.6);
 let difference=Math.abs(heat-Number(settings.light));
 heat=mix(heat,Number(settings.light),step);
 for(let i=0;i<6;i++){difference+=Math.abs(now[i]-target[i]);now[i]=mix(now[i],target[i],step)}
 if(changed||size||!settings.pause||difference>.0001){
   paint();changed=false;
 }
 if(!settings.pause||difference>.0001||size||changed)frame=requestAnimationFrame(animate);else frame=0;
}
let frame=0;
function request(){changed=true;if(!frame)frame=requestAnimationFrame(animate)}
function spin(b){
 settings.spin=b;press('orbit',b);
 if(b&&settings.pause)pause(false);
 request();
}
function pause(b){
 settings.pause=b;press('freeze',b);
 $('freeze').lastElementChild.textContent=b?'继续':'暂停';
 $('freeze').title=b?'继续时光':'暂停水波与烛火';
 $('run').setAttribute('d',b?'M7 4L20 12L7 20Z':'M8 5v14M16 5v14');
 request();
}
function select(i){
 settings.kind=i;panes.forEach((k,j)=>press(k,i===j));
 $('candle').disabled=i!==0;
 request();
}
function focus(i){
 const pos=[[-.237,.179,.64,0,.09,0],[.231,.074,.31,-.075,.133,.081],[.973,.69,.322,0,.096,0]][i];
 pos[0]+=Math.round((now[0]-pos[0])/6.2831853)*6.2831853;
 target.splice(0,6,...pos);
 views.forEach((k,j)=>press(k,i===j));spin(false);
}
function adjust(dx,dy,r){
 target[0]-=dx;target[1]=clamp(target[1]+dy,.002,1.553);target[2]=clamp(target[2]*r,.184,.97);
 spin(false);$('tip').style.opacity=0;
 views.forEach(k=>press(k,false));request();
}
function events(){
 const positions=new Map();let motion=null;
 function center(){
   const slots=[...positions.values()];
   let [x,y]=slots[0],r=0;
   if(slots.length>1){
      const [a,b]=slots[1];r=Math.max(4,Math.hypot(x-a,y-b));x=(a+x)*.5;y=(b+y)*.5;
   }
   return [x,y,r];
 }
 canvas.onpointerdown=e=>{
   e.preventDefault();canvas.setPointerCapture(e.pointerId);
   positions.set(e.pointerId,[e.clientX,e.clientY]);motion=center();
 };
 canvas.onpointermove=e=>{
   if(!positions.has(e.pointerId))return;
   positions.set(e.pointerId,[e.clientX,e.clientY]);
   const [x,y,r]=center(),s=3.87/Math.max(320,Math.min(innerWidth,innerHeight));
   adjust((x-motion[0])*s,(y-motion[1])*s*.871,r&&motion[2]?motion[2]/r:1);
   motion=[x,y,r];
 };
 function cancel(e){positions.delete(e.pointerId);motion=positions.size?center():null}
 canvas.onpointercancel=canvas.onpointerup=canvas.onlostpointercapture=cancel;
 canvas.ondblclick=()=>focus(0);
 canvas.addEventListener('wheel',e=>{e.preventDefault();adjust(0,0,Math.exp(clamp(e.deltaY*(e.deltaMode?16:e.ctrlKey?6:1),-120,120)*.002))},{passive:false});
 document.onkeydown=e=>{
   if(e.altKey||e.metaKey||e.ctrlKey)return;
   const q={ArrowUp:[0,.123,1],ArrowDown:[0,-.123,1],ArrowLeft:[.19,0,1],ArrowRight:[-.19,0,1],'+':[0,0,.89],'=':[0,0,.89],'-':[0,0,1.124]}[e.key];
   if(q){e.preventDefault();adjust(...q)}
   if(e.key==='0'||e.key==='Home'){e.preventDefault();focus(0)}
   if(e.key===' '&&e.target.tagName!=='BUTTON'){e.preventDefault();pause(!settings.pause)}
 };
 panes.forEach((k,i)=>$(k).onclick=()=>select(i));views.forEach((k,i)=>$(k).onclick=()=>focus(i));
 $('orbit').onclick=()=>spin(!settings.spin);$('freeze').onclick=()=>pause(!settings.pause);
 $('candle').onclick=()=>{
   settings.light=!settings.light;
   press('candle',settings.light);
   $('candle').lastElementChild.textContent=settings.light?'熄灯':'点灯';request();
 };
 addEventListener('resize',()=>{size=true;request()});
 document.onvisibilitychange=()=>{if(document.hidden){cancelAnimationFrame(frame);frame=0}else request()};
 canvas.addEventListener('webglcontextlost',e=>{e.preventDefault();cancelAnimationFrame(frame);notice.hidden=false;notice.textContent='图形设备已暂停，恢复后将重新点灯。'});
 canvas.addEventListener('webglcontextrestored',()=>location.reload());
}
async function enter(){
 if(!gl)throw Error('No WebGL 2');
 const s=JSON.parse(consume('shader'));
 item=link(s,'lamp.vert','lamp.frag');surface=link(s,'quad.vert','water.frag');film=link(s,'quad.vert','grade.frag');
 const assets=await Promise.all([asset(binary('mesh'),binary('occlusion')),loadMap(binary('world'),true)]);
 meshes=assets[0];world=assets[1];
 paint();const err=gl.getError();if(err)throw Error('WebGL '+err);
 events();pause(low);notice.hidden=true;document.documentElement.dataset.ready='yes';
}
enter().catch(e=>{console.error(e.message||String(e));notice.hidden=false;notice.textContent='此设备无法打开三维视图。可以在同一文件夹里用 USDZ 或 GLB 查看莲灯。'});
