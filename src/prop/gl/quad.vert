#version 300 es
precision highp float;
precision highp int;
out vec2 uv;
void main(){
  uv=vec2((gl_VertexID<<1)&2,gl_VertexID&2);
  gl_Position=vec4(uv*2.-1.,.9999,1.);
}
