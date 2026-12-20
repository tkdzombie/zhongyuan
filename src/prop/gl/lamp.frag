#version 300 es
precision highp float;
precision highp int;
in vec3 p,n;
in vec4 direct,back;
in vec2 uv;
uniform vec3 eye,base,emitted;
uniform float mirror,rough,metal,fire;
uniform int coat,kind,drawing;
uniform bool mapped;
uniform sampler2D paint,glow;
out vec4 f;
float sat(float x){return clamp(x,0.,1.);}
vec3 beam(vec3 br,vec3 normal,vec3 view,vec3 light,float k,float m,float r,float wrap){
  vec3 h=normalize(view+light);
  float nd=sat(dot(normal,light)),nh=sat(dot(normal,h)),nh2=nh*nh;
  float nv=sat(dot(view,normal));
  float a=max(.004,pow(r,4.));
  float l=nh2*(a-1.)+1.;
  float D=a/(3.14159*l*l);
  float K=(r+1.)*(r+1.)*.125;
  float vis=.25/((nv*(1.-K)+K)*(nd*(1.-K)+K));
  vec3 F0=mix(vec3(.033),br,m);
  vec3 reflectance=F0+(1.-F0)*pow(1.-sat(dot(view,h)),5.);
  float scattering=wrap*(.43+.34*abs(dot(normal,light)));
  vec3 color=br*(1.-m)*mix(nd,1.,scattering)*.82;
  return k*(color+min(vec3(8.),reflectance*D*vis*nd));
}
void main(){
  bool side=(mirror>0.)==gl_FrontFacing;
  vec3 N=normalize(n)*(side?1.:-1.);
  vec4 shade=side?direct:back;
  vec4 other=side?back:direct;
  vec3 V=normalize(eye*vec3(1.,mirror,1.)-p);
  if(dot(N,V)<-.06)N=-N;
  vec3 b=mapped?texture(paint,uv).rgb:base;
  vec3 emissive=coat==1?texture(glow,uv).rgb:emitted;
  float ao=shade.x;
  float wax=coat==2?1.:0.;
  float thin=coat==1?1.:coat==4?.76:0.;
  vec3 incident=vec3(-.38,.54,.34)-p;
  vec3 rim=vec3(.21,.407,-.56)-p;
  vec3 candle=vec3(.0,.124,.0)-p;
  float reach=.00559/(.00072+dot(candle,candle));
  float m=metal,r=rough;
  float amb=.24+.76*ao;
  vec3 c;
  if(kind==2){
    vec3 grid=coat==4?vec3(1.,.51,.173):coat==1?vec3(.234,.513,.637):vec3(.62,.71,.64);
    c=drawing==0?vec3(.009,.024,.041)*amb:grid*(.23+.65*ao);
  }else if(kind==1){
    vec3 clay=vec3(.56,.56,.526);
    c=clay*(.067+.217*ao*ao);
    c+=beam(clay,N,V,normalize(incident),1.24*shade.z,.0,.71,.081);
    c+=vec3(.65,.84,1.2)*beam(clay,N,V,normalize(rim),.67*shade.w,.0,.8,.0);
    c+=pow(1.-sat(dot(N,V)),3.)*vec3(.064,.079,.096)*amb;
  }else{
    vec3 dome=mix(vec3(.071,.035,.039),vec3(.077,.174,.38),sat(N.y*.55+.431));
    c=b*amb*(.072+dome*(.46+.53*ao));
    c+=b*vec3(.16,.045,.009)*fire*(1.-ao)*.6;
    c+=vec3(1.,.71,.467)*beam(b,N,V,normalize(incident),.91*(shade.z+.146*other.z*thin),m,r,.18*thin);
    c+=vec3(.26,.55,.98)*beam(b,N,V,normalize(rim),1.37*(shade.w+.11*other.w*thin),m,r,.23*thin);
    float source=fire*reach*(.17*thin+.77*shade.y+.29*other.y*thin+.18*wax);
    c+=vec3(1.,.477,.142)*beam(b,N,V,normalize(candle),source,m,r,thin+.341*wax);
    c+=emissive*(coat==1?fire*1.27:mix(.14,1.21,fire));
    c+=pow(1.-sat(dot(N,V)),3.)*(.048+.073*m)*amb*mix(vec3(.47,.71,1.),vec3(1.,.267,.014),sat(source));
    if(coat==4){
      float soft=.093+.254*fire+.156*abs(dot(N,normalize(vec3(.42,.58,.77))));
      c+=b*soft*vec3(1.04,.907,.731)*(.52+.48*ao);
      c+=b*vec3(.114,.195,.314)*pow(1.-sat(dot(N,V)),2.3);
    }
    if(coat==1){
      float foot=1.-smoothstep(.029,.134,p.y);
      c*=vec3(1.-.23*foot,.97-.297*foot,.94-.23*foot);
      c+=.081*b*fire*abs(dot(N,V));
    }
    if(m>.4)c+=b*vec3(.12,.084,.064)*amb;
    if(coat==3)c=b*vec3(5.19,2.77,1.76)*fire+vec3(.036,.006,.001);
  }
  f=vec4(sqrt(max(vec3(0.),c))*.43,1.);
}
