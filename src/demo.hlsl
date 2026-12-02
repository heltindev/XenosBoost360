// Original FXAA-style directional edge filter, using a synthetic image.
// This is not the official NVIDIA FXAA 3.11 implementation.
float4 options : register(c0); // inverse width, inverse height, enabled, unused
struct VSOut { float4 position : POSITION; float2 uv : TEXCOORD0; };
VSOut VS(float4 position : POSITION, float2 uv : TEXCOORD0) {
    VSOut o; o.position=position; o.uv=uv; return o;
}
float3 scene(float2 uv) {
    uv = (floor(uv / options.xy) + 0.5) * options.xy;
    float3 c = float3(0.12,0.24,0.39);
    float h = 0.48 + 0.08 * frac(floor(uv.x*24)*0.618);
    if (uv.y > h) c = float3(0.19,0.20,0.24);
    if (uv.y > 0.80) c = float3(0.10,0.11,0.13);
    if (abs(uv.y - 0.12 - 0.39*uv.x) < 0.0016 ||
        abs(uv.y - 0.19 - 0.35*uv.x) < 0.0016 ||
        abs(uv.y - 0.42 + 0.29*uv.x) < 0.0016)
        c = float3(0.02,0.02,0.02);
    if (uv.y > 0.63 && uv.y < 0.80 &&
        (abs(frac((uv.x+uv.y)*36)-0.5)<0.035 ||
         abs(frac((uv.x-uv.y)*36)-0.5)<0.035))
        c = float3(0.78,0.80,0.77);
    return c;
}
float luma(float3 c) { return dot(c,float3(0.299,0.587,0.114)); }
float4 PS(VSOut i) : COLOR0 {
    float2 uv=i.uv, px=options.xy;
    float3 m=scene(uv);
    if (options.z < 0.5) return float4(m,1);
    float nw=luma(scene(uv+px*float2(-1,-1)));
    float ne=luma(scene(uv+px*float2(1,-1)));
    float sw=luma(scene(uv+px*float2(-1,1)));
    float se=luma(scene(uv+px*float2(1,1)));
    float lm=luma(m);
    float lo=min(lm,min(min(nw,ne),min(sw,se)));
    float hi=max(lm,max(max(nw,ne),max(sw,se)));
    if (hi-lo < max(0.0312,hi*0.125)) return float4(m,1);
    float2 dir=float2(-((nw+ne)-(sw+se)),(nw+sw)-(ne+se));
    float reduce=max((nw+ne+sw+se)*0.03125,0.0078125);
    dir=clamp(dir/(min(abs(dir.x),abs(dir.y))+reduce),-8,8)*px;
    float3 a=0.5*(scene(uv-dir/6)+scene(uv+dir/6));
    float3 b=0.5*a+0.25*(scene(uv-dir*0.5)+scene(uv+dir*0.5));
    return float4((luma(b)<lo || luma(b)>hi)?a:b,1);
}
