#version 300 es
precision highp float;
precision highp int;
in vec2 uv;
out vec4 f;
uniform vec3 eye;
uniform mat3 camera;
uniform vec2 lens;
uniform float time,fire;
uniform int kind;
uniform sampler2D bank,reflection;
const float pi=3.1415926535;
vec3 panorama(vec3 D,vec2 delta,float level){
  float h=D.y/max(.001,length(D.xz));
  vec2 view=vec2(atan(D.x,-D.z)/6.2831853+.5,.5-h/.96);
  vec3 c=textureLod(bank,view+delta,level).rgb;
  c=mix(c,vec3(.008,.027,.065),smoothstep(.31,.57,h));
  c=mix(c,vec3(.005,.018,.039),smoothstep(.28,.57,-h));
  return c;
}
vec2 wobble(vec2 p,float d){
  float t=time;
  float r=length(p);
  vec2 a=vec2(.69,.31)*sin(dot(p,vec2(36.,27.))-4.7*t+.71*sin(dot(p,vec2(17.,-21.))+t));
  a+=vec2(-.2,.84)*sin(dot(p,vec2(7.,71.))+5.9*t+.7);
  a+=vec2(-.36,.26)*sin(dot(p,vec2(-144.,56.))-10.3*t+.67);
  a+=vec2(.11,.37)*cos(dot(p,vec2(-97.,171.))+9.6*t+sin(144.*p.y+2.*t));
  a+=vec2(.17,-.066)*sin(dot(p,vec2(347.,-99.))+16.1*t+sin(91.*p.y+6.*t));
  a+=1.24*sin(r*91.-6.8*t)*p/max(.001,r)*exp(-5.*r);
  a+=.14*sin(r*217.-12.1*t+1.53*sin(p.y*23.+.6*t))*p/max(.001,r);
  return a*(1.-smoothstep(1.1,7.,d)*.93);
}
void main(){
  vec2 a=(uv*2.-1.)/lens;
  vec3 D=normalize(camera*vec3(a,1.));
  float dist=min(10.,eye.y/max(.0001,-D.y));
  vec3 q=eye+dist*D;
  float radius=length(q.xz);
  vec3 color;
  if(kind==0){
    float fog=smoothstep(.2,4.5,dist);
    vec2 slope=wobble(q.xz,dist);
    float water=1.-smoothstep(-.023,-.004,D.y);
    vec3 sky=panorama(D,vec2(0.),1.37);
    sky=mix(sky,panorama(D,vec2(0.),3.6),.116);
    vec3 N=normalize(vec3(slope.x*.021,1.,slope.y*.021));
    vec2 off=vec2(dot(N,camera[0]),dot(N,normalize(vec3(camera[2].x,.0,camera[2].z))))*vec2(.179,.481);
    vec3 ripple=panorama(D,off*vec2(.17,1.41),1.81+fog*1.0);
    vec3 lamp=panorama(reflect(D,N),vec2(0.),1.87);
    vec3 R=reflect(D,N);
    float fresnel=.044+.895*pow(1.-abs(dot(N,D)),4.);
    vec3 river=mix(ripple,lamp,.056+.319*fresnel)*(1.12-.29*fog);
    river+=vec3(.010,.027,.043)*(.45+.57*max(.0,N.z*12.));
    float moon=pow(max(.0,dot(R,normalize(vec3(-.71,.32,-1.21)))),190.);
    river+=moon*vec3(.121,.238,.411);
    float under=1.-smoothstep(.011,.267,radius);
    river*=1.-under*.787;
    river+=fire*vec3(.274,.046,.005)*exp(-radius*11.7);
    vec4 cover=textureLod(reflection,uv+off*vec2(1.,1.24)*lens.y*.57,clamp(dist*1.72,.77,2.53));
    vec3 image=cover.rgb*.98/.43;
    river=mix(river,image*image*vec3(.56,.52,.52)+river*.071,cover.a*(.637+.324*fresnel));
    color=mix(sky*.91,river,water);
    color+=.014*vec3(.3,.63,1.)*exp(-abs(D.y)*9.);
  }else{
    float occlusion=exp(-63.*dot(q.xz,q.xz));
    float arc=smoothstep(-.26,.68,D.y);
    color=mix(vec3(.045,.092,.124),vec3(.008,.023,.039),arc);
    color*=1.-.81*occlusion;
    color+=vec3(.009,.014,.014)*exp(-3.*radius);
    if(kind==2)color*=.22;
  }
  f=vec4(.43*sqrt(max(color,vec3(0.))),1.);
}
