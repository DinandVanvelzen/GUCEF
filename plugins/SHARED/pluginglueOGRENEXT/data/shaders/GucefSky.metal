// The sky of a look (COgreNextSky); the text is in GucefSky.any.
// For Metal; the entry point is GucefSkyPS.

#include "GucefLanguage_metal.any"

struct GucefProgram
{
#include "GucefSky.any"
};

fragment float4 GucefSkyPS( SQuadVertexOut input [[stage_in]],
#if GUCEF_SKY_KIND == 1
    GUCEF_ARGUMENT2D( transmittanceLut, 0 )
    GUCEF_ARGUMENT2D( skyViewLut, 1 )
#endif
#if GUCEF_SKY_KIND == 3
    GUCEF_ARGUMENTCUBE( skyCube, 0 )
#endif
#if GUCEF_SKY_KIND == 4
    GUCEF_ARGUMENT2D( skyPanorama, 0 )
#endif
#if GUCEF_SKY_CLOUDS
    GUCEF_ARGUMENT3D( cloudShapeVolume, 2 )
    GUCEF_ARGUMENT3D( cloudDetailVolume, 3 )
#endif
    constant GucefProgram::GucefUniforms& gucefParams [[buffer( PARAMETER_SLOT )]] )
{
    GucefProgram program = {
#if GUCEF_SKY_KIND == 1
        GUCEF_PASS( transmittanceLut )
        GUCEF_PASS( skyViewLut )
#endif
#if GUCEF_SKY_KIND == 3
        GUCEF_PASS( skyCube )
#endif
#if GUCEF_SKY_KIND == 4
        GUCEF_PASS( skyPanorama )
#endif
#if GUCEF_SKY_CLOUDS
        GUCEF_PASS( cloudShapeVolume )
        GUCEF_PASS( cloudDetailVolume )
#endif
        &gucefParams
    };
    return program.GucefMain( input.clipPosition.xy, input.quadUv );
}

struct SSkyVertexIn
{
    float4 position [[attribute( VES_POSITION )]];
};

struct SSkyVertexParameters
{
    float4 skyDepth;
};

// the coordinates of the quad are its place in clip space, at the depth of the far plane
vertex SQuadVertexOut GucefSkyVS( SSkyVertexIn input [[stage_in]],
                                  constant SSkyVertexParameters& parameters [[buffer( PARAMETER_SLOT )]] )
{
    SQuadVertexOut output;
    output.clipPosition = float4( input.position.xy, parameters.skyDepth.x, 1.0 );
    output.quadUv = input.position.xy;
    return output;
}
