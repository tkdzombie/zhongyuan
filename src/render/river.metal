// Travelling gravity waves, capillary normal field, locally timed rain impacts.
struct WOut { half4 col[[color(0)]];float depth[[depth(any)]];};
inline float waveHeight(float2 xz,float t,constant World& g){
    float2 q=xz+float2(2.3,15);
    float a=dot(q,float2(.42,.63))-t*2.725;
    float b=dot(q,float2(1.7,-.7))-t*4.247;
    float c=dot(q,float2(-2.3,3.1))-t*6.15;
    return (.071*sin(a)+.037*sin(b)+.011*sin(c))*g.water.y;
}
inline float2 rainWaves(float2 p,float t,float amount){
    float2 s=p*4.2f;float2 k=floor(s);float2 q=fract(s);
    float2 n=0;
    for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
        float2 o=float2(i,j);float2 h=hash22(k+o);
        float2 r=q-o-h;
        float rad=length(r)+.00001f;
        float f=fract(t*1.61+h.x*1.38+h.y);
        float a=rad-f*.84;
        float shape=sin(56.*a)*exp(-sq(a*11.2));
        if(h.x<amount)n+=.038*r/rad*shape*(1.-smoothstep(.03f,.76f,f));
    }
    return n;
}
fragment WOut riverFrag(BVert b[[stage_in]],constant World& g[[buffer(0)]],
    EnvTex albedo[[texture(0)]],EnvTex packed[[texture(1)]],EnvTex env[[texture(2)]],FieldTex field[[texture(3)]],ShadTex sh[[texture(4)]],
    ImageTex mirror[[texture(5)]],ImageTex ripples[[texture(6)]],ImageTex other[[texture(10)]],ShadTex realZ[[texture(11)]]){
    float3 ray=viewRay(b.uv,g);
    float3 eye=g.cam.xyz;float plane=g.water.x;
    float h=plane-eye.y;float t=g.cam.w*g.water.z;
    if(ray.y*h<.000001f)discard_fragment();
    float d=h/ray.y;
    float3 wp=eye+d*ray;
    float2 u=wp.xz;
    // A lacquer or polished stone plane uses the same reflected view as the river.
    // Slabs are cut into independent UV islands. Normal perturbations stay in object space.
    if(g.custom[5].z>.5f){
        uint tex=uint(g.custom[5].z+.01);
        float size=max(.001f,g.custom[5].w);
        float2 coord=u/size;
        if(tex==Plank||tex==Teak)coord*=float2(.75,.23);
        float2 cell=floor(coord);
        float2 st=fract(coord);float2 edge=abs(st-.5);
        float2 v=hash22(cell+.194);
        float2 uv=coord*.421+v*.361;
        float2 dx=dfdx(coord)*.421,dy=dfdy(coord)*.421;
        float3 base=albedo.sample(wrapS,uv,tex,gradient2d(dx,dy)).rgb;
        float4 props=packed.sample(wrapS,uv,tex,gradient2d(dx,dy));
        float fw=max(length(dx),length(dy))*.49+.00056;
        float seam=smoothstep(.496f-fw,.497f+fw,max(edge.x,edge.y));
        float2 nn=props.rg-.5f;
        float3 n=normalize(float3(nn.x*.237,1.,nn.y*.237));
        float3 V=normalize(-ray);
        float3 color=g.seaColor.rgb*(.47+.83*base)*(.817+.287*v.x);
        float variation=clouds(field,float3(coord*.054,.831));
        float rough=.184+.256*props.b+.234*variation;
        float3 f0=float3(.071,.058,.046);
        float light=shadow(wp,n,.00019,g,sh);
        float3 c=(g.dome.rgb*.727+g.key.rgb*light*saturate(dot(n,g.sun.xyz)))*color;
        for(uint l=0;l<g.nlight;l++){
            c+=lampFall(wp,n,V,color,f0,rough,0,g.lights[l]);
        }
        float fres=.06+.90*pow5(1.-saturate(dot(n,V)));
        float2 ripple=float2(dot(n,g.right.xyz),-dot(n,g.up.xyz));
        float2 correction=float2(g.right.y,-g.up.y);
        float2 image=b.uv+(ripple-correction)*g.ocean.x*.021;
        float mlod=clamp(.17+g.ocean.z+2.46*variation+1.36*props.b,0.f,7.f);
        float3 mir=mirror.sample(texS,image,level(mlod)).rgb;
        float ref=(.12+fres*.73)*g.ocean.y*(1.-.38*props.b);
        c+=mir*ref;
        c*=1.-.71*seam;
        if(g.mode==2)c=.56*mir+.033;
        c=air(c,wp,V,g);
        WOut out;out.col=half4(half3(clamp(c,0.f,180.f)),.34h);out.depth=g.aim.w/d;return out;
    }
    float height=waveHeight(u,t,g)*smoothstep(.008f,.19f,abs(ray.y));
    float planeD=d;
    for(int j=0;j<3;j++){
        d=planeD+height/ray.y;
        u=(eye+d*ray).xz;
        height=waveHeight(u,t,g)*smoothstep(.008f,.19f,abs(ray.y));
    }
    wp=eye+d*ray;
    if(d<g.aim.w)discard_fragment();
    float2 ruv=u*.048;
    float lod=log2(max(1.f,d*g.right.w*(1024.f/g.render.x)*.056f));
    float2 A=ripples.sample(noiseS,ruv+float2(.008,.012)*t,level(lod)).xy;
    float2 B=rot(ripples.sample(noiseS,rot(ruv,1.1)*2.4+float2(.015,-.02)*t,level(lod+1.)).xy,-1.1);
    float2 C=ripples.sample(noiseS,ruv*13.3-float2(.044,.032)*t,level(lod+.7)).xy;
    float2 D=ripples.sample(noiseS,ruv*47.8+float2(.119,-.106)*t,level(lod+1.0)).xy;
    float2 drift=1.15*A+.94*B+.59*C+.45*D;
    float2 slope=(float2(waveHeight(u+float2(.02,0),t,g)-waveHeight(u-float2(.02,0),t,g),waveHeight(u+float2(0,.02),t,g)-waveHeight(u-float2(0,.02),t,g))/.04);
    float2 bumps=slope*.69+drift*g.water.y;
    bumps+=g.water.y*(ripples.sample(noiseS,rot(ruv,1.08)*113.+t*.028,level(lod+.38)).xy)*.27;
    if(g.water.w>0 && d<45)bumps+=rainWaves(u,g.cam.w,g.water.w)*(1.-smoothstep(5.f,45.f,d));
    float foam=0.;
    if(g.custom[12].x>0.){
        float2 q=(u-g.custom[11].xy)/g.custom[12].x;
        float2 f=g.custom[11].zw;float2 across=float2(f.y,-f.x);
        float z=6.94-dot(q,f);
        float x=dot(q,across);
        if(z>0 && z<37.){
            float vel=g.custom[12].y;
            float n=clouds(field,float3(q*.09,t*.109));
            float edge=abs(x)-(.38+sqrt(z)*.577+.019*z);
            float e=edge+.17*n+.059*sin(t*4.+z*2.1);
            float a=smoothstep(0.f,1.32f,z)*exp(-.147*z);
            float b=cos(13.79*e-2.*t*vel)*exp(-abs(e)*2.18);
            foam=exp(-sq(e*6.4))*a*smoothstep(.27f,.691f,n+drift.x);
            float tilt=cos(6.11*e+.93*n-2.6*t)*exp(-.87*abs(e));
            bumps+=sign(x)*across*(b*.169+.171*tilt)*a;
            bumps+=drift*(a*exp(-1.28*abs(e)));
        }
    }
    if(g.custom[27].w>.0001){
        float2 delta=u-g.custom[27].xy;
        float rx=length(delta)+.001;
        float age=g.custom[27].z,k=g.custom[27].w;
        float a=atan2(delta.x,delta.y);
        float radius=7.+24.31*age+10.3*sqrt(age);
        float q=rx-radius+.931*cos(11.*a)+1.716*sin(7.*a);
        float layer=exp(-pow(abs(q)*.051,1.147))+exp(-sq((q+.27*radius)*.071))*.73;
        float mask=exp(-sq((rx-.41*radius)*1.417/max(9.f,radius)));
        float ridge=cos(q*.671+.37*sin(a*7.+t))*.21+sin(q*.31-age*2.471)*.33;
        bumps+=delta/rx*(k*(.57*layer+.13*mask)*ridge)+drift*(.527*k*layer);
        float wave=clouds(field,float3(delta*.031,t*.117));
        foam=max(foam,k*layer*smoothstep(.37f,.714f,wave+drift.y*.3)*.46);
    }
    if(g.custom[3].w>0){
        float2 v=u-g.custom[3].xy;
        float r=length(v)+.0001;
        float f=g.custom[3].z;
        float wave=r-.59*f;
        bumps+=v/r*(.11*g.custom[3].w*cos(wave*83.)*exp(-sq((wave)*9.5)))*smoothstep(0.f,.18f,f)*exp(-.52*f);
        bumps+=v/r*(.047*g.custom[3].w*sin(56.*r-11.*f)*exp(-r*6.));
    }
    float3 n=normalize(float3(-bumps.x,1.,-bumps.y));
    if(h>0)n=-n;
    float3 V=normalize(-ray);
    float3 reflectedDir=reflect(-V,n);
    float3 ref=reflect(-ray,float3(0,1,0));
    float2 spark=hash22(b.position.xy+g.sample*1.719)-.5;
    float fac=g.ocean.x;
    float2 dist=float2(dot(float3(bumps.x,0,bumps.y),g.right.xyz),-dot(float3(bumps.x,0,bumps.y),float3(g.aim.x,0,g.aim.z)));
    dist=float2(dist.x*(.028+.28*abs(ray.y)),dist.y*.76)*fac;
    dist=rot(dist,g.filter.w);
    float2 alt=ndc(float2(0.5,0.5)); alt.y=g.up.y*(g.custom[5].x-height)*g.up.w/max(.01f,d*g.right.w);
    float2 coords=b.uv+clamp(alt,float2(-.18),float2(.18))*.58+dist*.26+spark*float2(.0009,.0041)*g.water.y;
    float mlod=max(0.f,g.ocean.z+lod*.65f);
    float3 refl=mirror.sample(texS,coords,level(mlod)).rgb;
    refl+=mirror.sample(texS,coords+dist*.022,level(mlod+.49)).rgb;
    refl+=mirror.sample(texS,coords-dist*.018,level(mlod+.49)).rgb;
    refl*=.333333;
    float fres=.028+.92*pow5(1.-saturate(dot(n,V)));
    float3 c=mix(g.seaColor.rgb*(.62+.38*n.y),refl*g.ocean.y,min(1.f,fres*g.ocean.w+.18f));
    if(g.custom[17].x>0){
        float reveal=g.custom[17].x;
        float mask=clouds(field,float3(u*.034,t*.061));
        float detail=fognoise(field,float3(u*.183,t*.249));
        float r=distance(u,g.custom[17].zw);
        float edge=1.34*reveal-.164-r/(r+37.)+.247*(mask-.481)+.114*(detail-.5);
        float zreal=g.aim.w/max(.0000001f,realZ.sample(nearS,coords));
        float local=smoothstep(1.14f,3.27f,zreal-d);
        float veil=smoothstep(-.164f,.144f,edge)*local;
        float shell=saturate(1.-abs(edge)*8.4);
        float crest=exp(-sq(edge*38.))*(.39+mask);
        float ring=length(bumps);
        float2 rel=coords+shell*float2(.016*sin(71.*edge+detail),.036*cos(53.*edge))*mask;
        float3 ghost=other.sample(texS,rel,level(mlod+.417*shell)).rgb;
        ghost=mix(ghost,g.haze.rgb,.041+.173*mask);
        c=mix(c,ghost*g.ocean.y*(.613+g.custom[17].y*mask),veil);
        c+=float3(.117,.373,.573)*(1.6*ring*ring*veil+shell*shell*.213);
        c+=float3(.84,.363,.171)*crest*crest*(.43+.73*mask);
    }
    float3 sunH=normalize(g.sun.xyz+V);
    float a=shadow(wp,n,.00025,g,sh);
    float glint=pow(saturate(dot(n,sunH)),1024.f);
    c+=g.key.rgb*glint*(4.-g.custom[17].x*3.096)*a;
    for(uint l=0;l<g.nlight;l++){
        Lamp ll=g.lights[l];
        float3 dl=ll.pos.xyz-wp;
        float ds=length(dl),mnl=dot(n,dl)/ds;
        float rough=.072+.21*g.water.y;
        float3 H=normalize(dl/ds+V);
        float gr=pow(saturate(dot(H,n)),clamp(2./sq(rough),4.f,1068.f));
        float y=abs(H.y);
        float k=1.-smoothstep(ll.rgb.w*.61,ll.rgb.w,ds);
        c+=ll.rgb.rgb*(.014f*max(0.f,mnl)+gr*2.4+.15*pow(y,32.f))*k/(sq(ds)+sq(ll.pos.w));
    }
    c=mix(c,float3(.141,.397,.463),foam*.76);
    if(g.custom[27].w>.0001){
        // The light keeps travelling two beats after the last crest.
        float2 delta=u-g.custom[27].xy;
        float radius=length(delta);
        float age=g.custom[27].z,k=g.custom[27].w;
        float r=7.+24.31*age+10.3*sqrt(age);
        float theta=atan2(delta.y,delta.x);
        float f=clouds(field,float3(u*.047+drift*.091,t*.07));
        float v=sin(.287*radius-2.3*t+f*21.+2.37*drift.x+2.*theta);
        float arc=exp(-sq((radius-r+sin(9.*theta)*2.74+4.13*(f-.51))*.183));
        float ray=pow(saturate(.471+.57*v),6.731)*(.41+.536*f);
        float wash=1.-smoothstep(r*.61,r+7.,radius+f*3.71);
        float3 gold=mix(float3(1.,.143,.017),float3(1.,.731,.117),saturate(1.71*f-.37));
        c+=k*gold*((.089+ray*.77)*wash+arc*(.31+f*.57)+.23*foam);
    }
    float trans=exp(-d*g.haze.w*.32);
    c=mix(g.haze.xyz*.66,c,trans);
    if(h>0 && g.custom[9].x>.001){
        float mist=clouds(field,float3(u*.038+drift*.043,t*.021));
        float3 v=normalize(ray);
        float3 transmitted=refract(v,n,1.331);
        float3 pass=skyCol(dot(transmitted,transmitted)>.4f?transmitted:v,g,env,field,3.f);
        float c1=pow(saturate(dot(v,g.sun.xyz)+.113*drift.y),19.f);
        float l=pow(saturate(1.-abs(mist-.5)*8.6),3.f);
        float3 sur=pass*(.63+mist*.856)+(.021+l*.77)*float3(.26,.68,.88)+c1*float3(.41,1.,1.28);
        c=mix(c,sur,g.custom[9].x*(.34+.66*smoothstep(.086f,.72f,v.y)));
    }
    if(g.mode==2)c=.68*refl+.023+.032*saturate(dot(n,normalize(float3(-.51,.12,.49))));
    WOut out;out.col=half4(half3(clamp(c,0.f,200.f)),.56h);out.depth=g.aim.w/d;return out;
}
struct MVOut {
    float4 pos[[position]];
    float2 st;
    float4 col;
    float2 info[[flat]];
    float y;
};
vertex MVOut moteVert(uint vid[[vertex_id]],uint iid[[instance_id]],constant World& g[[buffer(0)]],device const Mote* mot[[buffer(1)]]){
    Mote a=mot[iid];
    int type=int(a.vector.w+.2);
    float2 q=float2(vid&1,vid>>1)*2.-1.;
    float3 v=a.pos.xyz-g.cam.xyz;
    float z=dot(v,g.aim.xyz);
    float r=a.pos.w;
    float px=max(.0000001f,z*g.right.w*2.f/g.render.x);
    float atten=min(1.f,r/(px*.79f));
    float rs=max(r,px*.79f);
    float3 side=g.right.xyz*rs;
    float3 along=g.up.xyz*rs;
    if(type==2||type==3||type==6||type==7){
        along=a.vector.xyz*.5;
        side=normalize(cross(v,along))*rs;
    }
    float3 pt=a.pos.xyz+side*q.x+along*q.y;
    MVOut o;
    o.pos=project(pt,g);
    o.st=q;
    o.y=(pt.y-g.water.x-g.custom[5].x)/max(.001f,rs);
    o.info=float2(a.vector.w,float(iid));
    float air=exp(-length(v)*g.haze.w*.79f);
    o.col=float4(a.color.rgb,a.color.a*atten*air);
    return o;
}
fragment half4 moteFrag(MVOut i[[stage_in]],constant World&g[[buffer(0)]],FieldTex field[[texture(3)]]){
    int k=int(i.info.x+.1);float2 st=i.st;float r=dot(st,st);
    float a=i.col.a; float3 color=i.col.rgb;
    float cover=0.f;
    if(k==0){a*=exp(-r*4.)*(1.-smoothstep(.68f,1.f,r));}
    else if(k==1){a*=(exp(-r*68.)*.82+.18*exp(-r*6.))*(1.-smoothstep(.6f,1.f,r));}
    else if(k==2||k==3){a*=exp(-sq(st.x)*5.)*(1.-smoothstep(.3f,1.f,abs(st.y)))*(k==2?.52+.4*st.y:1.);}
    else if(k==4 || k==5){
        float h=i.info.y*.1119;
        float f=clouds(field,float3(st*.115+float2(.028*g.cam.w+h,h),h+.018*g.cam.w));
        a*=smoothstep(.14f,.72f,f)*sq(saturate(1.-r));
        cover=k==4?1.:.34;
    } else if(k==6){
        a*=exp(-sq(st.x)*2.8)*(.5-.5*st.y)*(1.-smoothstep(.25f,1.f,abs(st.y)));
    } else if(k==7){
        a*=1.-smoothstep(.12f,1.f,abs(st.x));a*=1.-smoothstep(.71f,1.f,abs(st.y));
    } else if(k==8){a*=1.-smoothstep(.6f,1.f,r);cover=1.;}
    if(g.custom[5].y>0 && k<2)a*=smoothstep(-.015f,.42f,i.y);
    if(a<.0001 || g.mode>0)discard_fragment();
    return half4(half3(color*a),half(cover*saturate(a)));
}
