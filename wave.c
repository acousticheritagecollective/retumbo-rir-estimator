/* 3D scalar wave equation, 7-point leapfrog at the Courant limit (l2 = 1/3). Boundaries: passive series RLC branches (trapezoidal) */
#include <wasm_simd128.h>
__attribute__((export_name("interior"))) void interior(float*restrict p0,const float*restrict p1,const int*runs,int n,int sx,int sxy){
  const float l=1.f/3.f;const v128_t L=wasm_f32x4_splat(l);
  for(int r=0;r<n;r++){int i=runs[2*r],e=i+runs[2*r+1];
    for(;i+4<=e;i+=4){v128_t s=wasm_f32x4_add(wasm_f32x4_add(wasm_v128_load(p1+i-1),wasm_v128_load(p1+i+1)),wasm_f32x4_add(wasm_f32x4_add(wasm_v128_load(p1+i-sx),wasm_v128_load(p1+i+sx)),wasm_f32x4_add(wasm_v128_load(p1+i-sxy),wasm_v128_load(p1+i+sxy))));
      wasm_v128_store(p0+i,wasm_f32x4_sub(wasm_f32x4_mul(s,L),wasm_v128_load(p0+i)));}
    for(;i<e;i++)p0[i]=l*(p1[i-1]+p1[i+1]+p1[i-sx]+p1[i+sx]+p1[i-sxy]+p1[i+sxy])-p0[i];}}
/* co: per material [b0sum, then M x (b, c1, D)] */
__attribute__((export_name("boundary"))) void boundary(float*restrict p0,const float*restrict p1,const int*idx,const unsigned char*mask,const float*area,const unsigned char*mat,int n,int sx,int sxy,const float*co,int M,float*st,float k){
  const float l=1.f/3.f,lam=0.57735027f;const int cs=1+3*M;
  for(int j=0;j<n;j++){const int i=idx[j];const unsigned m=mask[j];float s=0;int K=0;
    if(m&1){s+=p1[i+1];K++;}if(m&2){s+=p1[i-1];K++;}if(m&4){s+=p1[i+sx];K++;}if(m&8){s+=p1[i-sx];K++;}if(m&16){s+=p1[i+sxy];K++;}if(m&32){s+=p1[i-sxy];K++;}
    const float*c=co+mat[j]*cs;const float A=area[j],g=.5f*lam*A*c[0],old=p0[i];float S=0;float*w=st+(long)j*2*M;
    for(int q=0;q<M;q++)S+=c[1+3*q]*(c[2+3*q]*w[2*q]-c[3+3*q]*w[2*q+1]);
    const float nw=((2.f-l*K)*p1[i]+l*s-old*(1.f-g)-lam*k*A*S)/(1.f+g);p0[i]=nw;
    if(M){const float x=(nw-old)/(2.f*k);for(int q=0;q<M;q++){const float a=c[1+3*q]*(x+c[2+3*q]*w[2*q]-c[3+3*q]*w[2*q+1]);w[2*q]=2.f*a-w[2*q];w[2*q+1]+=k*a;}}}}
