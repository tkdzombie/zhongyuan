// Linear light rendering. Reverse depth and infinite far plane.
constant float pi=3.14159265359, tau=6.28318530718;
constexpr sampler wrapS(coord::normalized,address::repeat,filter::linear,mip_filter::linear,max_anisotropy(4));
constexpr sampler texS(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
constexpr sampler softS(coord::normalized,address::clamp_to_edge,filter::linear);
constexpr sampler noiseS(coord::normalized,address::repeat,filter::linear,mip_filter::linear);
constexpr sampler nearS(coord::normalized,address::clamp_to_edge,filter::nearest);
constexpr sampler shadeS(coord::normalized,address::clamp_to_edge,filter::linear,compare_func::greater_equal);
#define EnvTex texture2d_array<float>
#define ImageTex texture2d<float>
#define FieldTex texture3d<float>
#define ShadTex depth2d<float>
typedef float3 f3;
inline float sq(float x){return x*x;}
inline float cube(float x){return x*x*x;}
inline float pow5(float x){float t=x*x;return t*t*x;}
inline float luma(float3 c){return dot(c,float3(.2126,.7152,.0722));}
inline float peak(float3 a){return max(a.x,max(a.y,a.z));}
inline float hash(float p){p=fract(p*.1031);p*=p+33.33;return fract(p*(p+p));}
inline float hash21(float2 p){float3 k=fract(p.xyx*float3(.1031,.1030,.0973));k+=dot(k,k.yzx+33.33);return fract((k.x+k.y)*k.z);}
inline float2 hash22(float2 p){float3 k=fract(p.xyx*float3(.1031,.1030,.0973));k+=dot(k,k.yzx+33.33);return fract((k.xx+k.yz)*k.zy);}
inline float3 hash33(float3 p){float3 k=fract(p*float3(.1031,.1030,.0973));k+=dot(k,k.yxz+33.33);return fract((k.xxy+k.yxx)*k.zyx);}
inline float ign(float2 p){return fract(52.982f*fract(.06711056f*p.x+.00583715f*p.y));}
inline float2 rot(float2 p,float a){float s=sin(a),c=cos(a);return float2(p.x*c-p.y*s,p.x*s+p.y*c);}
inline float fognoise(FieldTex field,float3 p,float lod=0){
    return field.sample(noiseS,p,level(lod)).r;
}
inline float clouds(FieldTex field,float3 p){
    float3 a=field.sample(noiseS,p,level(0)).rgb;
    return a.r*.59+a.g*.28+a.b*.13;
}
inline float2 ndc(float2 uv){return uv*float2(2,-2)+float2(-1,1);}
inline float2 screen(float2 xy){return xy*float2(.5,-.5)+.5;}
inline float3 viewRay(float2 uv,constant World &g){
    float2 s=(ndc(uv)-g.offsets.xy)*g.right.w;
    return g.aim.xyz+s.x*g.right.xyz+(s.y/g.up.w)*g.up.xyz;
}
inline float4 project(float3 p,constant World &g){
    float3 d=p-g.cam.xyz;
    float z=dot(g.aim.xyz,d);
    return float4(float2(dot(d,g.right.xyz),dot(d,g.up.xyz)*g.up.w)/g.right.w+g.offsets.xy*z,g.aim.w,z);
}
inline float3 lightProj(float3 p,constant World &g){
    float3 x=p-g.shC.xyz;
    return float3(dot(x,g.shX.xyz),dot(x,g.shY.xyz),.5+dot(x,g.shZ.xyz));
}
inline float shadow(float3 p,float3 n,float bias,constant World &g,ShadTex sh){
    float3 pt=lightProj(p+n*g.shC.w*bias,g);
    float fade=1.-smoothstep(.90f,1.f,max(abs(pt.x),abs(pt.y)));
    if(fade<=0 || pt.z<0||pt.z>1) return 1;
    float2 uv=screen(pt.xy);
    float z=pt.z+.00010;
    float d=1./float(sh.get_width());
    float s=0;
    float2 off=rot(float2(1.12,0),g.offsets.z*6.283185);
    for(int i=0;i<4;++i){
        s+=sh.sample_compare(shadeS,uv+off*d,z);
        off=float2(-off.y,off.x);
    }
    return mix(1.f,.25f*s,fade);
}
inline float3 skyCol(float3 dir,constant World &g, EnvTex env,FieldTex field,float lod=0){
    float a=atan2(dir.x,-dir.z);
    float h=asin(clamp(dir.y,-.99999f,.99999f));
    float k=saturate(h*1.26f);
    float3 sky=mix(g.horizon.rgb,g.zenith.rgb,1.-sq(1.-k));
    float3 c=sky;
    if(g.env.x>0){
        float x=fract((a-g.env.y)/tau+.5)-.5;
        float u=x*tau/g.env.z+.5;
        float sy=g.sky.x-h/g.sky.y;
        float2 uv=float2(1.-abs(fract(u*.5)*2.-1.),sy);
        float3 tex=env.sample(texS,uv,uint(g.env.x+.01),level(lod)).rgb;
        tex*=1+max(peak(tex)-.29f,0.f)*g.sky.w;
        float a0=smoothstep(-.24f,.065f,sy)*(1.-smoothstep(1.f,1.45f,sy));
        c=mix(sky,tex*g.env.w,a0*g.sky.z);
    }
    if(g.custom[0].w>0){
        float d=distance(dir,g.custom[0].xyz)/g.custom[0].w;
        float spot=1.-smoothstep(.981f,1.015f,d);
        float shade=1.;
        if(d<1.1){
            float3 q=(dir-g.custom[0].xyz)/g.custom[0].w;
            float3 sph=q+g.custom[0].xyz*sqrt(saturate(1.-d*d));
            float3 rt=normalize(cross(g.custom[0].xyz,float3(0,1,0)));
            float3 up=cross(rt,g.custom[0].xyz);
            float2 cr=rot(float2(dot(q,rt),dot(q,up)),.186);
            float2 tuv=float2(.5+atan2(cr.x,sqrt(saturate(1.-dot(cr,cr)))+.0003)/tau,.5-asin(clamp(cr.y,-.999f,.999f))/pi);
            float a=env.sample(texS,tuv,uint(Lunar),level(lod)).g;
            shade=.079f+1.768*pow(max(a,0.f),1.43)+.064*clouds(field,sph*.41);
        }
        if(g.custom[10].x>0.){
            float3 q=(dir-g.custom[0].xyz)/g.custom[0].w;
            float3 x=normalize(cross(g.custom[0].xyz,float3(0,1,0)));
            float3 up=cross(x,g.custom[0].xyz);
            float2 v=float2(dot(q,x),dot(q,up));
            float a=atan2(v.y,v.x);
            float occ=length(v+float2(g.custom[10].y,g.custom[10].y*.457));
            float f=clouds(field,float3(.2*v,.011*g.cam.w));
            float e=(.116+.937*smoothstep(.809f,1.011f,occ+.039*f))*(.04+shade*.982);
            float corona=exp(-abs(d-1.)*(5.49+7.*f));
            float w=clouds(field,float3(v*.26+.031*f,g.cam.w*.004));
            float glow=exp(-max(0.f,d-1.)*1.183)*(.261+.581*w);
            float narrow=exp(-abs(d-.991)*143.);
            c=mix(c,float3(.034,.007,.012)+g.custom[1].rgb*float3(1,.42,.23)*e,spot);
            c+=g.custom[1].rgb*(1.863*narrow+.297*corona+.214*glow*(1.-.92*spot));
            c+=g.custom[1].rgb*(.069*exp(-.41*d)*(.43+.571*shade));
        }else c+=g.custom[1].rgb*(spot*shade+g.custom[1].w*(.44*exp(-.62*d)+.12*exp(-.14*d)));
    }
    c+=g.storm.x*(.22+3.8*pow(saturate(dot(g.sun.xyz,dir)),18.f))*g.key.xyz;
    if(g.custom[2].x>0){
        float2 plane=dir.xz/(max(.04f,dir.y+.18f));
        float3 p=float3(plane*.089+g.cam.xz*.0002,.051)+g.cam.w*float3(.0015,0,.0002);
        float f=clouds(field,p);
        float n=clouds(field,p*2.32+.37);
        float density=smoothstep(.31f,.78f,f*.67f+n*.33f);
        float rim=smoothstep(.43f,.64f,clouds(field,p+.019f))-density;
        float3 cumulus=(.34+1.1*rim)*sky+g.horizon.rgb*(.24+1.75*rim)*pow(saturate(dot(g.sun.xyz,dir)),6.f);
        c=mix(c,max(cumulus,0.f),density*smoothstep(-.08f,.24f,dir.y)*g.custom[2].x);
    }
    if(g.custom[29].w>0.f){
        // Blue-hour air changes to apricot through a ragged, layered deck of
        // cloud. The atmosphere uses the real key direction, including on
        // reflected and deflected rays.
        float3 solar=g.sun.xyz;
        float mu=saturate(dot(dir,solar));
        float radius=g.custom[29].z;
        float r=length(dir-solar)/radius;
        float2 proj=dir.xz/max(.126f,.251+dir.y);
        float3 u=float3(proj*.176,.31+.00087*g.cam.w)+g.cam.xyz*.00011;
        float b=clouds(field,u);
        float high=clouds(field,u*3.13+.099*b);
        float edge=clouds(field,u*9.72+.048*b);
        float cover=.54*b+.277*high+.119*edge+.063*fognoise(field,u*17.36);
        float mist=exp(-max(.0f,dir.y)*3.47);
        float cloud=smoothstep(.362f,.691f,cover);
        float bevel=smoothstep(.331f,.563f,cover)-smoothstep(.511f,.612f,cover);
        float3 aerosol=mix(float3(1.23,.487,.211),float3(.061,.207,.451),1.-mist);
        float3 under=mix(float3(.17,.203,.28),float3(.471,.277,.231),mist);
        float3 warm=float3(1.,.49,.19);
        float lob=pow(mu,12.f);
        float3 color=mix(aerosol,under*1.31,cloud);
        color+=warm*(1.23*lob+.31)*bevel*(.811+.419*edge);
        color+=warm*lob*(.19+.59*exp(-r*.227));
        float disc=1.-smoothstep(.954f,1.011f,r);
        float shine=8.71*disc+1.431*exp(-.457*r)+.371*exp(-.117*r);
        color+=float3(1.,.631,.316)*shine*(.133+.867*(1.-cloud));
        float layer=smoothstep(-.127f,.213f,dir.y);
        float3 alight=mix(c*.591+color*.291,color,layer);
        c=mix(c,alight,g.custom[29].w);
    }
    return max(c,0.f);
}
inline float3 air(float3 c,float3 p,float3 view,constant World& g){
    float d=length(g.cam.xyz-p);
    float a=exp(-g.haze.w*d);
    float rim=pow(saturate(dot(-view,g.sun.xyz)),8.f);
    float3 f=g.haze.rgb*(1.+rim*.56f)+g.key.rgb*rim*.035;
    return c*a+f*(1.-a);
}
struct BVert {float4 position[[position]];float2 uv;};
vertex BVert backVert(uint vid[[vertex_id]]){
    BVert o; o.uv=float2((vid<<1)&2,vid&2);o.position=float4(ndc(o.uv),0,1); return o;
}
fragment half4 backFrag(BVert v[[stage_in]],constant World& g[[buffer(0)]],EnvTex env[[texture(2)]],FieldTex field[[texture(3)]]){
    if(g.mode>0)return half4(half3(.035+.064*v.uv.y),0.h);
    return half4(half3(skyCol(normalize(viewRay(v.uv,g)),g,env,field)),0.h);
}
struct VOut {
    float4 pos[[position]];
    float3 p;
    float3 n;
    float3 model;
    float2 uv;
    float4 base[[flat]];
    float4 mat[[flat]];
    float4 detail[[flat]];
    float4 info[[flat]];
};
// The ring arriving from the point of immersion has a raised leading lip.
// It peels over and breaks as the crown comes down. Subsequent waves run
// more slowly and have a shorter pitch.
inline float3 deluge(float2 uv,float4 params,float4 impact){
    float t=impact.z;
    float tier=params.x;
    float phi=tau*uv.x;
    float start=.11*tier;
    float dt=max(.0f,t-start);
    float f=dt*(.876+.124*cos(5.*phi+1.21)+.116*sin(3.*phi+1.371));
    float r=(7.+24.31*dt+10.3*sqrt(dt))*(1.-.17*tier);
    float v=(uv.y-.5)*2.;
    float spread=min(.713*r,(19.3+2.716*dt))*(1.-.11*tier);
    float a=sin(11.*phi+dt*1.07)+.66*sin(37.*phi-3.71*dt)+.31*cos(73.*phi+2.71*dt)+.167*sin(171.*phi-6.73*dt);
    float b=sin(19.*phi+v*6.11-1.36*t)+.6*cos(79.*phi-3.3*v+5.17*t)+.34*cos(131.*phi+14.1*v+1.71*t);
    float c=.131*sin(7.*phi+.71*t)-.091*cos(9.*phi-.71*t);
    float h=(16.1+4.31*tier)*smoothstep(0.f,.41f,dt)*exp(-.267*dt)*(1.-.339*tier);
    float z=v+.031*a+.027*c+.017*b;
    float rlip=exp(-sq((z-.011)*3.71));
    float swell=exp(-sq(z*1.967));
    float crest=exp(-sq((z-.013)*8.61));
    float height=h*(.31*swell+.53*rlip+.23*crest);
    height+=h*(.153*a*rlip+.061*b*swell+.31*c+.037*cos(v*31.+dt*5.17+13.*phi))*swell;
    height+=h*.251*max(0.f,.29*b+.63*a-.379)*crest;
    height*=1.17+.36*sin(phi*4.+f+4.3*cos(phi*3.));
    height*=1.-smoothstep(154.f,213.f,abs(r*sin(phi)));
    float dh=(.61*rlip+.47*crest)*h*(.761+.134*sin(dt*3.1+4.*phi));
    float radial=r+spread*z+dh+c*7.37+a*.51+b*.27;
    return float3(impact.x+sin(phi)*radial,max(-1.13f,height-.39f),impact.y+cos(phi)*radial);
}
inline void deform(thread float3& p,thread float3& n,float3 x,float2 uv,constant World& g,device const Object& ob){
    float t=g.cam.w;
    int anim=int(ob.bz.w+.01);
    float seed=ob.by.w;
    if(anim==1){
        float u=saturate(uv.y);
        p+=ob.bz.xyz*((.15*sin(uv.x*10+u*6-t*2.4+seed)+.055*sin(u*14+uv.x*24-t*5+seed)+.2*sin(u*5-t*1.7))*u);
        n+=normalize(ob.bx.xyz)*(.65*cos(uv.x*10.+u*6-t*2.4+seed)+.43*cos(u*14+uv.x*24-t*5+seed))*u;
    } else if(anim==2){
        float q=1.-uv.y;
        float a=dot(p.xz,float2(.71,.34))*.5-t*1.79+seed;
        float d=.5*sin(a)+.26*sin(a*1.73-p.z*1.7)+.24*sin(a*4+p.x*2.);
        p+=g.wind.xyz*(d+.8)*q*q*ob.data.w;
        n.xz+=q*d*.26;
    } else if(anim==3){
        float q=saturate(.5+x.y);
        p+=ob.bx.xyz*(.33*sin(t*11.3+seed)+.057*sin(t*31.1))*q*q;
        p+=ob.by.xyz*.115*q*sin(t*14.2+seed);
    } else if(anim==4){
        p+=g.wind.xyz*(.033*sin(t*2.8+seed+6*p.y)+.022*sin(t*5+p.z))*uv.y;
    } else if(anim==5){
        float sway=sin(p.z*.11-t*1.21)+.29*sin(p.x*.42+p.z*.26-t*2.07);
        p.y+=ob.data.w*sway;
    } else if(anim==7 || anim==8){
        // Normalised length from the binding, then a travelling wave with a delayed free end.
        float q=anim==7?uv.y:uv.x;
        float u=anim==7?uv.x:uv.y;float l=ob.data.y;
        float theta=seed+q*7.84-t*l+.4*sin(q*6.3-t*1.37*l);
        float small=q*23.-t*l*2.3+seed*.3;
        float fold=.64*sin(u*12.+q*3.-seed*.14)+.36*sin(u*25.-q*8.+t*2.6);
        float z=(.326*sin(theta)+.089*sin(small)+.095*fold);
        p+=ob.bz.xyz*z*pow(q,.92f)*ob.data.x;
        if(anim==7){
            p+=ob.bx.xyz*q*q*(.27f*sin(q*4.-t*l*.72+seed)+ob.data.z);
            p+=ob.by.xyz*q*q*(.061+.046*sin(theta+1.7)+.021*fold);
        }else{
            p+=ob.by.xyz*q*(.61*sin(theta+.74)+.19*sin(small+.84));
            p+=ob.bx.xyz*q*(.033+.029*sin(theta*.43));
        }
        n+=q*normalize(ob.bx.xyz)*(.737*cos(u*12.+q*3.-seed*.14)+.37*cos(small-u*4.));
        n+=q*normalize(ob.by.xyz)*(.456*cos(theta)+.18*cos(small));
    } else if(anim==24){
        p=deluge(uv,ob.data,g.custom[27]);
        float2 a=float2(.00033,0.);
        float3 tangent=deluge(uv+a,ob.data,g.custom[27])-p;
        float3 normal=deluge(uv+a.yx,ob.data,g.custom[27])-p;
        n=normalize(cross(normal,tangent));
    } else if(anim==23){
        // Bamboo springs, silk ribbons, woollen tassels. Attachment velocities
        // are taken from the body; small waves travel towards the free tips.
        float q=saturate(1.f-uv.y);
        float a=q*(.31+.69*q);
        float wave=ob.data.w;
        float b=seed+q*6.937-t*(5.91+.79*sin(seed));
        float h=sin(b)+.21*sin(2.3*b+seed)+.09*cos(4.73*b);
        float j=cos(b*1.31+seed*.746)+.441*cos(1.746*b+1.51);
        p+=wave*a*(ob.bx.xyz*h*.49+ob.by.xyz*j*.67+ob.bz.xyz*(.31*sin(b+.11*seed)+.137*j));
        n=normalize(n+wave*a*(.33*cos(b)*normalize(ob.bx.xyz)+.43*sin(1.1*b)*normalize(ob.by.xyz)));
    } else if(anim==22){
        // A small-scale roll and a long travelling wave over the helical sheet.
        float a=x.y*.334-seed*9.43+ob.data.x;
        float f=sin(a)*.374+.291*sin(x.y*.739-seed*24.31+x.x*.16+x.z*.13)+.124*sin(x.x*.73+a*2.);
        float2 q=normalize(x.xz+.0001);
        p+=ob.bx.xyz*(q.x*f)+ob.bz.xyz*(q.y*f);
        p+=ob.by.xyz*.294*sin(a+uv.x*15.41);
        n.y+=.137*f;
    } else if(anim==21){
        float s=ob.data.w;
        float k=saturate(x.y);
        float angle=.767*p.x+.341*p.z-3.86*s;
        float u=sin(p.z*.343+p.x*.291-1.39*s);
        float v=sin(p.x*1.77-p.z*.641-3.143*s+.67*u);
        float w=cos(angle+.537*u)+v*.47+u*.31;
        float target=.13+.091*w+.023*cos(4.661*p.x+1.776*p.z-6.911*s);
        float y=ob.data.y;
        float h=.39*sin(.17*p.x+.11*p.z)+.221*sin(.123*p.z-.34*p.x)+.053*sin(.47*p.z+.91*p.x);
        float x0=ob.origin.x,z0=ob.origin.z;
        float center=.39*sin(.17*x0+.11*z0)+.221*sin(.123*z0-.34*x0)+.053*sin(.47*z0+.91*x0);
        p+=float3(target*k*k,y*(h-center)-.041*k*w,.037*u*k*k);
        n.x+=target*k*.76;
    } else if(anim==20){
        float u=uv.x,v=uv.y;
        float t=ob.data.y;
        float gust=ob.data.x;
        float phase=u*12.71-t*(1.416+gust*.781)+seed;
        float a=sin(phase);
        float b=cos(u*21.-t*2.7+v*.271-seed*.71);
        float wave=.836*a+.24*b;
        float amp=smoothstep(0.f,.224f,u)*(.214+.749*u);
        float warp=.716*cos(phase+1.13)+.384*sin(u*17.-t*1.983+seed*.857+v*.611);
        p+=ob.by.xyz*amp*(wave*(.613+.493*gust)+gust*.841+v*.037*sin(phase*2.266));
        p+=ob.bz.xyz*amp*(warp*(.616+.397*gust)+gust*.233);
        p+=ob.bx.xyz*amp*(.19*cos(u*5.81-t*1.41+seed*.682)+.114*wave+.487*gust);
        n+=normalize(ob.bx.xyz)*amp*(wave*.316-.816*cos(phase));
        n+=normalize(ob.bz.xyz)*amp*(warp*.517+.236*sin(v*14.61+phase));
    } else if(anim==19){
        float lift=smoothstep(.247f,1.473f,x.z);
        p+=ob.by.xyz*lift*seed;
        n.z-=seed*.41*n.y*lift*(1.-lift);
    } else if(anim==14){
        p+=ob.bx.xyz*.0087*sq(1.-uv.y)*sin(2.461*t+42*x.y+61.7*x.z);
        p+=ob.by.xyz*.0027*sq(1.-uv.y)*sin(1.89*t+38.1*x.x);
    } else if(anim==13){
        float q=saturate(-x.y*.57f);
        float pulse=sin(t*1.221+seed+.18*x.x);
        float gust=.67+.33*sin(t*2.171+seed);
        float amp=q*(.36+.61*smoothstep(.66f,1.f,q));
        float lift=.63*sin(12*x.x-1.61*t-4*q)+.37*sin(.97*t-11*q+7*x.x);
        p+=ob.bz.xyz*(pulse+.33*lift+.36)*amp*.214*gust;
        p+=ob.bx.xyz*amp*(lift*.047+.093*pulse)*gust;
        p+=ob.by.xyz*.121*amp*amp*sq(pulse+.41*lift)*gust;
        n+=normalize(ob.bz.xyz)*amp*(.16*lift);
    } else if(anim==12){
        float q=saturate(ob.data.x);
        float v=saturate(uv.x);float u=uv.y;
        float bend=sin(q*pi);
        float h=.31*sin(pi*v)*sin(q*4.9-v*1.78+u*.627);
        float back=.117*sin(v*4.81+q*7.73+seed*.02)*v*v;
        p+=ob.by.xyz*bend*(h+back+.137*(u-.5)*v);
        p+=ob.bz.xyz*v*v*bend*.074*sin(3.21*u+seed*.11+q*7.73);
        n+=normalize(ob.bx.xyz)*bend*(.67*v*cos(pi*v)+.147*cos(5.2*q-2.*u));
    } else if(anim==11){
        float k=saturate(uv.y);
        float freq=1.3*sin(seed*.81)+1.7;
        p+=ob.bx.xyz*((.013*sin(6.*k-t*freq+seed)+.013*sin(5.*x.x+3.*t)+.032)*k*k);
        p-=ob.bz.xyz*((.029*sin(4.*k+x.y*3.4-t*1.7+seed)+.034)*k*k);
    } else if(anim==10){
        float amount=ob.data.w;float d=saturate(1.f-x.y);
        float q=cos(seed+.78*d);
        float adv=.219*q*tanh(x.x*12.f)*amount;
        float roll=sin(x.x*36.f+3.73*x.y-t*3.9+seed*.01);
        p+=ob.bz.xyz*d*(adv+.016*roll-.048*amount);
        p+=ob.by.xyz*d*(.029*abs(q)*amount-.017*sin(x.x*17.f+t*2.8));
        p+=ob.bx.xyz*d*d*(.034*sin(t*3.3+d*2.f+p.z*3.f));
        n+=normalize(ob.bx.xyz)*d*(.224*roll-.19*q*amount);
    } else if(anim==6){
        float amp=saturate(1.-uv.y);
        p+=ob.by.xyz*amp*(.37*sin(t*1.1+seed)+.17*sin(uv.x*12.-t*3.+seed));
    }
}
inline float3 toWorld(float3 p,device const Object& ob){
    return ob.bx.xyz*p.x+ob.by.xyz*p.y+ob.bz.xyz*p.z+ob.origin.xyz;
}
inline float4 projectCone(float3 p,constant Cone& h){
    float3 d=p-h.pos.xyz;
    return float4(dot(d,h.axisX.xyz),dot(d,h.axisY.xyz),h.axisX.w,dot(d,h.axisZ.xyz));
}
inline float attenuation(float3 p,float3 n,constant Cone& h,ShadTex tex){
    float4 k=projectCone(p,h);
    if(k.w<h.axisX.w)return 1.f;
    float3 q=k.xyz/k.w;
    if(max(abs(q.x),abs(q.y))>1.f)return 1.f;
    float scale=1./float(tex.get_width());
    float3 dir=normalize(h.pos.xyz-p);
    float bias=scale*(.11+.51*(1-saturate(dot(n,dir))));
    k=projectCone(p+n*bias*k.w,h);
    q=k.xyz/k.w;
    float test=tex.sample_compare(shadeS,screen(q.xy),q.z*(1.+.13*scale));
    float fade=1.-smoothstep(.73f,.986f,max(abs(q.x),abs(q.y)));
    return 1.-(1.-test)*fade*h.axisZ.w;
}
vertex float4 shadowVert(uint vid[[vertex_id]],uint iid[[instance_id]],constant World& g[[buffer(0)]],
                         device const Vtx* verts[[buffer(1)]],device const Object* ins[[buffer(2)]]){
    Vtx v=verts[vid];device const Object& ob=ins[iid];
    if(ob.origin.w>199.9f&&!(ob.origin.w>=299.9f&&ob.origin.w<399.9f))return float4(4,4,4,1);
    float3 p=toWorld(v.pos.xyz,ob),n=v.normal.xyz;
    if(ob.bz.w>0)deform(p,n,v.pos.xyz,float2(v.pos.w,v.normal.w),g,ob);
    if(int(ob.origin.w+.01f)==Surge && v.pos.y>ob.data.w)return float4(0,0,-1,1);
    if(int(ob.origin.w+.01f)==Radicle&&v.normal.w>ob.data.x)return float4(0,0,-1,1);
    if(g.pass>1)return projectCone(p,g.practical[g.pass-2]);
    return float4(lightProj(p,g),1.);
}
vertex VOut mainVert(uint vid[[vertex_id]],uint iid[[instance_id]],constant World& g[[buffer(0)]],
                      device const Vtx* verts[[buffer(1)]],device const Object* ins[[buffer(2)]]){
    Vtx v=verts[vid];device const Object& ob=ins[iid];
    float3 p=toWorld(v.pos.xyz,ob);
    float3 x=ob.bx.xyz,y=ob.by.xyz,z=ob.bz.xyz;
    float3 n=normalize(x*(v.normal.x/max(dot(x,x),1e-12f))+y*(v.normal.y/max(dot(y,y),1e-12f))+z*(v.normal.z/max(dot(z,z),1e-12f)));
    float2 uv=float2(v.pos.w,v.normal.w);
    if(ob.bz.w>0)deform(p,n,v.pos.xyz,uv,g,ob);
    VOut o;
    o.pos=project(p,g);o.p=p;o.n=n;o.model=v.pos.xyz;o.uv=uv*ob.tile.xy+ob.tile.zw;o.base=ob.tint;o.mat=ob.param;o.detail=ob.data;
    if(int(ob.origin.w+.01)%100==Complexion)o.uv=v.pos.xy*1000.f;
    float channel=ob.origin.w;
    // 200 is visible from the reflected river, 300 is seen above the surface,
    // 400 belongs to the world on the far side of a lens. The 100s are the mirror at home.
    if(channel>199.9f||g.pass>=4){
        uint route=uint((ob.origin.w+.01f)/100.f);
        if(((route==2)!=(g.pass==5))||(route==3&&g.pass!=0)||((route==4)!=(g.pass==4)))o.pos=float4(4,4,4,1);
        channel-=float(route)*100.f;
    }
    o.info=float4(ob.bx.w,ob.by.w,channel,ob.bz.w);
    return o;
}
inline float3 cotangent(float3 n,float3 dx,float3 dy,float2 u,float2 v,float2 tn){
    float3 a=cross(dy,n),b=cross(n,dx);float3 t=a*u.x+b*v.x,q=a*u.y+b*v.y;
    float inv=rsqrt(max(1e-24f,max(dot(q,q),dot(t,t))));
    return normalize(n*sqrt(max(.09f,1.-dot(tn,tn)))+(t*tn.x-q*tn.y)*inv);
}
inline float3 brdf(float3 N,float3 V,float3 L,float3 diff,float3 f0,float r,float softness,float sss=0.f){
    float nl=dot(N,L);float cosine=saturate(nl);
    float wrap=saturate((nl+.48f)/1.48f);
    float3 through=diff*(mix(cosine,wrap,sss)+sss*sq(saturate(-nl))*.55);
    if(nl<=0) return through;
    float3 H=normalize(V+L);
    float nh=saturate(dot(N,H)),vh=saturate(dot(V,H)),nv=saturate(dot(N,V));
    float3 F=mix(f0,float3(1),pow5(1.-vh));
    float a=max(r*r,.006f);
    float a2=a*a+softness*softness;
    float D=a2/max(1e-8f,sq((a2-1.)*nh*nh+1.));
    float k=(r+.92)*(r+.92)*.126;
    float vis=.25/(mix(nv,1.f,k)*mix(nl,1.f,k));
    return through*(1.-F)+F*(D*vis*nl);
}
inline float3 lampFall(float3 p,float3 n,float3 V,float3 base,float3 f0,float rough,float sss,Lamp l){
    float3 d=l.pos.xyz-p;
    float d2=max(dot(d,d),1e-9f);
    float r2=d2/(l.rgb.w*l.rgb.w);
    if(r2>1.)return 0.f;
    float att=sq(1.-r2*r2)/(d2+sq(l.pos.w));
    return l.rgb.rgb*att*brdf(n,V,d*rsqrt(d2),base,f0,rough,min(.45f,l.pos.w*rsqrt(d2)*.45f),sss);
}
inline float3 otherWorld(float3 d,constant World& g,ImageTex inner,EnvTex env,FieldTex field,float spread){
    float forward=dot(d,g.custom[19].xyz);
    float2 coord=float2(dot(d,g.custom[20].xyz),-dot(d,g.custom[21].xyz))/(g.custom[19].w*max(.0001f,forward));
    float fade=(1.-smoothstep(.929f,.997f,max(abs(coord.x),abs(coord.y))))*smoothstep(.04f,.18f,forward);
    float3 secondary=inner.sample(texS,coord*.5f+.5f,level(spread)).rgb;
    if(fade<.999f)secondary=mix(skyCol(d,g,env,field,spread+1.4f),secondary,fade);
    return secondary*g.custom[18].w;
}
// Inner and outer intersections of a homogeneous dielectric sphere.
inline float3 bendThrough(float3 d,float3 n,float ior){
    float3 a=refract(d,n,1./ior);
    float3 outward=n-a*(2.*dot(n,a));
    return refract(a,-outward,ior);
}
// Building façades, spectrally warm practical lights, aged metal, and hand-folded paper.
fragment half4 mainFrag(VOut i[[stage_in]],constant World& g[[buffer(0)]],
    EnvTex albedo[[texture(0)]],EnvTex packed[[texture(1)]],EnvTex env[[texture(2)]],FieldTex field[[texture(3)]],ShadTex sh[[texture(4)]],
    ShadTex lmap[[texture(7)]],ShadTex rmap[[texture(8)]],ImageTex inside[[texture(9)]]){
    float3 p=i.p, n=normalize(i.n), V=normalize(g.cam.xyz-p);
    if((g.pass==1||g.pass==5) && p.y<g.water.x+g.custom[5].x-.008f)discard_fragment();
    if(dot(n,V)<0)n=-n;
    float2 uv=i.uv;
    float3 dx=dfdx(p),dy=dfdy(p);
    float2 du=dfdx(uv),dv=dfdy(uv);
    float2 fw=max(abs(du)+abs(dv),1e-6f);
    int k=int(i.info.z+.01);uint tex=uint(i.base.a+.01);
    if(k>=100){
        // Objects on the far side of the bronze mirror. Clip to the ray/aperture
        // intersection, not the background's own XY position.
        float4 gate=g.custom[13];
        float3 D=p-g.cam.xyz;
        float lambda=(gate.z-g.cam.z)/min(-.0001f,D.z);
        float2 h=g.cam.xy+D.xy*lambda-gate.xy;
        if(lambda<0. || lambda>1. || dot(h,h)>sq(gate.w))discard_fragment();
        k-=100;
    }
    float seed=i.info.y,t=g.cam.w;
    float3 base=i.base.rgb, emissive=0;
    float rough=i.mat.x,metal=i.mat.y,em=i.mat.z,ao=1,sss=0,coat=0;
    float3 raw=1.f;
    if(tex!=0u){
        raw=albedo.sample(wrapS,uv,tex).rgb;
        float4 m=packed.sample(wrapS,uv,tex);
        float2 bumps=(m.xy-.5)*2.*i.mat.w;
        n=cotangent(n,dx,dy,du,dv,bumps);
        ao=m.a;
        rough=clamp(rough*(.4+1.2*m.z),.065f,1.f);
        base*=mix(float3(1),raw,i.info.x);
    }
    if(k==Lampsilk || k==Scales || k==Beard){
        // Transmitted fire behind a mulberry-paper or painted silk membrane.
        float2 weave=uv*float2(127.,174.);
        float fade=1.-smoothstep(.43f,1.37f,dot(fw,float2(127.,174.)));
        float w=fade*(cos(weave.x*tau)+.631*sin(weave.y*tau))*.046;
        float v=clouds(field,i.model*.281+seed*.716);
        float fres=pow(1.-saturate(abs(dot(n,V))),2.7);
        float flick=.79+.094*sin(9.63*t+seed+v*2.14)+.043*sin(t*17.31+seed*.41);
        float3 flax=float3(1.,.327,.033);
        if(k==Lampsilk){
            sss=.673;
            float a=uv.x*i.detail.x;
            float ridge=abs(fract(a)-.5);
            float f=1.-smoothstep(.007f,.034f,ridge);
            float rib=mix(1.,.193f,f*(1.-smoothstep(.17f,.5f,fw.x*i.detail.x)));
            base*=rib*(.913+w+.19*v);
            float warm=pow(saturate(raw.r),2.f);
            float3 silk=mix(float3(1.,.036,.004),flax,i.detail.y);
            emissive+=em*silk*(.249+.527*v+.17*fres)*rib*(.49+.781*warm)*flick;
            base*=1.f+.31*warm;
            coat=.113;em*=.21;
        }else if(k==Scales){
            // The lifted edges of the laminated scales carry narrow gold-leaf lines.
            float edge=min(min(uv.x,1.-uv.x),uv.y);
            float rim=1.-smoothstep(.013f,.033f,edge);
            float track=1.-smoothstep(.002f,.011f,abs(edge-.064));
            float fret=1.-smoothstep(.019f,.036f,abs(uv.x-.5));
            float rib=1.-smoothstep(.019f,.034f,abs(fract(uv.x*12.+2.*abs(uv.x-.5)*uv.y)-.5));
            float veins=.31*raw.r+.69*sq(raw.r);
            float leaf=saturate(.873*rim+.637*track+.447*fret+.263*rib+.49*veins);
            float light=saturate(1.71*(1.-uv.y));
            base=mix(base*(.71+.57*v+w),float3(.971,.483,.117),leaf);
            metal=mix(.516f,.949f,leaf);
            rough=mix(.31f,.217f,leaf);
            sss=.271;coat=.433;
            emissive+=em*float3(1.,.116,.006)*light*(.173+.617*v+.516*veins)*flick;
            emissive+=em*flax*(.873*rim+.316*track+.17*fret+.171*fres);
            em*=.067;
        }else{
            float line=smoothstep(.419f,.79f,.57+.39*cos(uv.x*tau*17.-uv.y*2.81+v*3.71));
            float tip=1.-uv.y;
            float edge=1.-smoothstep(.011f,.056f,min(uv.x,1.-uv.x));
            float curve=1.-smoothstep(.014f,.029f,abs(uv.x-.5));
            float gold=saturate(.57*tip+.1*line+edge*.9+curve*.33+.181*v);
            float3 fire=mix(float3(1.,.036,.003),float3(1.,.57,.079),gold*gold);
            base=mix(base*(.59+.61*line+.316*v),flax,gold*.591);
            emissive+=fire*em*(.644*sq(tip)+.31*line+.54*edge+.251*fres)*(.53+.67*v)*flick;
            em*=.137;sss=.471;coat=.316;
        }
    }
    if(k==RitualBone){
        float v=pow(saturate(1.f-uv.y),2.);
        float growth=.61+.39*sin(uv.y*201.f+sin(uv.x*8.*tau)+3.*cos(uv.y*47.f));
        base=mix(base*(.613+.41*growth),float3(1.,.74,.416),v*.79);
        rough=.251+.12*growth;metal=.53+.21*growth;
        coat=.63;sss=.117;em*=.12+1.61*v;
    }
    if(k==InnerEye){
        // A convex shell with concentric layers of ochre and vermilion
        // filaments. The pupil itself reflects blue cloud and the bright sky.
        float2 p=i.model.xy;
        float d=length(p);
        float a=atan2(p.y,p.x);
        float r=length(p*float2(2.71,1.173));
        float fw0=max(fwidth(r),.001f);
        float rim=.544+.063*sin(t*2.31+seed)+.007*cos(t*6.19);
        float pupil=1.-smoothstep(rim-.01-fw0,rim+.006+fw0,r);
        float margin=1.-smoothstep(.007f,.034f+fw0,abs(r-rim-.031));
        float c=clouds(field,float3(.417*p,.17*seed));
        float2 brushed=normalize(p+.001)*(.31+d*.017);
        float barbs=clouds(field,float3(brushed*1.713,.047*d+.37*seed));
        float edge=1.-smoothstep(.61f,.973f,d);
        float w=.61*smoothstep(.63f,.713f,d)+.311*margin+.17;
        float theta=a+.019*sin(a*13.+c*9.)+.047*(c-.5)+.037*sin(d*7.31+a*3.+1.71*t);
        float strands=.49+.239*cos(theta*61.+.71*d)+.167*sin(theta*119.+barbs*3.14);
        strands+=.064*sin(theta*239.-3.17*d+3.73*c)+.056*cos(a*413.+d*3.19);
        float band=.49+.417*cos(d*67.+5.37*barbs+4.31*c);
        float strand=pow(saturate(.936*strands+.51*barbs-.117),2.);
        float limbus=1.-smoothstep(.003f,.023f+fw0,abs(d-.771+.031*barbs));
        float3 color=mix(float3(.337,.021,.00097),float3(1.,.66,.073),strand);
        color=mix(color,float3(.047,.317,.319),(.29+.713*barbs)*smoothstep(.533f,.931f,d));
        color*=edge*(.271+.677*barbs+.273*band)+.047;
        color+=float3(.85,.31,.011)*limbus*(.17+.79*strand);
        color+=float3(.87,.71,.37)*margin*(.73+.39*strand);
        float3 wet=skyCol(reflect(-V,n),g,env,field,1.3);
        emissive+=em*color*(1.-pupil)+wet*(.23+.87*pupil);
        base=mix(float3(.211,.021,.004),float3(.0017,.003,.007),pupil);
        em=0.;metal=.431;rough=.113;coat=.647;sss=.009;
    }
    if(k==Deluge){
        float age=g.custom[27].z;
        float impactPower=saturate(g.custom[27].w);
        float3 q=p-float3(g.custom[27].x,0.,g.custom[27].y);
        float2 dr=normalize(q.xz);
        float3 flow=q*.063-float3(dr.x*.747,-.19,dr.y*.747)*age;
        float h=clouds(field,flow);
        float j=clouds(field,flow*3.676+.67*h);
        float v=clouds(field,flow*11.37+.31*j+1.37*h);
        float w=clouds(field,flow*36.-.611*j+1.33*h);
        float froth=smoothstep(.394f,.727f,j*.42+h*.53+.31*v-.054*w+.11*abs(n.y));
        float z=abs(uv.y-.5);
        float lip=exp(-sq(z*14.13));
        float bar=smoothstep(.031f,.317f,z);
        float opaque=saturate((.49*lip+.391*bar+.243)*froth);
        opaque*=smoothstep(.047f,.617f,p.y);
        float bubble=h*.53+j*.31+v*.117+w*.16;
        float fracture=lip*.14+.27+.037*sin(t*3.17+uv.x*553.);
        if(z<.117f && p.y>1.07f && bubble<fracture)discard_fragment();
        float3 face=normalize(n+float3(h-j,.53*(j-v),v-h)*.57+float3(v-w,0,w-j)*.31);
        n=face;
        float3 world=skyCol(reflect(-V,n),g,env,field,2.7);
        float3 reflected=world;
        if(g.pass==0){
            float2 uvScreen=i.pos.xy/g.render.xy;
            float2 offs=float2(dot(face,g.right.xyz),dot(face,g.up.xyz));
            float2 coord=uvScreen+float2(.073,-.11)*offs;
            float3 c=inside.sample(texS,clamp(coord,.001f,.999f),level(2.13)).rgb;
            reflected=mix(c,world,.33);
        }
        float fres=.141+.817*pow(1.-saturate(abs(dot(n,V))),2.11);
        float3 ice=mix(float3(.003,.019,.041),float3(.013,.11,.173),saturate(j+h-.673));
        base=mix(ice,float3(.634,.793,.817),opaque);
        float3 sunlight=mix(float3(.941,.171,.021),float3(1.,.784,.291),saturate(h+.131*w));
        float foam=(.47+v*.511)*opaque*(.71+1.073*lip);
        emissive+=em*(sunlight*foam*(.17+.461*j)+float3(.043,.147,.211)*(1.-opaque)*lip)*impactPower;
        emissive+=reflected*fres*(1.-opaque)*.86;
        em*=.014;rough=.097+.387*opaque;metal=.161;coat=.827;sss=.471;
    }
    if(k==SunJade){
        float progress=i.detail.x;
        float d=saturate(abs(dot(n,V)));
        float3 q=normalize(i.model);
        float3 v=q*.316f-float3(.011f*t,.0031f*t,0.f);
        float a=clouds(field,v);
        float b=clouds(field,v*1.713+a*.23-float3(0,.031*t,0));
        float3 advect=float3(a,b,clouds(field,v*2.37-.381*b+.1))-.5;
        float f=clouds(field,v*4.17+advect*.43);
        float g0=clouds(field,v*7.73+advect*.813+.273*f);
        float h=clouds(field,v*17.7-.947*advect+.18*g0);
        float wax=abs(.71*a+.417*b-.547+.31*(f-.5)+.214*(g0-.5));
        float vein=exp(-27.*wax);
        float grain=smoothstep(.32f,.67f,h)*.23+f*.71+.47*g0;
        float mottled=grain*.51+g0*.31+.41*b+.23*h;
        float3 stone=mix(float3(.617,.034,.003),float3(.986,.344,.016),smoothstep(.47f,1.03f,mottled));
        stone=mix(stone,float3(.994,.961,.617),saturate(1.917*(mottled-1.137)+.693*vein));
        float caustic=.141+3.631*sq(mottled-.47)+1.79*vein*(.31+.97*f);
        float3 corona=float3(1.,.371,.041)*pow(1.-d,2.76)*(.31+.76*h+vein*.37);
        emissive+=em*(stone*caustic+corona*1.63)*(.712+.677*progress);
        base=stone*.31;metal=.471;rough=.147;coat=.66;sss=.357;em*=.016f;
    }
    if(k==TearLens){
        float edge=pow5(1.-saturate(dot(n,V)));
        float3 reflected=reflect(-V,n);
        float3 world=skyCol(reflected,g,env,field,.84);
        float3 axis=g.custom[19].xyz;
        float3 tr=bendThrough(-V,n,1.329f);
        float3 tg=bendThrough(-V,n,1.333f);
        float3 tb=bendThrough(-V,n,1.339f);
        float defocus=.59f+i.detail.z+edge*2.19;
        float3 h=float3(otherWorld(tr,g,inside,env,field,defocus).r,
                        otherWorld(tg,g,inside,env,field,defocus).g,
                        otherWorld(tb,g,inside,env,field,defocus).b);
        float3 wet=g.custom[18].w>0.f?h:skyCol(tg,g,env,field,2.);
        float3 color=mix(wet*float3(.827,.921,.993),world*.93,.074+.891*edge);
        float3 rim=mix(float3(.29,.541,.766),float3(.999,.419,.139),1.-saturate(n.y+.5f));
        color+=edge*(.33+.47*saturate(-n.y))*rim;
        float NV=saturate(dot(n,V));
        float a=dot(reflected,g.sun.xyz);
        color+=g.key.rgb*(.06+pow(saturate(a),482.f)*4.67)*edge;
        for(uint j=0;j<g.nlight;j++){
            Lamp l=g.lights[j];
            float3 dp=l.pos.xyz-p;
            float d2=dot(dp,dp);
            float sharp=clamp(d2/sq(l.pos.w),7.f,1081.f);
            float light=pow(saturate(dot(reflected,normalize(dp))),sharp);
            color+=l.rgb.rgb*(light*(.317+edge*2.67)+.005)/(d2+sq(l.pos.w));
        }
        if(g.mode==0)return half4(half3(color*i.detail.x),.957h);
    }
    if(k==Carving || k==Lace || k==Cloth){
        float hi=smoothstep(.08f,.51f,raw.r);
        metal=mix(metal,.78f,hi);
        rough=mix(rough,.27f,hi)*(.76+.24*raw.r);
        if(k!=Cloth)base*=1.2f;
        if(k==Cloth)sss=.22f;
        if(k==Lace && raw.r<i.detail.w)discard_fragment();
        if(k==Carving && tex==Taotie){
            float2 z=abs(uv-.5)-float2(.191,-.061);
            float circle=length(z);
            emissive+=float3(1.,.19,.017)*i.detail.x*(1.-smoothstep(.012f,.026f,circle));
        }
    }
    if(tex==Flake || tex==Frieze || tex==BronzeOx || tex==Filigree || tex==RoofTile){
        float3 loc=p*float3(.91,.26,.91);
        float seepage=clouds(field,loc*.16)*.46+clouds(field,loc*.029)*.54;
        float wear=clouds(field,p*.13+float3(0,.057,0));
        float loss=smoothstep(.407f,.722f,wear*.45+seepage*.55);
        float patina=clouds(field,p*1.61f);
        float d=smoothstep(.57f,.71f,patina*.41f+seepage*.59f);
        base*=1.16-.69*loss;
        base=mix(base,mix(float3(.128,.087,.061),float3(.057,.136,.114),metal),d*.56);
        rough=clamp(rough+.13*d-.046*patina,.096f,.75f);
        metal*=1.-.47*d;
    }
    if(tex==BullPatina || tex==HorsePatina){
        float3 q=p*.064;
        float3 v=field.sample(noiseS,q*.14f,level(0)).rgb;
        float3 nrm=field.sample(noiseS,q*3.6f,level(.2)).rgb;
        float oxidation=clouds(field,q*.463f)*.47+clouds(field,q*.083f)*.36+.17*nrm.g;
        float flakes=smoothstep(.54f,.615f,oxidation);
        base*=mix(float3(.43,.47,.43),float3(1.43,1.12,.81),smoothstep(.32f,.75f,v.x));
        base=mix(base,float3(.03,.092,.078)*(.31f+v.g),flakes*.81f);
        n=normalize(n+(nrm-.5)*(.099+.103*flakes)+.058f*(v-.5f));
        rough=mix(.34,.583,flakes);metal*=1.-.51*flakes;
    }
    if(k==WaterGlass){
        float2 q=(uv-.5)*2.;
        float radius=length(q); if(radius>1.)discard_fragment();
        float spin=g.cam.w*i.detail.y;
        float power=i.detail.x;
        float a=atan2(q.y,q.x);
        float3 p0=float3(q*.117,.038*spin);
        float flow=clouds(field,p0+float3(0,.113,.041));
        float coarse=clouds(field,p0*float3(2.31,2.31,.417)+flow*.17);
        float rad=radius+.41*(coarse-.5)+.477*(flow-.5);
        float2 z=rot(q,3.73*log(1.18*radius+.071)+spin*.361+.34*flow);
        float3 v=float3(z*float2(.117,.319),spin*.0211+rad*.064);
        float v0=clouds(field,v);
        float v1=clouds(field,v*float3(3.64,2.177,.37)+.071*v0);
        float v2=clouds(field,2.76*v+v1*.034);
        float v3=clouds(field,v*float3(11.9,5.1,1.14)+v1*.13);
        float twist=clouds(field,float3(rot(q,.62*spin+log(.026+radius)*4.86)*float2(.196,.311),spin*.016)+.043*float3(v1,v0,v3));
        float mass=v0*.491+v1*.267+twist*.169+.073*v3;
        float warp=radius+.131*v1+.107*v0+.041*v2+.018*v3;
        float2 streaks=float2(cos(28.*warp+v1*2.81-spin*.61),sin(62.*warp+v0*3.17-spin*2.76));
        float swell=smoothstep(.021f,.733f,rad);
        float flame=smoothstep(.51f,.711f,mass+.047*streaks.x);
        float cool=smoothstep(.37f,.629f,.47*twist+.21*v0+.19*v1+.13*v3);
        float wave=smoothstep(.429f,.61f,mass+.104*streaks.x);
        float2 fil=float2(abs(v1-.522),abs(v2-.417));
        float vein=exp(-fil.x*63.)+.573*exp(-fil.y*87.);
        float ring=exp(-sq((radius-.983)*122.f));
        float rim=exp(-sq((radius-.979)*18.f));
        float halo=exp(-max(0.f,1.014-radius)*5.63);
        float flow2=(saturate(v1-.44+.21*(v2-.51))+.37*wave);
        float spray=pow(saturate(v3+.33*v0+.26*streaks.y),8.f);
        float vapour=.57*wave+.43*cool;
        float3 storm=float3(.011,.067,.153)*(.19+.93*cool)*(.36+vapour)+float3(.024,.291,.347)*cool*cool*(.18+v2*1.41);
        storm+=float3(.21,.689,.913)*wave*vein*.247;
        storm*=swell*(.61+.41*streaks.x+.211*streaks.y);
        storm+=float3(.957,.332,.083)*flame*flame*(.36+.671*spray+vein)*swell;
        storm+=float3(1.,.327,.058)*halo*(.065+1.647*wave*flow2+.43*spray);
        storm+=float3(.86,.76,.53)*(ring*2.41+.68*rim*wave);
        storm+=float3(.827,.859,1.12)*spray*pow(vapour,3.7)*swell;
        float hole=smoothstep(.023f,.661f,radius+.177*(mass-.53));
        base=float3(.0031,.0072,.0123)*hole;
        emissive=power*storm*hole;
        if(i.detail.w<0.){
            float edge=-i.detail.w*1.19-.09;
            float r=radius+.061*(mass-.53)+.019*(flow-.47);
            if(r<edge)discard_fragment();
            emissive+=exp(-sq((r-edge)*31.))*float3(1.561,.717,.216);
        }
        if(i.detail.w>0) {
            float q0=saturate((i.detail.w-radius)*15.);
            base*=1.-q0;emissive*=1.-q0;
        }
        em=0;
    }
    if(k==VolumePaper){
        float a=abs(.5-uv.y);
        float line=.56+.44*abs(cos(uv.y*6.283*i.detail.x+sin(4.*uv.x)));
        base*=line;
        rough=.739;
        sss=.27;
    }
    if(k==Complexion){
        // Coordinates on the mask are measured in millimetres from the bridge of the nose.
        float x=abs(uv.x), y=uv.y;
        float r=saturate((x-10.f)/52.f);
        float o=i.detail.y;
        float brush=clouds(field,float3(uv*float2(.012,.064),.619));
        float grain=fognoise(field,float3(uv*.038,.16),.51);
        float2 t=uv*float2(.15,.081);
        float3 pores=field.sample(noiseS,float3(t,.0763),level(.136)).rgb;
        float col=clouds(field,float3(uv*.0014,.931));
        float joint=1.-smoothstep(24.f,60.f,abs(y+10));
        base*=.809+.16*grain+.057*pores.g+.152*col;
        n=normalize(n+(pores-.5)*(.093+.129*o));
        rough=.438+.087*grain;sss=.58;
        float lipy=y+64.1-2.18*(1.-exp(-sq(x/4.f)))-.147*x+.00378*x*x;
        float lip=1.-smoothstep(.733f,1.1f,length(float2(x/23.f,lipy/6.53f)));
        float innerLip=exp(-sq((lipy+.51)/1.93))*exp(-sq(x/21.4));
        float eye=exp(-sq((x-33.)/19.f)-sq((y+1.3)/9.56));
        float end=smoothstep(8.f,16.f,x)*(1.-smoothstep(48.f,62.f,x));
        float lidArc=(y-1.9+r*2.7-3.78*sin(r*3.15));
        float eyebrow=y-13.1-7.83*sin(r*2.659)+r*3.51+.81*brush;
        float brow=1.-smoothstep(.85f,3.97f*(1.-.517f*r),abs(eyebrow)+1.03*(grain-.46));
        brow*=end;
        float ear=exp(-sq((x-51.)/21.)-sq((y+25.)/17.));
        base*=float3(1.04,.911,.89)*(1.-.393*eye);
        if(i.detail.x>0){
            float3 noir=float3(.013,.009,.012);
            float3 rouge=float3(.521,.014,.006);
            float2 dir=float2(x-47.,y+27.);
            float circle=length(dir);
            float a=atan2(dir.y,dir.x);
            float mark=1.-smoothstep(8.71f,10.6f,circle);
            float swirl=1.-smoothstep(.19f,.39f,abs(sin(.5*a+circle*.291)));
            mark*=.34+.66*swirl;
            float trail=abs(x-29.+.22*y+4.*sin(.083*y));
            float trail2=abs(x-48.+.023*y+4.*cos(.083*y));
            float stain=(1.-smoothstep(.11f,1.72f,trail))*(1.-smoothstep(18.f,63.f,-y))*step(y,1.f);
            stain+=.83*(1.-smoothstep(.11f,.72f,trail2))*(1.-smoothstep(7.f,43.f,-y))*step(y,0.f);
            float bd=length(float2(x,(y-25.5)*.51));
            float petal=1.-smoothstep(2.4f,3.74f,bd);
            petal+=1.-smoothstep(1.08f,1.84f,abs(bd-7.6)+1.-grain);
            float wing=abs(lidArc-3.1-11.*pow(r,3.f));
            wing=(1.-smoothstep(.63f,5.1f,wing))*smoothstep(12.f,44.f,x)*(1.-smoothstep(49.f,64.f,x));
            base=mix(base,rouge,saturate(ear*.37+mark+stain+petal+brow*.49));
            base=mix(base,noir,saturate(wing+.95*brow+1.891*eye));
            base=mix(base,rouge,lip*.96);
            base*=1.-saturate(innerLip*.92);
            float scale=clouds(field,float3(uv*.00316,.72));
            float vein=exp(-sq(131.f*(scale-.471)))*smoothstep(.47f,.651f,col);
            float dust=smoothstep(.619f,.798f,brush*.47+grain*.31+pores.g*.22);
            base*=float3(1.027,.991,.938)*(1.-.34*dust-.213*vein);
            base=mix(base,float3(.616,.266,.069),vein*.48);
            float line=exp(-sq((bd-5.62)/.267));
            base=mix(base,float3(.617,.236,.049),line*.97);
            sss=.12;metal=.162;rough=.374+.064*brush;
        }else{
            base=mix(base,float3(.354,.071,.047),.23*ear);
            base=mix(base,float3(.098,.018,.014),.180*eye);
            float eyelid=(1.-smoothstep(.164f,1.138f,abs(lidArc)))*end;
            base=mix(base,float3(.031,.017,.014)*(1.+o*2.3),saturate(brow+eyelid*.738));
            base=mix(base,float3(.381,.076,.074),lip*.769);
            base*=1.-innerLip*.66;
            if(o>0.f){
                float fan=sin((y+9.+.091*x)*(1.55+.2*sin(x*.149))+.93*brush);
                float a=(.5+.5*fan)*exp(-sq((x-42.)/17.)-sq((y+9.)/8.91));
                float sag=x-18.+.433*(y+32.)+1.57*sin(.191*y);
                a+=exp(-sq(sag/1.68)-sq((y+49.)/26.));
                float bands=.5+.5*sin((y-36.)*.91+sin(x*.111)+.86*brush);
                a+=.531*bands*exp(-sq((y-44.)/13.)-sq(x/49.));
                base*=1.-.266*a;
                base*=1.-.437*smoothstep(.721f,.81f,brush*.51+grain*.32+col*.17);
            }
        }
    }
    if(k==RealEye){
        float2 ex=float2(sin((uv.x-.5)*tau),sin((.5-uv.y)*pi));
        float radius=length(ex+float2(.012,.096));
        float a=atan2(ex.y+.096,ex.x+.012);
        float shade=.74+.13*sin(69*a+radius*31)+.073*cos(129*a+radius*41);
        float iris=1.-smoothstep(.344f,.414f,radius);
        base=mix(base,float3(.039,.011,.007)*shade,iris);
        base*=.43+.57*smoothstep(.12f,.184f,radius);
        base*=.48+.52*(1.-smoothstep(.16f,.719f,radius));
        coat=.338;rough=.185;sss=0;
        if(i.detail.x>0){
            base=float3(.011,.005,.007);rough=.247;
            emissive=i.detail.rgb*(1.-smoothstep(.118f,.184f,radius));
        }
    }
    if(k==Robe){
        float f=clouds(field,float3(uv*.421,.231));
        float satin=.12+.08*sin(uv.x*476.1);
        base*=.829+.45*f+.231*satin;
        rough=.613+.211*f;sss=.16;metal=.018;
        base+=.48*pow(1.-saturate(dot(n,V)),3.f)*sqrt(base);
    }
    if(k==FabricGold){
        float d=min(uv.y,1.-uv.y);
        float f=.63+.27*raw.r+.41*raw.g;
        float border=1.-smoothstep(.037f,.073f,d);
        border+=1.-smoothstep(.003f,.011f,abs(d-.121));
        float a=pow(.5+.5*cos(uv.x*231.3),3.f);
        base=mix(i.base.rgb*f,float3(.967,.496,.087)*(.417+.293*a),saturate(border));
        metal=.057+.517*border;rough=.527-.183*border;
        sss=.49-.313*border;
        base+=sqrt(base)*pow(1.-saturate(dot(V,n)),3.f)*.473;
    }
    if(k==Surge){
        float height=i.model.y;
        float speed=i.detail.y;
        float2 uvw=float2(uv.x*i.detail.z+.417*i.detail.x,height*.013-seed*speed*.164);
        float3 q=float3(uvw*.27,seed*.017+i.detail.x);
        float3 d=field.sample(noiseS,q*float3(2.1,1.,.6),level(.1)).rgb;
        float froth=clouds(field,q*3.41+.033*d);
        float flow=.43*d.r+.27*d.g+.30*froth;
        float edge=.53+.44*flow-.091*cos(uv.y*147.-seed*6.+d.g*21.);
        float end=height-i.detail.w;
        if(end>18.791*(flow-.411))discard_fragment();
        float l=abs(uv.x-.5)*2.;
        float f2=clouds(field,float3(q.x*21.,q.y*14.,q.z*.17)+.243*d);
        float drag=smoothstep(.421f,.681f,.317*f2+.371*d.g+.312*froth);
        if(l>edge+.079*f2 || (flow<.313&&f2<.63))discard_fragment();
        float3 tn=field.sample(noiseS,q*float3(24.,9.,1.71)+.136*d,level(.371)).rgb;
        float3 ns=field.sample(noiseS,q*float3(61.,17.1,2.41)+tn*.034,level(.631)).rgb;
        n=normalize(n+(d-.5)*.481+(tn-.5)*.47+(ns-.5)*.17);
        float rim=pow(1.-saturate(dot(n,V)),3.f);
        float bubbles=smoothstep(.391f,.727f,.44*ns.g+.381*f2+.173*tn.r);
        float foam=smoothstep(.51f,.941f,drag*.376+rim*.14+bubbles*.691);
        foam=max(foam,(1.-smoothstep(.0f,.064f,edge+.079*f2-l))*.84);
        foam=max(foam,smoothstep(-.13f,.57f,end*.081)*bubbles);
        float flash=pow(max(0.f,dot(reflect(-V,n),g.sun.xyz)),27.f);
        float3 deep=float3(.018,.096,.147)*(.579+.621*flow+.713*rim);
        base=mix(deep,float3(.643,.846,.887),foam);
        rough=.143+.39*foam;metal=.31-.24*foam;sss=.336;coat=.73;
        emissive+=float3(.093,.54,.761)*(.014+.13*rim+.231*foam)+float3(.44,.86,1)*2.41*flash;
        emissive*=.673+.476*sin(1.13*seed+.071*height);
    }
    if(k==EarField){
        float s=i.detail.w;
        float3 q=p*.011;
        float shade=clouds(field,q+float3(-s*.004,0,-s*.0021));
        float y=saturate(i.model.y);
        float a=smoothstep(.1f,1.f,y);
        base*=mix(.126f,1.f,a)*(.471+shade*.829);
        float w=sin(p.z*.343+p.x*.291-1.39*s);
        float wind=.57*sin(p.x*.741+p.z*.343-3.86*s+.73*w)+.43*w;
        base*=.89+.29*wind;
        if(i.detail.x>.5){
            float hull=sin(uv.y*127.+uv.x*18.)*.37+cos(uv.x*41.)*.34+.49;
            base*=.871+.291*hull;
            rough=.451;metal=.117;sss=.791;
        }else{
            float vein=.53+.47*cos(uv.x*19.);
            base*=.89+.113*vein;
            rough=.627;sss=.641;
        }
    }
    if(k==Radicle){
        float arrival=i.detail.x-i.uv.y;
        if(arrival<0.)discard_fragment();
        float age=max(0.f,arrival);
        float head=exp(-age*17.3);
        float skin=.631+.477*raw.g+.047*sin(i.uv.x*tau*8.);
        base*=skin;
        float waves=.48+.521*sin(age*14.741);
        float wire=pow(.5+.5*sin(i.uv.x*tau*3.+i.uv.y*7.13),6.f);
        emissive+=float3(1.,.371,.043)*(head*6.371+i.detail.z*(.36+.91*wire)*(.7+waves*1.94))*(.611+i.detail.y*.316);
        rough=.37;metal=.244;sss=.44;
    }
    if(k==SilkGold){
        // Metallic embroidery responds separately from the dyed warp underneath.
        float fieldG=smoothstep(.009f,.164f,raw.g)*smoothstep(.031f,.239f,raw.r);
        float2 z=uv*float2(411.,257.);
        float a=dot(fw,float2(411.,257.));
        float weave=.57*cos(z.x*6.28)+.43*cos(z.y*6.283);
        weave*=1.-smoothstep(.331f,1.17f,a);
        float rim=pow(1.-saturate(dot(n,V)),3.f);
        float3 strandPigment=max(raw,float3(.07,.041,.008))*i.base.rgb;
        float3 cloth=i.detail.x>0.?i.base.rgb*(.07+.37*raw.r):base;
        base=mix(cloth,strandPigment*(1.53+.14*weave),fieldG);
        base+=rim*rim*sqrt(base)*.43;
        rough=mix(.598f,.277f,fieldG)+.067*weave;
        metal=mix(.016f,.786f,fieldG);
        sss=.181*(1.-fieldG);
        coat=.114;
    }
    if(k==Clay){
        float3 q=i.model*17.;
        float3 grain=field.sample(noiseS,q*.374,level(.031)).rgb-.5;
        float patina=clouds(field,q*.163f);
        float speck=smoothstep(.599f,.719f,patina*.714+fognoise(field,q*.891f)*.286f);
        base*=.75+patina*.176+grain.r*.077;
        base=mix(base,float3(.971,.453,.074),speck*.863f);
        rough=.373+patina*.11-speck*.196;
        metal=.24+.692*speck;coat=.19;sss=.294;
    }
    if(k==Corundum){
        float3 q=i.model;
        float nv=saturate(dot(V,n));
        float3 h=refract(-V,n,.626);
        float crystal=clouds(field,q*.131f+h*.027f);
        float edge=1.-smoothstep(.31f,.981f,nv);
        float3 S=reflect(-V,n);
        float vein=abs(clouds(field,q*.291f+h*.057f)-.519);
        float sparkle=pow(1.-smoothstep(.0f,.081f,vein),3.f);
        emissive+=base*(.29+1.74*edge+sparkle*.77)*(.471+1.363*crystal);
        emissive+=float3(.87,.67,.43)*pow(saturate(dot(S,normalize(float3(-.44,.63,.67)))),231.f)*1.83;
        base*=.313+crystal*.633;
        rough=.134f+crystal*.045;
        coat=.711;metal=.094;sss=.237;
    }
    if(k==Earthen){
        float v=abs(i.uv.y-.5);
        float rim=.5+.5*cos(i.uv.x*25.133);
        float vein=pow(.5+.5*cos(i.uv.x*75.4+sin(i.uv.y*16.)*.71),4.f);
        base*=.71+.29*rim+.134*vein+.12*fognoise(field,i.model*.6);
        base=mix(base,base*float3(.49,.23,.111),smoothstep(.303f,.507f,v));
        sss=.651;rough=.491-.115*vein;
    }
    if(k==SkinGold){
        // Fired clay, mineral colour, ink and foil are attached to the bust before instancing.
        float3 h=i.model;
        float x=abs(h.x),y=h.y,z=h.z;
        float3 q=h*i.detail.x;
        float shade=dot(raw,float3(.5,.35,.15));
        float patina=clouds(field,q*.157f);
        float grain=fognoise(field,q*.87f);
        float pitted=patina*.73f+grain*.27f;
        float front=smoothstep(.272f,.414f,z);
        float mask=front*(1.-smoothstep(.265f,.352f,x))*(1.-smoothstep(.394f,.515f,y));
        float hair=smoothstep(.015f,.127f,shade);
        hair=mix(hair,1.f,mask);
        float3 ink=float3(.012,.005,.009);
        float3 bronze=mix(float3(.011,.006,.008),float3(.045,.009,.002),pitted);
        float3 body=i.base.rgb*(.762+.162*patina+.153*shade+.093*grain);
        float gorse=exp(-sq((x-.244)/.101)-sq((y-.126)/.124));
        body=mix(body,body*float3(.965,.44,.48),gorse*front*.84);
        float lid=y-(.216+.734*sq(x-.156)-.011*exp(-sq((x-.166)/.067)));
        float m=smoothstep(.059f,.149f,x)*(1.-smoothstep(.241f,.311f,x));
        float3 blush=mix(float3(.519,.087,.046),float3(.267,.018,.01),smoothstep(.16f,.27f,x));
        body=mix(body,blush,front*m*exp(-sq((lid-.026)/.052))*.79);
        float brow=.36+.031*sin((x-.089)*14.16)-.029*smoothstep(.192f,.307f,x);
        float width=.003+.0127*(1.-smoothstep(.091f,.27f,x))+.004*patina;
        float line=smoothstep(.057f,.112f,x)*(1.-smoothstep(.227f,.303f,x));
        float brows=(1.-smoothstep(width*.54f,width*1.12f,abs(y-brow)))*line;
        float lashW=.0022+.0068*smoothstep(.083f,.258f,x)+.0022*patina;
        float eyelash=(1.-smoothstep(lashW*.49f,lashW,abs(lid)))*smoothstep(.077f,.124f,x)*(1.-smoothstep(.266f,.313f,x));
        body=mix(body,ink,front*(1.-(1.-brows*.976)*(1.-eyelash)));
        float a=abs(lid-.036-.003*sin(x*29.));
        body*=1.-.47*m*(1.-smoothstep(.0007f,.0034f,a))*front;
        float eyeline=(1.-smoothstep(.0011f,.0023f,abs(lid-.0127)))*m;
        // Floating gold line and tiny mineral flecks over the eyelids.
        float redspot=length((float2(x,y)-float2(.232,.174))*float2(1.,1.14));
        float seal=1.-smoothstep(.0056f,.0081f,redspot);
        float bottom=-.139+sq(x/.163)*.0199;
        float lipW=.042*(1.-smoothstep(.039f,.159f,x));
        float bounds=(y>bottom?.837+sin(82*x)*.126:1.)*lipW;
        float lip=(1.-smoothstep(.86f*bounds,bounds+.0031f,abs(y-bottom)))*(1.-smoothstep(.12f,.158f,x))*front;
        float wet=exp(-sq((y-bottom-.004)/.0076));
        body=mix(body,float3(.434,.027,.019)*(.874+.29*grain-.93*wet),lip);
        body*=1.-.794*exp(-sq((x-.062)/.028)-sq((y-.003)/.011))*front;
        float3 ceramic=mix(bronze,body,hair);
        float flake=smoothstep(.651f,.727f,pitted)*(.89-.67*mask);
        flake=max(flake,front*max(eyeline,seal)*.97);
        base=mix(ceramic,float3(.963,.497,.145),flake);
        metal=mix(.341f-.182*hair,.934f,flake);
        rough=.316f+patina*.216f-.111*lip-.196*flake;
        sss=.189f*hair;coat=.157+.014*wet;
        emissive+=float3(1.,.36,.091)*i.detail.y*front*m*exp(-sq(lid/.0034));
    }
    if(k==Eye){
        float2 xy=float2((uv.x-.5)*tau,(uv.y-.5)*pi);float r=length(sin(xy));
        float a=atan2(xy.y,xy.x);
        float v=clouds(field,float3(xy*.074,.351));
        float mat=saturate(.428+.57*v+.11*sin(a*65+3.*sin(a*18.)+v*9)+.19*sin(a*143.));
        float line=smoothstep(.29f,.43f,r)*(1.-smoothstep(.48f,.84f,r));
        base*=.64+.47*mat;
        emissive+=float3(1,.194,.009)*i.detail.x*mat*(line*4.+.29);
    }
    if(k==Rice){sss=.58f;coat=.32f;rough=clamp(rough,.22f,.44f);}
    if(k==Ceramic){
        float2 a=i.uv*float2(91.,170.);
        float2 shell=field.sample(noiseS,float3(a*.26,.393),level(.61)).rg-.5;
        n=normalize(n+.013*float3(shell,.014)+float3(0,.0081*cos(i.uv.y*1719.),0));
        rough=clamp(rough+.036*shell.x,.093f,.244f);
        sss=.219f;coat=.767f;
    }
    if(k==Rice && i.detail.x>0.){
        float v=abs(i.uv.y-.5)*2.;
        float h=smoothstep(.067f,.61f,abs(i.uv.x-.71));
        sss=.713f;
        coat=.43f;
        float3 grain=field.sample(noiseS,float3(i.uv*.14f,i.detail.y+.641),level(.1)).rgb-.5;
        base*=.91f+.06*v+grain.r*.24+.17*(1.-smoothstep(.08f,.29f,v))+.021*cos(114.*uv.x+21.*uv.y);
        rough=clamp(.209+.031*h+grain.b*.131,.131f,.44f);
        n=normalize(n+grain*.067);
    }
    if(k==GoldLeaf){
        // Mineral bolus under gold foil: a shallow combed finish, islands of
        // burnished gold and a darker cut edge. All grain locked to the slug.
        float2 p0=uv+float2(.371*i.detail.y,.733*i.detail.y);
        float3 q=float3(p0,.231);
        float3 grain=field.sample(noiseS,q*6.871,level(.1)).rgb-.5;
        float f=clouds(field,q*.417);
        float h=fognoise(field,q*3.719+.317*f);
        float v=fognoise(field,q*13.87);
        float vein=clouds(field,q*float3(.91,1.87,.3)+.036*f);
        float dry=smoothstep(.44f,.731f,.41*f+.27*h+.11*v+.21*vein);
        float pit=smoothstep(.579f,.797f,.37*f+.21*grain.z+.17*h+.21*v+.27*vein);
        float facing=smoothstep(.39f,.86f,abs(n.z));
        float chisel=1.-smoothstep(.001f,.014f,abs(vein-.461f));
        float3 pale=float3(1.,.771,.357),dark=float3(.371,.096,.019);
        base=mix(dark,mix(float3(.983,.431,.093),pale,dry),(.431+.54*facing)*(1.-.74*pit));
        base*=1.-.137*chisel+.171*grain.r;
        n=normalize(n+grain*.097+float3(.017*chisel,.019*pit,.013*f));
        rough=clamp(.281+.17*dry+.171*pit+.044*grain.r,.19f,.67f);
        metal=.873-.37*pit;
        float3 reflected=reflect(-V,n);
        float strip=p.x+.471*p.y+.19*dry-i.detail.x;
        float bar=exp(-sq(2.391*strip))+.137*exp(-sq(.836*strip));
        float gloss=smoothstep(-.71f,.73f,reflected.y-.41*reflected.x);
        float leaf=.23+.613*gloss+.61*facing+.173*dry;
        float blink=pow(saturate(dot(reflected,normalize(float3(-.27,.91,.411)))),7.f);
        float4 l=i.detail;
        float heat=l.z*(.169*leaf+.067*grain.b+(.397+.937*gloss)*bar+(.213+.573*bar)*blink);
        emissive+=base*heat*(.133+1.371*facing+.331*dry);
        emissive+=float3(1.,.31,.043)*(l.z*(.227*pow5(1.-saturate(dot(n,V)))+.218*bar));
    }
    if(k==ImagePrint){coat=.41f;rough=.39;sss=.12;}
    if(k==FrameWindow || k==Apartment || k==FacadeGlass || k==TrainGlass){
        float2 cell=floor(uv);
        float2 st=fract(uv);
        float2 h=hash22(cell+seed*138.13f);
        float v=hash21(cell*float2(1.6,8.32)+seed*1.13f);
        float floorhash=hash(cell.y+seed*64.731);
        float2 w=abs(st-.5);
        float2 glass=1.-smoothstep(i.detail.xy-fw*.52f,i.detail.xy+fw*.52f,w);
        float win=glass.x*glass.y;
        win*=mix(1.,smoothstep(.011f-fw.x*.43,.018f+fw.x*.43,w.x),1.-smoothstep(.03f,.33f,fw.x));
        float illumination=step(h.x,i.detail.z);
        float blind=smoothstep(.12f,.25f,h.y+.2f)*(1.-smoothstep(.62f,1.13f,st.y));
        float detail=sin(st.x*47.+v*82.4)*.08*sin(st.y*2.4);
        float curtain=.42+.36*blind+.22*st.x+.12*st.y+.06*sin(st.y*66.)+detail;
        float3 warm=mix(float3(1,.33,.085),float3(1,.76,.53),v);
        float3 cool=mix(float3(.16,.53,.93),float3(.67,.83,.89),v);
        float3 lampCol=mix(warm,cool,step(.72f,h.y));
        if(k==Apartment){
            illumination*=mix(.18f,1.f,floorhash);
            float balcony=1.-smoothstep(.41f,.45f,w.y);
            base*=.48+.52*balcony;
            if(h.y>.73f)curtain*=.58+.32*cos(st.x*15.);
            float trim=step(.91f,st.y);
            base*=1.-.75*trim;
        }
        if(k==FrameWindow){
            lampCol=mix(float3(1,.17,.02),float3(1,.59,.15),v);
            curtain=(.78+.16*cos(st.x*12.)+.12*sin(st.y*26.))*(.39+.83*sin(pi*st.y));
            float2 wood=abs(fract(st*float2(5.,6.))-.5f);
            float bars=max(wood.y,wood.x);
            curtain*=.65+.35*(1.-smoothstep(.427f,.492f,bars));
            curtain*=.83+.24*clouds(field,p*.12);
            illumination*=.47+.54*floorhash;
        }
        if(k==FacadeGlass){
            illumination=step(.129f,v)*step(.54f*floorhash+.34f*h.x+.12f*hash(cell.x),i.detail.z+.12f);
            lampCol=mix(cool,warm,saturate(.67*floorhash+.58*hash(seed+4.1)-.24));
            base*=.75+v*.25;
            curtain*=.37+.67*step(.24f,fract(st.y+.11f))+.26*pow(1.-st.y,8.f);
            curtain*=.59+.84*hash21(floor(cell*float2(.25,1))+seed);
            curtain*=1.-.31*(1.-smoothstep(.022f,.053f,abs(st.y-.376)));
            if(i.detail.w>.5f && max(fw.x,fw.y)<.42f){
                // Reconstruct a three-dimensional office behind each four-light group.
                float3 X=normalize(cross(float3(0,1,0),n));
                float3 r=-float3(dot(X,V),-V.y,dot(n,V))*float3(.599,.995,.524);
                float2 coord=fract(uv*float2(.25,1));
                float3 o=float3(coord,1.)*2.-1.;
                float3 inv=1./(r+1.e-7f);
                float3 tmax=abs(inv)-o*inv;
                float3 wall=o+r*min(min(tmax.x,tmax.y),tmax.z);
                float ceiling=step(wall.y,-.999f);
                float floor0=step(.999f,wall.y);
                float2 panel=abs(fract(wall.xz*float2(2,4)+.5)-.5);
                float2 smoothP=1.-smoothstep(float2(.271,.189)-fw,float2(.271,.189)+fw,panel);
                float boxlight=smoothP.x*smoothP.y;
                float frame=smoothstep(.473f,.511f,max(panel.x,panel.y));
                float b=.262+.373*ceiling+.42*floor0*boxlight+1.36*boxlight*ceiling;
                b+=.276*(wall.y+1.)*.5;
                b*=1.-.44*frame*ceiling;
                b*=1.-.46*step(.31,wall.y)*step(.53f,fract(wall.x*2.641+.039));
                b*=1.-.84*step(.67f,wall.y)*step(.23f,fract(wall.z*5.+.36));
                float blind=(1.-smoothstep(0.,.047,abs(fract(22*st.y)-.5)))*step(h.y*.517,1.-st.y);
                b*=1.-.63*blind;
                float d=1.-smoothstep(.12,.42,max(fw.x,fw.y));
                curtain=mix(curtain,b,d);
                illumination=mix(illumination,step(.639*floorhash+.361*hash21(floor(cell*float2(.25,1))+seed),.55),d);
            }
        }
        if(k==TrainGlass){
            lampCol=mix(float3(.92,.84,.67),float3(.58,.91,1.),floorhash);
            float2 person=st-float2(.247+.44*v,.37+.23*h.x);
            curtain=(.74+.18*cos(5.*st.x)+.1*step(.89,st.y))*(.76+.24*v);
            float head=length(person*float2(1.,.74));
            float torso=length((person-float2(.04*v,.28))*float2(.52,.24));
            float body=smoothstep(.079f,.093f,min(head,torso));
            curtain*=h.y<.61f?.13+.87*body:.94;
            curtain*=1.-.37*(1.-smoothstep(.006f,.018f,abs(st.x-.29f)));
            curtain*=.79+.21*smoothstep(.19f,.21f,st.y);
            illumination=.68;
            if(g.custom[29].x>0.f&&g.pass==0&&g.custom[18].w>0.f&&((p.z>4.29&&p.z<4.44)||g.custom[29].y< -700.f)){
                // Transmitted light in a co-moving rail car. Keep the strong
                // silver reflection at grazing incidence and vary the glass
                // slope a fraction of a degree from one pane to the next.
                float3 ray=normalize(-V+.0031*float3(h-.5,0.));
                float off=dot(ray,g.custom[19].xyz);
                float angle=smoothstep(.553f,.727f,off)*g.custom[29].x;
                float a=saturate(abs(dot(n,V)));
                float f0=.084+.81*pow5(1.-a);
                if(i.detail.w>.99)win=glass.x*glass.y;
                float3 direct=otherWorld(ray,g,inside,env,field,.316);
                float3 skylight=skyCol(reflect(-V,n),g,env,field,1.87);
                float3 outer=mix(direct*float3(.651,.873,.91)+float3(.019,.043,.069),skylight,f0);
                float strike=.047*pow(saturate(dot(reflect(-V,n),g.sun.xyz)),19.f);
                outer+=float3(1,.47,.09)*(.059*pow(abs(sin(st.y*8.17+h.x)),3.f)+strike);
                emissive+=outer*angle*win;
                illumination*=1.-angle;
            }
            if(g.custom[20].w>0.f&&g.pass==0&&g.custom[18].w>0.f){
                // Wet double glazing. The reflected image is rendered at this
                // shutter time with its own nodal point, then disturbed by the
                // normals of the glass and beads. The elevated rail is moving.
                float3 R=reflect(-V,n);R.z=-R.z;
                
                float2 grad=0.f;
                float edge=0.f;
                for(int j=0;j<3;j++){
                    float sc=j==0?12.f:(j==1?33.f:71.f);
                    float2 lat=uv*float2(sc,sc*.86);
                    if(j==0)lat.x+=.064*t;
                    float2 id=floor(lat);
                    float2 sh=hash22(id+float2(14.57*j,11.)),cell=fract(lat)-.5;
                    float stretch=.53+.34*sh.y;
                    cell-=.54*(sh-.5);
                    cell.y*=stretch;
                    float fall=smoothstep(.776f,.937f,sh.x);
                    if(j==0)cell-=float2(-.16,.11)*fall*sin(4.73*t+sh.y*16.);
                    cell.x+=cell.y*(.27+.33*fall);
                    float r=.029+.091*sq(fract(sh.y*13.7))+.027*fall;
                    float ds=length(cell)/r;
                    float aa=clamp((fw.x+fw.y)*.23*sc/r,.09f,.63f);
                    float value=(1.-smoothstep(1.-aa,1.+aa,ds))*(sh.x>.51?1.:0.);
                    grad+=value*cell/r;
                    edge+=value*sq(ds)*(.573+.427*sh.x);
                }
                R.xy+=float2(1,-1)*grad*.137;
                R.xy+=.0034*(h-.5)+.0023*cos(st.yx*6.18+seed*11.);
                float3 ref=otherWorld(normalize(R),g,inside,env,field,.071);
                // Secondary reflection at the rear interface of the pane.
                float3 ghost=otherWorld(normalize(R+float3(.0061,-.0037,0)),g,inside,env,field,1.47);
                ref=ref*.957+ghost*.048;
                ref*=float3(.973,.94,.88);
                ref+=edge*(.067+.98*smoothstep(-.14f,.6f,-grad.y))*float3(.53,.83,1.17);
                float reveal=g.custom[20].w;
                illumination*=mix(1.f,.043f,reveal);
                emissive+=ref*reveal*win;
                rough=mix(rough,.117f,win);
            }

        }
        if(max(fw.x,fw.y)>.55f) win=mix(win,4*i.detail.x*i.detail.y,smoothstep(.55f,1.4f,max(fw.x,fw.y)));
        base=mix(base,float3(.013,.027,.046),win*.94f);
        if(k!=FrameWindow&&k!=TrainGlass){
            float3 cityref=reflect(-V,normalize(n+.012*float3(h.y-.5,h.x-.5,v-.5)));
            emissive+=skyCol(cityref,g,env,field,2.3)*(.19+.39*v)*win;
            illumination*=.56+.71*hash21(float2(cell.y,cell.x)+seed);
            if(k==Apartment)lampCol=mix(lampCol,float3(.52,.82,.74),.16*hash(cell.x+seed));
        }
        rough=mix(rough,.165f,win);
        metal=mix(metal,.46f,win);
        if(g.custom[28].w>0. && k!=TrainGlass){
            // The reflection in the west tower is rasterized with its own
            // off-axis reflected eye, looking across the river to the altar.
            float west=(1.-smoothstep(.117f,.731f,abs(p.x+263.)))*smoothstep(.971f,.999f,abs(n.x));
            float r=distance(p.xz,float2(-17.37,157.71))+p.y*.773;
            float clock=g.custom[28].x-r-(floorhash-.51)*11.73-h.y*13.11;
            float light=smoothstep(-4.f,7.f,clock);
            float rim=exp(-sq(clock*.043));
            if(g.pass==0 && g.custom[18].w>.0001 && west>.014){
                float3 face=normalize(n+float3(.0,.006*(st.y-.51),.004*(st.x-.47))+
                    .006*float3(0.,h.x-.5,h.y-.5));
                float3 axis=reflect(-V,face);
                float3 crossview=otherWorld(axis,g,inside,env,field,.561+.613*max(fw.x,fw.y));
                emissive=mix(emissive,crossview*(1.043-.617*light),win*west*(.963+.037*h.y));
                rough=mix(rough,.134,win*west);
                base*=1.f-.967*win*west;
            }
            float variation=smoothstep(.096f,.39f,hash21(cell+seed*34.31));
            illumination=mix((.374-.346*west)*illumination,1.576*(.27+.847*variation),light);
            illumination+=(1.63+.47*h.x)*rim;
            lampCol=mix(lampCol,mix(float3(1.,.219,.024),float3(1.,.726,.46),.47*v+.471*floorhash),.917*light);
            emissive+=float3(1.,.346,.037)*(rim*.73*win+rim*.137);
        }
        emissive+=lampCol*(illumination*win*curtain*em*(.31+1.29*sq(v)));
        em=0;
    }
    if(k==Lantern){
        sss=.87;
        float rib=fract(uv.x*16.);
        float lo=pow(saturate(sin(uv.y*pi)),.54f);
        float lines=.76+.24*smoothstep(.011f,.074f,min(rib,1.-rib));
        float wave=.94+.035*sin(13.*t+seed)+.036*sin(7.4*t-seed*4.);
        base*=lines;
        emissive=em*base*(.35+lo*1.19)*wave;
        emissive+=em*float3(.7,.23,.018)*pow(lo,8.f)*.23*wave;
        em=0.;
    }
    if(k==Flame){
        float y=saturate(1.-uv.y);
        float core=pow(saturate(dot(n,V)),2.f)*smoothstep(.05f,.34f,y)*(1.-smoothstep(.34f,.93f,y));
        float3 a=mix(float3(.12,.16,.45),float3(1,.245,.022),smoothstep(.01f,.21f,y));
        base=mix(a,float3(1,.81,.33),core);em*=.95+.10*sin(31*t+seed);
    }
    if(k==Spirit){
        float q=clouds(field,p*.065+float3(.032,-.053,.021)*t);
        if(q<i.detail.x)discard_fragment();
        base*=.72+.28*q;em*=pow5(1.-saturate(dot(n,V)))+.28;
    }
    if(k==Foliage)sss=.84;
    if(k==LightTrail){
        float a=fract(uv.x+seed-t*i.detail.x);
        em*=pow(1.-a,max(.01f,i.detail.y));base*=pow(1.-a,max(.01f,i.detail.y));
    }
    if(k==Screen){em*=.89+.08*sin(p.y*60.+t*9.);}
    if(k==PaperArt){
        sss=.89;float line=fract(uv.x*i.detail.z);
        if(i.detail.z>0)base*=.77+.23*smoothstep(.006f,.045f,min(line,1.-line));
        if(i.detail.x<0){
            float h=1.-uv.y;
            float f=abs(uv.x-.5)*2.;
            float rib=abs(fract(f*4+.08*sin(h*8))*2-1.);
            float pat=sin(h*34.+f*11.+2.*sin(f*17.5));
            float ink=1.-smoothstep(.017f,.043f,abs(f-(.31*sin(pi*h)+.16+pat*.028)));
            float detail=abs(fract((f+.009*sin(h*13.+f))*19.)-.5);
            base*=.74+.23*pow(rib,.18f)+.06*pat+.19*pow(rib,15.)+.065*detail;
            base=mix(base,base*float3(.3,.46,.22),ink*.37);
            float rim=smoothstep(.64f,.98f,h);
            base=mix(base,base*float3(1.3,1.85,1.9),rim);

            float vein=1.-smoothstep(.002f,.021f,abs(f-.18*sin(pi*h)-.063-.003*sin(26.*h)));
            float fil=vein*.46+(1.-smoothstep(.003f,.014f,abs(f-.716-.125*sin(13.*h))))*.73;
            fil*=smoothstep(.16f,.42f,h)*(1.-smoothstep(.83f,.967f,h));
            base=mix(base,float3(.94,.46,.13),fil);
            metal=.41*fil;rough-=.22*fil;
            emissive+=base*rim*.20*fil;
        }
        if(i.detail.x>0){
            float d=length((uv-float2(i.detail.x,i.detail.y))*float2(1,i.detail.w));
            if(i.detail.z<0.f){
                float inkGrain=clouds(field,float3(uv*2.7,.132));
                float particle=fognoise(field,float3(uv*13.3,.783));
                float k=d+(.39-inkGrain)*.009+(particle-.5)*.003;
                float ink=1.-smoothstep(.061f,.068f,k);
                float bleach=pow(inkGrain,2.)*.37+particle*.146;
                float3 red=mix(float3(.631,.019,.008),float3(.94,.061,.011),bleach);
                base=mix(base,red,ink);
                rough=mix(rough,.48f,ink);
            }else base=mix(base,float3(.73,.012,.003),1.-smoothstep(.063f,.068f,d));
        }
    }
    if(k==FireLine){
        float f=clouds(field,float3(uv*.09f,t*.058f)+seed);
        emissive+=float3(1,.215,.017)*pow(saturate(1.-abs(f-.52)*9.),3.f)*i.detail.x;
    }
    if(k==Banner || k==Charm){
        float y=saturate(uv.y);
        float2 p2=float2(uv.x,y);
        float edge=min(1.-uv.x,uv.x);
        float tatter=0;
        if(i.detail.w>.001f){
            float3 tc=float3(p2*float2(.047,.341),seed*.315);
            float s=clouds(field,tc);
            float fringe=clouds(field,tc*float3(13.,.66,2.));
            tatter=((1.-smoothstep(.74f,1.f,y))*.011+.237*smoothstep(.63f,1.f,y))*i.detail.w;
            if(tatter*(.41+fringe*1.27)>min(1.-y,edge*.78+.001)||s+.04*y<.188f)discard_fragment();
            base*=.56+.84*s;
        }
        float edging=smoothstep(.008f,.011f,edge)*(1.-smoothstep(.013f,.021f,edge));
        edging+=smoothstep(.038f,.041f,edge)*(1.-smoothstep(.053f,.059f,edge));
        if(k==Banner){
            base=mix(base,float3(.82,.417,.129),edging*.747);
            float emb=smoothstep(.118f,.519f,raw.r);
            metal=mix(.068f,.537f,max(emb,edging));
            rough=.57-.21*max(emb,edging);
        }
        sss=k==Charm?.927f:.417f;
        base*=.91+.09*sin(uv.x*501.f);
    }
    if(k==PaperCoin){
        float2 q=uv-.5;
        float r=length(q);
        float h=max(abs(q.x),abs(q.y));
        if(h<.113)discard_fragment();
        float outer=1.-smoothstep(.004f,.011f,abs(r-.428));
        float inner=1.-smoothstep(.009f,.017f,abs(h-.149));
        float num=atan2(q.y,q.x)/tau;
        float mark=smoothstep(.01f,.05f,abs(fract(num*16.)-.5));
        base*=.91+.088*sin(uv.x*327.)-.32*max(max(inner,outer),mark*smoothstep(.391f,.44f,r));
        sss=.868;
    }
    if(k==Plume){sss=.52;coat=.15f;}
    if(k==Silverstrand){
        float strand=smoothstep(.13f,.91f,hash(floor(i.uv.y*219.)));
        if(tex!=0){base*=.46+.34*strand+.31*sin(i.uv.x*335.+i.uv.y*7.21);n=normalize(n+(field.sample(noiseS,p*61.,level(0.)).rgb-.5)*.73);}
        base*=.76+.21*strand;
        float3 h=normalize(V+g.sun.xyz);
        float rim=sq(1.-abs(dot(n,V)));
        float cloud=clouds(field,p*4.627);
        emissive+=float3(.327,.733,.89)*(.21+.67*rim)*(.073+.147*cloud)*base;
        rough=.57-.23*cloud;
        metal=.315;sss=.36;
    }
    if(k==LivingHand){
        float3 q=p*13.;
        float3 grain=field.sample(noiseS,q*.631,level(.01)).rgb-.5;
        float fine=fognoise(field,q*1.81+grain*.181);
        float patina=clouds(field,p*.147+float3(0,.281,0));
        float m=smoothstep(.48f,.673f,patina);
        float line=1.-smoothstep(.007f,.037f,abs(.57-fine));
        float speck=smoothstep(.619f,.714f,fognoise(field,p*6.)*.667+.333*patina);
        base*=float3(1.,.961,.87)*(.95+.157*m-.11*line-.38*speck+.057*grain.r);
        n=normalize(n+grain*.071);
        rough=.481+.141*grain.b;
        metal=.024;sss=.51;
    }
    if(k==BellLight){
        float profile=.5+.5*sin(uv.x*tau*i.detail.x);
        base*=.77+.23*profile;
        em*=.1+.9*pow(profile,14.f);
    }
    if(k==Liquid){
        float f=clouds(field,p*.11+float3(.012,-.04,.008)*t);
        float2 z=field.sample(noiseS,p*float3(.2,.06,.13)+float3(0,.19,0)*t,level(0)).rg;
        n=normalize(n+(z.xyx-.5)*i.detail.x);
        base*=.15+f*1.55;em*=pow(f,1.7f);
    }
    float3 c=emissive+base*em;
    if(k!=WaterGlass && k!=Emitter && k!=Flame && k!=Thunder && k!=LightTrail){
        float3 f0=mix(float3(.038),base,metal);
        if(k==Robe)f0*=.403;
        float3 diff=base*(1.-metal);
        float nv=saturate(dot(n,V));
        float3 R=reflect(-V,n);
        float3 envDiffuse=mix(g.soil.rgb,g.dome.rgb,.5+.5*n.y);
        float3 envSpec=mix(g.soil.rgb,g.dome.rgb,smoothstep(-.43f,.54f,R.y));
        if(rough<.48f && (metal>.23f||coat>0||k==Liquid||rough<.24f)){
            float3 reflection=skyCol(R,g,env,field,rough*7.5+1.5);
            envSpec=mix(envSpec,reflection,saturate(1.16f-rough*1.22f));
        }
        float3 F=f0+(max(float3(1.-rough),f0)-f0)*pow5(1.-nv);
        c+=(envDiffuse*diff+envSpec*F*(1.-.59f*rough))*ao;
        if(peak(g.key.rgb)>0.0001){
            float sha=shadow(p,n,.00058f,g,sh);
            float3 direct=brdf(n,V,g.sun.xyz,diff,f0,rough,g.sun.w,sss);
            c+=direct*(sha+sss*.045f)*g.key.rgb*(1.+g.storm.x*1.21f);
        }
        if(coat>0)c+=g.dome.rgb*coat*pow5(1.-nv);
        for(uint l=0;l<g.nlight;l++){
            float a=1.;
            if(l+1==uint(g.practical[0].pos.w))a=attenuation(p,n,g.practical[0],lmap);
            if(l+1==uint(g.practical[1].pos.w))a=attenuation(p,n,g.practical[1],rmap);
            c+=lampFall(p,n,V,diff,f0,rough,sss,g.lights[l])*a;
        }
    }
    if(g.custom[9].x>0.f && p.y<.02 && k!=Emitter){
        float3 q=p*.24f;
        float2 z=field.sample(noiseS,q*.213f+float3(.012,0,.015)*t,level(0)).rg;
        float curve=abs(clouds(field,float3(q.xz*.166+.011*z,q.y*.031)+float3(.008,.012,.036)*t)-.46f);
        float caustic=(.46+.84*clouds(field,q*.134f))*pow(1.-saturate(6.6*curve),4.f);
        c+=base*float3(.118,.476,.589)*caustic*g.custom[9].x*2.91;
        c*=mix(float3(1),float3(.72,.967,1.094),g.custom[9].x);
    }
    c=air(c,p,V,g);
    if(g.mode==1)c=float3(.09,.57,.63)*(.27+.73*abs(n.y))+.45*abs(n);
    if(g.mode==2){
        float d=saturate(dot(n,normalize(float3(-.48,.58,.66))));
        float b=pow(1.-saturate(dot(n,V)),3.f);
        float r=saturate(dot(n,g.sun.xyz))*shadow(p,n,.00058f,g,sh);
        c=float3(.98,.91,.85)*(.098+.62*d+.32*r+.13*b);
    }
    return half4(half3(clamp(c,0.f,300.f)),half(saturate(peak(emissive)+em)));
}
