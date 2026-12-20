// The curl is advected before the finer octaves. March only through the
// intersection of the view ray with the local box above the steaming crockery.
inline float steam(float3 eye,float3 ray,float limit,float jitter,constant World&g,FieldTex field,int k){
    float4 source=g.breath[k];
    if(source.w<=0.)return 0.;
    float size=source.w;
    float3 p0=(eye-source.xyz)/size;
    float3 extent=float3(.154,.287,.131);
    float3 a=(float3(-extent.x,-.008,-extent.z)-p0)/ray;
    float3 b=(extent-p0)/ray;
    float3 v=min(a,b),u=max(a,b);
    float start=max(0.f,max(max(v.x,v.y),v.z));
    float stop=min(limit/size,min(min(u.x,u.y),u.z));
    if(start>=stop)return 0.;
    float t=g.cam.w+13.31*k;
    float fog=0.;
    float speed=(1.+.212*sin(t*.73))*.093;
    float adv=.089*t+.013*sin(t*.64);
    float step=(stop-start)/36.;
    for(int j=0;j<36;j++){
        float3 p=p0+ray*(start+(j+jitter)*step);
        float h=saturate((p.y+.003)/.286);
        float2 lift=float2(.053*sq(h),0);
        float3 z=float3(p.x,p.y-adv,p.z);
        float3 noise=field.sample(noiseS,z*1.361+t*float3(.003,.031,.021),level(.01)).rgb-.5;
        float2 bend=(.038+.049*h)*noise.xy;
        float2 d=p.xz-lift-bend;
        float rad=length(d);
        float curtain=exp(-sq(rad/(.052-.011*h+.029*h*h)));
        if(curtain<.008f)continue;
        float3 q=(z+float3(noise.r*.019,noise.b*.011,noise.g*.022))*float3(3.771,1.031,3.71);
        float3 tex=field.sample(noiseS,q,level(.01)).rgb;
        float w=.51*tex.r+.31*tex.g+.18*tex.b;
        float peak=.59+.21*h-.28*noise.y;
        float strand=exp(-sq((w-.594+.087*noise.z)/.061));
        float f=smoothstep(peak-.189f,peak+.053f,w);
        float mask=smoothstep(.0f,.133f,h)*(1.-smoothstep(.214f,.993f,h));
        fog+=mask*curtain*(.73*f+.55*strand+.031)*step;
    }
    return fog*g.steamPower[k];
}
// Traces window beads in the plane of the casement. Radius and speed are in
// world units, and every aperture ray meets a different point of the glass.
inline float3 bead(float2 q,float2 wh,float weight){
    float2 x=q/wh;
    float h=1.-dot(x,x);
    if(h<0)return 0;
    return float3(x,smoothstep(0.f,.21f,h)*weight);
}
inline float3 glassAt(float2 p,float2 freq,float t,float fraction,float drift){
    float2 q=p*freq;
    float col=floor(q.x);
    float a=hash(col+freq.x);
    q.y+=a*19+t*drift*(.57+a*.61)+sin(t*.81+3*a)*min(.641f,drift);
    float2 cell=floor(q);
    float3 n=hash33(float3(cell,freq.x));
    float2 h=fract(q)-.5;
    if(n.z>fraction)return 0.f;
    float scale=.043+.221*sq(n.x);
    h.x-=(n.y-.5)*.354+.05*sin(p.y*206+col)*step(.11f,drift);
    h.y-=(n.z-.5)*.31;
    float e=drift>.01f?.417f:.957f;
    float radius=scale*e*(1.+.129*sin(n.y*47.+2.99*t));
    float3 g=bead(h,float2(scale*(1.-.17*h.y),radius),1.);
    if(drift>.01f&&h.y>.0f){
        float line=max(.012f,scale*.271);
        float mask=smoothstep(.39f,.06f,h.y);
        float fine=1.-smoothstep(.33f,1.0f,abs(h.x)/line);
        float f=fine*mask*saturate(.36+.66*sin(1397*p.y+cos(p.y*273.)));
        if(f>g.z)g=float3(h.x/line,.61*cos(1397*p.y),f);
    }
    return g;
}
inline float3 windowWater(float3 input,float2 uv,float deviceZ,constant World&g,ImageTex frame,thread float&blur){
    float4 a=g.custom[14],b=g.custom[15];
    float3 d=viewRay(uv,g);
    float dist=(a.z-g.cam.z)/d.z;
    if(dist<=0.||dist>g.aim.w/max(.0000001f,deviceZ))return input;
    float2 p=g.cam.xy+d.xy*dist;
    if(any(p<b.xy)||any(p>b.zw))return input;
    if(g.custom[16].w>.001f&&p.x>g.custom[16].x&&p.x<g.custom[16].y&&p.y<g.custom[16].z)return input;
    float t=g.cam.w;
    float3 a1=glassAt(p,float2(87.62,86.714),t,.47,.0021);
    float3 a2=glassAt(p,float2(214.71,226.11),t,.51,0.);
    float3 a3=glassAt(p,float2(36.76,11.66),t,.617,1.58);
    float3 water=a1.z>a2.z?a1:a2;
    if(a3.z>water.z)water=a3;
    float2 q=p-a.xy;
    // A swelling drop detaches and slides past the camera just before the rack focus.
    float run=.0013*t+.0058*sq(max(0.f,t-.76f))+.041*sq(max(0.f,t-2.29f));
    float r=.00349+.00061*sin(t*.793);
    q.y+=run;
    q.x+=.000719*sin(194.*p.y+1.61);
    float3 hero=bead(q,float2(r*(1.-.291*smoothstep(0.f,.006f,q.y)),r*(1.281+.477*t)),1.);
    if(hero.z>0.)water=hero;
    float trace=(1.-smoothstep(.00024f,.000977f,abs(q.x)))*smoothstep(.0f,.011f,q.y)*(1.-smoothstep(.0f,.052f,p.y-a.y))*(.22+.116*cos(1763*p.y));
    water.z=max(trace,water.z);
    float2 st=water.xy;
    float stretch=saturate(1.-dot(st,st));
    float3 normal=normalize(float3(st,sqrt(stretch)));
    float2 screenOff=float2(dot(g.right.xyz,float3(normal.xy,0.)),dot(-g.up.xyz,float3(normal.xy,0.)));
    float2 mag=screenOff*float2(1,g.up.w)*(.127+.037*(1.-stretch))/g.right.w;
    float2 move=uv-mag;
    float3 ray;
    ray.r=frame.sample(softS,move+.017*mag).r;
    ray.g=frame.sample(softS,move).g;
    ray.b=frame.sample(softS,move-.017*mag).b;
    float3 highlight=0;
    float lit=max(0.f,dot(normal,normalize(float3(-.37,.71,.521))));
    float warm=max(0.f,dot(normal,normalize(float3(.31,-.59,.66))));
    highlight+=float3(.421,.71,1.)*(2.7*pow(lit,162.f)+.36*pow(lit,16.f));
    highlight+=float3(1.,.54,.18)*(1.43*pow(warm,113.f)+.091*pow(warm,13.f));
    highlight+=float3(.23,.42,.51)*pow5(1.-abs(normal.z));
    float3 col=ray*(.526+.403*stretch)+highlight;
    float a0=saturate(water.z*a.w);
    float haze=.023+.011*sin(p.x*117.+.61*sin(p.y*34.));
    blur=mix(blur,clamp((1.-g.lens.x/dist)*g.lens.y,-.047f,.047f),a0);
    return mix(input*(1.-haze)+float3(.014,.037,.053)*haze,col,a0);
}

