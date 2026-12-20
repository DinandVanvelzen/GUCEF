// Vertex and fragment program of the GUI material of guidriverOgreNext (COgreNextGuiMaterial): a vertex colour times a
// texture, for GUI geometry in pixels of the GUI. Metal (entry points GucefGuiVS, GucefGuiPS).

#include <metal_stdlib>
using namespace metal;

struct SGuiVertexIn
{
    float2 position [[attribute( VES_POSITION )]];
    float4 colour   [[attribute( VES_DIFFUSE )]];
    float2 uv       [[attribute( VES_TEXTURE_COORDINATES0 )]];
};

struct SGuiVertexOut
{
    float4 position [[position]];
    float4 colour;
    float2 uv;
    // 1 when the texture has the sRGB format, so its texels arrive in linear light, and the target takes the values of the display as they are
    float encode [[flat]];
};

struct SGuiVertexParameters
{
    float4x4 projection;
    float4x4 transform;
    float4 translation;
};

vertex SGuiVertexOut GucefGuiVS( SGuiVertexIn input [[stage_in]],
                                 constant SGuiVertexParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    SGuiVertexOut output;
    output.position = parameters.projection * ( parameters.transform * float4( input.position + parameters.translation.xy, 0.0, 1.0 ) );
    output.colour = input.colour;
    output.uv = input.uv;
    output.encode = parameters.translation.z;
    return output;
}

fragment float4 GucefGuiPS( SGuiVertexOut input [[stage_in]],
                            texture2d<float> guiTexture [[texture( 0 )]],
                            sampler guiSampler [[sampler( 0 )]] )
{
    float4 texel = guiTexture.sample( guiSampler, input.uv );
    if ( input.encode > 0.5 )
        texel.xyz = mix( texel.xyz * 12.92, 1.055 * pow( max( texel.xyz, float3( 0.0 ) ), float3( 1.0 / 2.4 ) ) - 0.055, step( float3( 0.0031308 ), texel.xyz ) );
    return input.colour * texel;
}
