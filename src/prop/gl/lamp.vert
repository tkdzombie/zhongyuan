#version 300 es
precision highp float;
precision highp int;
layout(location=0) in vec3 vertex;
layout(location=1) in vec3 axis;
layout(location=2) in vec2 chart;
layout(location=3) in vec4 front;
layout(location=4) in vec4 rear;
uniform vec3 eye;
uniform mat3 camera;
uniform vec2 lens;
uniform float time,mirror;
uniform int coat;
out vec3 p,n;
out vec2 uv;
out vec4 direct,back;
void main(){
  p=vertex;
  if(coat==3){
    float l=max(0.,p.y-.107)*30.;
    p.x+=l*l*(.00097*sin(10.3*time)+.0014*sin(4.1*time));
    p.z+=l*l*.0009*cos(9.6*time);
    p.y+=l*.0011*sin(13.1*time);
  }
  n=axis;uv=chart;direct=front;back=rear;
  float h=.0181*sin(1.31*time+.67),k=.023*cos(1.67*time);
  mat3 bob=mat3(1.,h,0.,-h,1.,k,0.,-k,1.);
  p=bob*p;n=bob*n;
  p.y+=.0008+.0019*sin(1.91*time-.37);
  vec3 delta=p*vec3(1.,mirror,1.)-eye;
  vec3 q=delta*camera;
  gl_Position=vec4(q.xy*lens,q.z*1.00160-.0080064,q.z);
}