#define OutTex texture2d<float,access::write>
// Participating medium, single scattering in shadow cascades. RGB light, A transmittance.
kernel void volPass(constant World&g[[buffer(0)]],depth2d<float> depth[[texture(0)]],FieldTex field[[texture(1)]],ShadTex sh[[texture(2)]],OutTex vol[[texture(3)]],uint2 id[[thread_position_in_grid]]){
    if(id.x>=vol.get_width()||id.y>=vol.get_height())return;
    float2 uv=(float2(id)+.5)/float2(vol.get_width(),vol.get_height());
    float3 ray=viewRay(uv,g);
    float limit=g.aim.w/max(1e-7f,depth.sample(nearS,uv))*length(ray);
    float3 d=normalize(ray);float3 eye=g.cam.xyz;
    float amt=g.fog.x;
    float span=g.fog.y;
    float scatter=g.fog.z;
    float sea=g.fog.w;
    float tr=1.; float3 c=0;
    float md=min(limit,g.wind.w);
    float mu=saturate(dot(d,g.sun.xyz));
    float3 sun=g.key.rgb*scatter*(.08f+pow(mu,8.f)*.52f+pow(mu,48.f)*1.72f)*(1.+g.storm.x*2.);
    float jitter=fract(ign(float2(id))+g.offsets.z);
    int ns=int(g.render.w);
    for(int k=0;k<ns;++k){
        float q=(float(k)+jitter)/float(ns);
        float3 p=eye+(md*q*q)*d;
        float dy=max(0.f,p.y-sea)/span;
        float slice=md*max(.13f,q*2.)/float(ns);
        float base=exp(-dy*.75);
        float3 uvw=((p+g.wind.xyz*g.cam.w)/span)*float3(.022,.043,.022);
        float f=clouds(field,uvw);
        float detail=fognoise(field,uvw*4.1);
        float b=smoothstep(.24f,.76f,.83f*f+.17f*detail);
        float density=(.19+.81*b)*(.13+base)*amt;
        // A separate sea of low stratocumulus; its top rolls with horizontal shear.
        float bank=0,shaft=0;
        if(g.custom[6].x>0.){
            float4 l=g.custom[6];
            float3 r=p+g.wind.xyz*g.cam.w*l.w;
            float y=(p.y-l.y)/l.z;
            if(y<3.5 && y>-5.5){
                float3 p0=r*float3(.0069,.016,.0069)/l.z;
                float mass=clouds(field,p0);
                float wave=clouds(field,p0*3.76+.02f*mass);
                float fold=fognoise(field,p0*12.37+wave*.01);
                float h=abs(y+(mass-.47)*3.17+(wave-.5)*1.27);
                float mist=.53*mass+.32*wave+fold*.15;
                bank=(smoothstep(.376f,.623f,mist)*exp(-sq(h)*.867f)+.049*exp(-abs(y)*.8f))*l.x;
                density+=bank;
            }
        }
        // Pyramidal volume projected by the opening of the two leaves, mask attenuates the sides.
        if(g.custom[7].x>0.f){
            float4 l=g.custom[7];
            float z=p.z-8.;
            float r=max(1.8f,1.f+max(-11.f,z)*.032f);
            float breadth=l.y*(.87+max(z,0.f)*.0096f)+.138f;
            float mask=1.-smoothstep(.62f,1.15f,abs(p.x)/breadth);
            mask*=1.-smoothstep(.71f,1.24f,abs(p.y-21.)/(20.f+max(z,0.f)*.24f));
            float noise=clouds(field,float3(p.xy/r,z*.019)*.047+g.cam.w*float3(.017,.002,.009));
            shaft=mask*exp(-abs(z)*.068)*(.12+.88*smoothstep(.21f,.67f,noise))*(1.-smoothstep(38.f,76.f,-z))*l.x;
            density+=shaft*.043;
        }
        float opacity=1.-exp(-density*slice);
        float3 s=lightProj(p,g);
        float sunlit=1.;
        if(max(abs(s.x),abs(s.y))<1 && s.z>0 && s.z<1)sunlit=sh.sample_compare(shadeS,screen(s.xy),s.z+.00018);
        float3 col=g.haze.rgb*(.46+f*.94f)+sunlit*sun*(.57+f*.52);
        if(bank>0.f)col+=g.custom[8].rgb*(sunlit*.38+.21+f*.36)*min(1.f,bank/max(1.e-5f,density)*1.23f);
        if(shaft>0.f)col+=float3(1,.212,.031)*shaft*g.custom[7].z*(.4+pow(saturate(-d.z),6.f));
        for(uint l=0;l<min(6u,g.nlight);l++){
            Lamp li=g.lights[l]; float3 dd=p-li.pos.xyz;
            col+=li.rgb.rgb*(.114f/(.87*dot(dd,dd)+sq(li.pos.w)*3.5));
        }
        // Angular scattering through a pierced mandorla. Integrate actual thickness up to
        // the first opaque object, in the same depth buffer as the atmosphere.
        if(g.custom[25].w>0.f){
            float R=g.custom[25].w;
            float3 q=(p-g.custom[25].xyz)/R;
            float dist=length(q.xy);
            if(dist<3.9 && abs(q.z)<1.97){
                float2 axis=q.xy/max(.0001f,dist);
                float3 a=float3(rot(axis,g.custom[26].w),.39+dist*.0021);
                float ray=clouds(field,a*float3(.54,.54,.421));
                float ray2=fognoise(field,a*float3(2.16,2.16,.21));
                float narrow=smoothstep(.433f,.666f,.27*ray2+.73*ray);
                float arc=(.193+.661*narrow+.181*ray2);
                float circle=exp(-sq((dist-1.069f)*2.47f))*exp(-sq(q.z*3.51));
                float disk=exp(-sq(dist*1.67))*exp(-sq(q.z*1.876));
                float shaft=arc*exp(-1.43*max(0.f,dist-.84f))*(1.-smoothstep(.061f,.94f,abs(q.z)/(.231+dist*.457)));
                float power=shaft*.839+circle*.451+disk*.314;
                c+=g.custom[26].rgb*(power*tr*slice/R)*(.41+1.031*f);
            }
        }
        c+=col*tr*opacity;
        tr*=1.-opacity;
        if(tr<.006)break;
    }
    if(g.steamPower.x+g.steamPower.y+g.steamPower.z>.001){
        float f=0;
        for(int j=0;j<3;j++)f+=steam(eye,d,limit,jitter,g,field,j);
        float damp=exp(-f*6.81);
        c+=mix(float3(.236,.36,.451),float3(.713,.757,.77),mu)*(1.-damp);
        tr*=.369+.631*damp;
    }
    vol.write(float4(c,tr),id);
}
inline float3 reconstruct(float2 uv,float z,constant World&g){
    return viewRay(uv,g)*(g.aim.w/max(z,1e-7f));
}
inline float ssao(uint2 id,float2 uv,float z,depth2d<float> depth,constant World&g){
    if(z<.0000001||g.custom[4].x<=0)return 1;
    float3 pos=reconstruct(uv,z,g);
    float2 pixel=1./g.render.xy;
    float2 tx=float2(pixel.x,0),ty=float2(0,pixel.y);
    float3 right=reconstruct(uv+tx,depth.sample(nearS,uv+tx),g)-pos;
    float3 left=pos-reconstruct(uv-tx,depth.sample(nearS,uv-tx),g);
    float3 up=pos-reconstruct(uv+ty,depth.sample(nearS,uv+ty),g);
    float3 down=reconstruct(uv-ty,depth.sample(nearS,uv-ty),g)-pos;
    float3 nn=cross(dot(right,right)<dot(left,left)?right:left,dot(up,up)<dot(down,down)?up:down);
    float3 n=nn*rsqrt(max(dot(nn,nn),1.e-27f));
    float maxrad=min(g.custom[4].y,g.aim.w/z*.115);
    float radius=min(.041*g.render.x,.5*maxrad*z/g.aim.w/g.right.w*g.render.x);
    float rnd=fract(ign(float2(id))+g.offsets.z);
    float a=rnd*tau;
    float2 axis=float2(cos(a),sin(a));float occ=0.;
    for(int k=0;k<9;k++){
        float q=(float(k)+rnd)*.111111;
        float2 o=round(axis*(1.5f+sq(q)*radius))*pixel;
        float3 d=reconstruct(uv+o,depth.sample(nearS,uv+o),g)-pos;
        float d2=dot(d,d);
        float vis=saturate(1.-d2/sq(maxrad));
        occ+=saturate(dot(n,d)*rsqrt(max(d2,1e-18f))-.073)*vis;
        axis=float2(-.73737*axis.x-.67549*axis.y,.67549*axis.x-.73737*axis.y);
    }
    return exp(-g.custom[4].x*occ*.235);
}
kernel void accumulate(constant World&g[[buffer(0)]],ImageTex frame[[texture(0)]],depth2d<float> depth[[texture(1)]],ImageTex vol[[texture(2)]],texture2d<float,access::read_write> result[[texture(3)]],uint2 id[[thread_position_in_grid]]){
    if(id.x>=frame.get_width()||id.y>=frame.get_height())return;
    float2 uv=(float2(id)+.5)/g.render.xy;
    float4 raw=frame.read(id);
    float4 haze=float4(0,0,0,1);
    if(g.fog.x>0 && g.mode==0)haze=vol.sample(softS,uv);
    float z=depth.read(id);
    float ao=ssao(id,uv,z,depth,g);
    float3 c=raw.rgb*mix(ao,1.f,saturate(raw.a))*haze.a+haze.rgb;
    float blur=clamp((1.-g.lens.x*z/g.aim.w)*g.lens.y,-.047f,.047f);
    if(g.custom[14].w>0. && g.mode==0)c=windowWater(c,uv,z,g,frame,blur);
    float4 q=float4(clamp(c,0.f,220.f),blur);
    if(g.sample>0)q=mix(result.read(id),q,1.f/float(g.sample+1));
    result.write(q,id);
}
// Depth-aware spiral integration for residual circle of confusion. Actual ray samples
// are also taken across the aperture. The depth gate suppresses background leakage.
kernel void bokeh(constant World&g[[buffer(0)]],ImageTex source[[texture(0)]],OutTex out[[texture(1)]],uint2 id[[thread_position_in_grid]]){
    if(id.x>=out.get_width()||id.y>=out.get_height())return;
    float2 uv=(float2(id)+.5)/g.render.xy;
    float4 cent=source.read(id);
    float r=abs(cent.a)*g.render.x;
    float3 c=cent.rgb;
    if(r>1.1){
        float a=ign(float2(id))*tau;
        float2 step=float2(cos(a),sin(a));
        float den=1;
        int count=clamp(int(18.+r*1.38),18,76);
        for(int k=1;k<=count;k++){
            float l=r*sqrt(float(k)/float(count));
            float2 p=uv+step*l*float2(.91,1.1)/g.render.xy;
            float4 v=source.sample(softS,p);
            float w=smoothstep(l-1.7f,l+.4f,abs(v.a)*g.render.x);
            w*=smoothstep(-.007f,0.f,v.a*sign(cent.a));
            c+=v.rgb*w;den+=w;
            step=float2(-.73737*step.x-.67549*step.y,.67549*step.x-.73737*step.y);
        }
        c/=den;
    }
    out.write(float4(c,1.),id);
}
kernel void bright(constant World&g[[buffer(0)]],ImageTex source[[texture(0)]],OutTex out[[texture(1)]],uint2 id[[thread_position_in_grid]]){
    if(id.x>=out.get_width()||id.y>=out.get_height())return;
    float2 uv=(float2(id)+.5)/float2(out.get_width(),out.get_height());
    float3 c=source.sample(softS,uv).rgb*g.key.w;
    c*=.17f+.83f*smoothstep(.08f,g.bloom.z+1e-4f,peak(c));
    c=c/(1.+peak(c)*.037f);
    out.write(float4(c,1),id);
}
inline float3 pyramid(ImageTex tex,float2 p,float lod,float2 v){
    float2 a=v*float2(1,.35);
    float2 b=v*float2(.24,-1.);
    float3 c=.2*tex.sample(texS,p,level(lod)).rgb;
    c+=.2*tex.sample(texS,p+a,level(lod)).rgb;
    c+=.2*tex.sample(texS,p-a,level(lod)).rgb;
    c+=.2*tex.sample(texS,p+b,level(lod)).rgb;
    c+=.2*tex.sample(texS,p-b,level(lod)).rgb;
    return c;
}
inline float3 filmic(float3 y){
    // A gentle toe and logarithmic shoulder, with a wider gamut for the highlight rolloff.
    float3 q=float3(.80*y.x+.16*y.y+.04*y.z,.048*y.x+.90*y.y+.052*y.z,.026*y.x+.115*y.y+.859*y.z);
    float3 a=q*(q+.0245786f)-.000090537;
    float3 b=q*(.983729f*q+.4329510f)+.238081;
    float3 v=a/b;
    float3 c=float3(1.284*v.x-.217*v.y-.067*v.z,-.067*v.x+1.129*v.y-.062*v.z,-.032*v.x-.144*v.y+1.176*v.z);
    return max(c,0.f);
}
inline float3 eotf(float3 v){return select(1.055*pow(max(v,0.f),float3(1./2.4))-.055f,v*12.92f,v<.0031308);}
kernel void finish(constant World&g[[buffer(0)]],ImageTex source[[texture(0)]],ImageTex highlights[[texture(1)]],OutTex out[[texture(2)]],EnvTex captions[[texture(3)]],uint2 id[[thread_position_in_grid]]){
    if(id.x>=out.get_width()||id.y>=out.get_height())return;
    float2 uv=(float2(id)+.5)/g.render.xy;
    float2 coord=ndc(uv);
    float r2=dot(coord*float2(1,.78),coord*float2(1,.78));
    float2 st=uv+(uv-.5)*g.lens.w*(r2-1.61);
    float meniscus=g.custom[9].w;
    if(meniscus>.001){
        float y=coord.y;
        float rise=g.custom[9].x*4.4-2.2;
        float ripple=.081f*sin(11.6*coord.x+g.cam.w*4.7)+.024*sin(36.*coord.x+g.cam.w*15.);
        float h=(y+rise+ripple);
        float v=exp(-sq(h*2.91));
        st.y+=(.071*sin(9.*h)+.057)*v*meniscus;
        st.x+=meniscus*(.016f*sin(coord.y*17.+coord.x*12.+g.cam.w*26.)+.072*v*cos(7.*coord.x));
    }
    float2 shift=coord*max(.0f,r2-.3f)*g.film.z*.00033;
    float3 c=float3(source.sample(softS,st+shift).r,source.sample(softS,st).g,source.sample(softS,st-shift).b)*g.key.w;
    float3 bloom=0;
    float2 texel=2./g.render.xy;
    float2 p=st;
    float lod0=log2(max(.18,g.render.x/1920.));
    float2 tap=texel*float2(1.25,.82)*exp2(lod0);
    bloom+=.27*pyramid(highlights,p,.72+lod0,tap*1.52);
    bloom+=.22*pyramid(highlights,p,1.92+lod0,tap*3.47);
    bloom+=.19*pyramid(highlights,p,3.54+lod0,tap*9.2);
    bloom+=.17*pyramid(highlights,p,5.2+lod0,tap*24.);
    bloom+=.15*pyramid(highlights,p,6.8+lod0,tap*56.);
    float3 streak=0;
    if(g.bloom.y>.001f){
        for(int j=0;j<9;j++){
            float w=exp2(float(j)*.88f);
            float2 off=float2(w*.00072,0);
            float l=1.4+float(j)*.31+lod0;
            streak+=(highlights.sample(texS,p+off,level(l)).rgb+highlights.sample(texS,p-off,level(l)).rgb)*.05555;
        }
    }
    c+=bloom*g.bloom.x+streak*g.bloom.y*float3(.61,.88,1.19);
    c+=float3(1,.19,.043)*g.bloom.w*max(bloom.r-bloom.g,0.f);
    c*=g.grade.rgb*exp(-g.film.y*r2*r2);
    float3 color=filmic(c*g.film.x);
    color=mix(float3(luma(color)),color,g.grade.w);
    float3 outC=eotf(clamp(color,0.f,1.f));
    float gr=hash21((float2(id)+.41)*.193+fract(g.cam.w*.832)*135.42)-.5;
    gr+=hash21((float2(id)+.19)*.52+fract(g.cam.w*.391)*75.13)-.5;
    outC+=gr*g.film.w*(.34+.66*(1.-abs(luma(outC)-.49)*1.8));
    outC=outC*.989+.008;
    if(g.filter.y>0.001){
        float2 uv2=(uv-.5)*float2(1.,2.4/g.up.w)+.5;
        float4 glyph=captions.sample(texS,uv2,uint(g.filter.x+.1));
        outC=mix(outC,glyph.rgb,glyph.a*g.filter.y);
    }
    outC*=g.lens.z;
    out.write(float4(saturate(outC),1),id);
}
