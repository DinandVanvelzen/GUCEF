// Vertex and fragment program of the GUI material of guidriverOgreNext (COgreNextGuiMaterial): a vertex colour times a
// texture, for GUI geometry in pixels of the GUI. Direct3D 11, shader model 4 (entry points GucefGuiVS, GucefGuiPS).

uniform float4x4 projection;
uniform float4x4 transform;
uniform float4 translation;

Texture2D guiTexture : register( t0 );
SamplerState guiSampler : register( s0 );

struct SGuiVertexIn
{
    float2 position : POSITION;
    float4 colour   : COLOR0;
    float2 uv       : TEXCOORD0;
};

struct SGuiVertexOut
{
    float4 position : SV_POSITION;
    float4 colour   : COLOR0;
    float2 uv       : TEXCOORD0;
    // 1 when the texture has the sRGB format, so its texels arrive in linear light, and the target takes the values of the display as they are
    nointerpolation float encode : TEXCOORD1;
};

SGuiVertexOut GucefGuiVS( SGuiVertexIn input )
{
    SGuiVertexOut output;
    output.position = mul( projection, mul( transform, float4( input.position + translation.xy, 0.0, 1.0 ) ) );
    output.colour = input.colour;
    output.uv = input.uv;
    output.encode = translation.z;
    return output;
}

float4 GucefGuiPS( SGuiVertexOut input ) : SV_Target
{
    float4 texel = guiTexture.Sample( guiSampler, input.uv );
    if ( input.encode > 0.5 )
        texel.xyz = lerp( texel.xyz * 12.92, 1.055 * pow( max( texel.xyz, 0.0 ), 1.0 / 2.4 ) - 0.055, step( 0.0031308, texel.xyz ) );
    return input.colour * texel;
}
