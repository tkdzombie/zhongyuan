#version 300 es
precision highp float;
precision highp int;
in vec2 uv;
out vec4 f;
uniform sampler2D plate;
uniform vec2 pixel;
uniform int kind;
uniform float time;
vec3 sampleLight(vec2 xy,float lod){
  vec3 q=textureLod(plate,xy,lod).rgb/.43;
  return q*q;
}
vec3 pyramid(float level,float offset){
  vec2 a=pixel*offset;
  vec3 c=sampleLight(uv+a*vec2(-1.,.77),level)+sampleLight(uv+a*vec2(.83,.69),level)
  +sampleLight(uv+a*vec2(-.74,-.93),level)+sampleLight(uv+a*vec2(1.,-.57),level);
  return max(vec3(0.),c*.25-.056);
}
float hash21(vec2 p){vec3 a=fract(p.xyx*vec3(.11369,.13787,.09987));a+=dot(a,a.yzx+19.19);return fract((a.x+a.y)*a.z);}
void main(){
  vec2 v=uv-.5;
  vec2 p=uv+v*.006*dot(v,v);
  float r=dot(v,v);
  vec3 c=sampleLight(p,.0);
  vec3 n=sampleLight(p+pixel*vec2(.42,.48),.0);
  vec3 s=sampleLight(p-pixel*vec2(.42,.48),.0);
  vec3 l=sampleLight(p+pixel*vec2(.48,-.42),.0);
  vec3 b=sampleLight(p-pixel*vec2(.48,-.42),.0);
  c=mix(c,(n+s+l+b)*.25,kind==2?.79:.51);
  if(kind==0){
    vec3 glow=.31*pyramid(1.57,2.)+.28*pyramid(2.92,5.)+.22*pyramid(4.37,13.)+.19*pyramid(5.86,27.);
    c+=(.213*glow+vec3(.096,.012,.003)*max(.0,glow.r-glow.g));
    c*=vec3(1.021,.986,.98);
  }
  c*=exp(-2.71*r*r);
  c=c*(1.87*c+.331)/(c*(1.79*c+1.07)+.415);
  c=mix(vec3(dot(c,vec3(.221,.711,.068))),c,kind==0?1.024:.996);
  c=max(vec3(0.),c);
  c=mix(12.92*c,1.055*pow(c,vec3(.416667))-.055,step(.0031308,c));
  c+=(hash21(gl_FragCoord.xy+floor(time*24.))-.5)*.009;
  f=vec4(clamp(c*.988+.005,.0,1.),1.);
}
