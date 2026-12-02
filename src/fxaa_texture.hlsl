// Original directional AA filter; not NVIDIA FXAA 3.11.
sampler2D frame : register(s0);
float4 inverseSize : register(c0);
float4 quality : register(c1); // min contrast, relative contrast, max span, detailed sampling
float3 sampleFrame(float2 uv){return tex2D(frame,uv).rgb;}
float luma(float3 c){return dot(c,float3(0.299,0.587,0.114));}
float4 PS(float2 uv:TEXCOORD0):COLOR0{
    float2 px=inverseSize.xy;
    float3 m=sampleFrame(uv);
    float nw=luma(sampleFrame(uv+px*float2(-1,-1)));
    float ne=luma(sampleFrame(uv+px*float2(1,-1)));
    float sw=luma(sampleFrame(uv+px*float2(-1,1)));
    float se=luma(sampleFrame(uv+px*float2(1,1)));
    float lm=luma(m);
    float lo=min(lm,min(min(nw,ne),min(sw,se)));
    float hi=max(lm,max(max(nw,ne),max(sw,se)));
    if(hi-lo<max(quality.x,hi*quality.y))return float4(m,1);
    float2 dir=float2(-((nw+ne)-(sw+se)),(nw+sw)-(ne+se));
    dir=clamp(dir/(min(abs(dir.x),abs(dir.y))+max((nw+ne+sw+se)*0.03125,0.0078125)),-quality.z,quality.z)*px;
    float3 a=0.5*(sampleFrame(uv-dir/6)+sampleFrame(uv+dir/6));
    if(quality.w<0.5)return float4(a,1);
    float3 b=0.5*a+0.25*(sampleFrame(uv-dir*0.5)+sampleFrame(uv+dir*0.5));
    return float4((luma(b)<lo||luma(b)>hi)?a:b,1);
}
