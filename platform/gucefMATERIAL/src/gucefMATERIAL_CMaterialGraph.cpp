/*
 *  gucefMATERIAL: the engine-neutral material graph (IR)
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefMATERIAL_CMaterialGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SOpInfo
{
    const char* name;
    Int32 minOperands;
    Int32 maxOperands;
};

const SOpInfo OpTable[ CMaterialGraph::OP_COUNT ] =
{
    { "const", 0, 0 }, { "bool", 0, 0 }, { "param", 0, 0 }, { "textureObject", 0, 0 }, { "collectionParam", 0, 0 },
    { "texCoord", 0, 0 }, { "vertexColor", 0, 0 }, { "time", 0, 0 }, { "worldPosition", 0, 0 }, { "objectPosition", 0, 0 },
    { "objectBounds", 0, 0 }, { "objectRadius", 0, 0 }, { "objectOrientation", 0, 0 }, { "cameraPosition", 0, 0 },
    { "cameraVector", 0, 0 }, { "vertexNormalWS", 0, 0 }, { "vertexTangentWS", 0, 0 }, { "pixelNormalWS", 0, 0 },
    { "reflectionVectorWS", 0, 0 }, { "screenPosition", 0, 0 }, { "pixelDepth", 0, 0 }, { "sceneDepth", 0, 1 },
    { "sceneColor", 0, 1 }, { "sceneTexture", 0, 1 }, { "twoSidedSign", 0, 0 }, { "perInstanceRandom", 0, 0 },
    { "perInstanceFade", 0, 0 }, { "viewSize", 0, 0 }, { "exposure", 0, 0 }, { "sunDirection", 0, 0 },
    { "sunIlluminance", 0, 0 }, { "lightVector", 0, 0 }, { "decalPosition", 0, 0 }, { "particleColor", 0, 0 },
    { "particleRandom", 0, 0 }, { "dynamicParameter", 0, 0 },
    { "add", 2, 2 }, { "sub", 2, 2 }, { "mul", 2, 2 }, { "div", 2, 2 }, { "min", 2, 2 }, { "max", 2, 2 }, { "pow", 2, 2 },
    { "fmod", 2, 2 }, { "atan2", 2, 2 }, { "step", 2, 2 },
    { "abs", 1, 1 }, { "sign", 1, 1 }, { "floor", 1, 1 }, { "ceil", 1, 1 }, { "frac", 1, 1 }, { "round", 1, 1 },
    { "saturate", 1, 1 }, { "oneMinus", 1, 1 }, { "negate", 1, 1 }, { "sqrt", 1, 1 }, { "rsqrt", 1, 1 }, { "exp", 1, 1 },
    { "exp2", 1, 1 }, { "log", 1, 1 }, { "log2", 1, 1 }, { "sin", 1, 1 }, { "cos", 1, 1 }, { "tan", 1, 1 }, { "asin", 1, 1 },
    { "acos", 1, 1 }, { "atan", 1, 1 }, { "ddx", 1, 1 }, { "ddy", 1, 1 },
    { "clamp", 3, 3 }, { "lerp", 3, 3 }, { "smoothstep", 3, 3 }, { "remap", 5, 5 }, { "if", 5, 5 },
    { "dot", 2, 2 }, { "cross", 2, 2 }, { "length", 1, 1 }, { "distance", 2, 2 }, { "normalize", 1, 1 }, { "swizzle", 1, 1 },
    { "append", 2, 4 }, { "transform", 1, 1 }, { "rotateAboutAxis", 4, 4 },
    { "sample2d", 2, 4 }, { "sampleCube", 2, 3 }, { "textureSize", 1, 1 },
    { "noise", 1, 2 }, { "unityGradientNoise", 2, 2 }, { "unitySimpleNoise", 2, 2 }, { "unityVoronoi", 3, 3 }, { "dither", 2, 2 },
    { "blackBody", 1, 1 }, { "sphereMask", 4, 4 }, { "fresnel", 2, 3 }, { "depthFade", 2, 2 }, { "pom", 6, 6 },
    { "custom", 0, 16 }, { "hueShift", 2, 2 }, { "colourSpace", 1, 1 }, { "speedTreeWind", 5, 12 }
};

struct SOutputInfo
{
    const char* name;
    UInt32 width;
};

const SOutputInfo OutputTable[] =
{
    { "baseColor", 3 }, { "metallic", 1 }, { "specular", 1 }, { "roughness", 1 }, { "anisotropy", 1 }, { "emissive", 3 },
    { "opacity", 1 }, { "opacityMask", 1 }, { "normal", 3 }, { "tangent", 3 }, { "worldPositionOffset", 3 },
    { "positionOS", 3 }, { "subsurfaceColor", 3 }, { "subsurfaceMask", 1 }, { "diffusionProfile", 1 }, { "clearCoat", 1 },
    { "clearCoatRoughness", 1 }, { "clearCoatNormal", 3 }, { "ambientOcclusion", 1 }, { "refraction", 1 },
    { "pixelDepthOffset", 1 }, { "shadingModelId", 1 }, { "customData0", 1 }, { "customData1", 1 }, { "thickness", 1 },
    { "transmissionTint", 3 }, { "water.scattering", 3 }, { "water.absorption", 3 }, { "water.phaseG", 1 },
    { "water.colorScaleBehind", 3 }, { "lightFunction", 3 }, { "emissiveOnly", 3 }, { "layerHeight", 1 },
    { "customizedUV0", 2 }, { "customizedUV1", 2 }, { "customizedUV2", 2 }, { "customizedUV3", 2 },
    { "customizedUV4", 2 }, { "customizedUV5", 2 }, { "customizedUV6", 2 }, { "customizedUV7", 2 }
};
const UInt32 OutputCount = (UInt32) ( sizeof( OutputTable ) / sizeof( OutputTable[ 0 ] ) );

bool
IsOneOf( const CORE::CString& value, const char* const* names, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( value.IsNULLOrEmpty() ? '\0' == names[ i ][ 0 ] : value == names[ i ] )
            return true;
    return false;
}

const char* const Domains[] = { "surface", "decal", "lightFunction", "postProcess", "volume", "ui" };
const char* const ShadingModels[] = { "defaultLit", "unlit", "subsurface", "subsurfaceProfile", "preintegratedSkin", "clearCoat", "twoSidedFoliage",
                                      "cloth", "thinTranslucent", "singleLayerWater", "hair", "eye", "perPixel" };
const char* const Blends[] = { "opaque", "masked", "translucent", "additive", "modulate", "alphaComposite", "alphaHoldout" };
const char* const TranslucencyLightings[] = { "volumetricNonDirectional", "volumetricDirectional", "volumetricPerVertexNonDirectional",
                                              "volumetricPerVertexDirectional", "surface", "surfacePerPixel" };
const char* const RefractionModes[] = { "indexOfRefraction", "pixelNormalOffset", "none" };
const char* const Sources[] = { "", "unreal", "unity", "template" };

#define ARRAYCOUNT( a ) ( (UInt32) ( sizeof( a ) / sizeof( a[ 0 ] ) ) )

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue )
{
    const CORE::CVariant value = node.GetAttributeValueOrChildValueByName( name );
    return value.IsNULLOrEmpty() ? defaultValue : value.AsString();
}

/** The common width of the operands [first, last] when they are equal or scalar; 0 when they are not */
UInt32
Broadcast( const GUCEF::vector< UInt32 >& widths, size_t first, size_t last )
{
    UInt32 width = 1;
    for ( size_t i=first; i<=last && i<widths.size(); ++i )
    {
        if ( widths[ i ] < 1 || widths[ i ] > 4 )
            return 0;
        if ( widths[ i ] != 1 )
        {
            if ( 1 != width && widths[ i ] != width )
                return 0;
            width = widths[ i ];
        }
    }
    return width;
}

UInt32
ValueCount( const CORE::CDataNode& attributes )
{
    CORE::CDataNode::TVariantVector values;
    if ( !attributes.GetValuesOfChildByName( "value", values ) )
        return 0;
    return (UInt32) values.size();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraph::SNode::SNode( void )
    : op()
    , in()
    , attributes( "attributes", GUCEF_DATATYPE_OBJECT )
    , width( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraph::CMaterialGraph( void )
    : name()
    , source()
    , domain( "surface" )
    , shadingModel( "defaultLit" )
    , blend( "opaque" )
    , translucencyLighting( "volumetricNonDirectional" )
    , refractionMode( "indexOfRefraction" )
    , subsurfaceProfile()
    , unitsPerMetre( 1.0f )
    , twoSided( false )
    , opacityMaskClip( 0.3333f )
    , ditherOpacityMask( false )
    , tangentSpaceNormal( true )
    , decal( "decal", GUCEF_DATATYPE_OBJECT )
    , parameters( "parameters", GUCEF_DATATYPE_ARRAY )
    , textures( "textures", GUCEF_DATATYPE_ARRAY )
    , collections( "collections", GUCEF_DATATYPE_ARRAY )
    , nodes()
    , outputs()
{GUCEF_TRACE;

    static const Float32 identity[ 9 ] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    SetSourceAxes( identity );
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraph::GetDecalAffects( void ) const
{GUCEF_TRACE;

    return decal.GetAttributeValueOrChildValueByName( "affects" ).AsUInt32( (UInt32) DECAL_AFFECTS_ALL );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraph::SetDecalAffects( UInt32 affects )
{GUCEF_TRACE;

    decal.SetAttribute( "affects", affects );
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::FindOp( const CORE::CString& opName )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) OP_COUNT; ++i )
        if ( opName == OpTable[ i ].name )
            return i;
    return -1;
}

/*-------------------------------------------------------------------------*/

const char*
CMaterialGraph::GetOpName( Int32 op )
{GUCEF_TRACE;

    return op >= 0 && op < (Int32) OP_COUNT ? OpTable[ op ].name : "";
}

/*-------------------------------------------------------------------------*/

const char* const*
CMaterialGraph::GetOutputNames( UInt32& count )
{GUCEF_TRACE;

    static const char* names[ ARRAYCOUNT( OutputTable ) ];
    static bool filled = false;
    if ( !filled )
    {
        for ( UInt32 i=0; i<OutputCount; ++i )
            names[ i ] = OutputTable[ i ].name;
        filled = true;
    }
    count = OutputCount;
    return names;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraph::GetOutputWidth( const CORE::CString& output )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<OutputCount; ++i )
        if ( output == OutputTable[ i ].name )
            return OutputTable[ i ].width;
    return 0;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::ParseSwizzle( const CORE::CString& mask, Int32 components[ 4 ] )
{GUCEF_TRACE;

    const UInt32 length = mask.Length();
    if ( 0 == length || length > 4 )
        return -1;
    for ( UInt32 i=0; i<length; ++i )
    {
        switch ( mask[ i ] )
        {
            case 'x' : case 'r' : components[ i ] = 0; break;
            case 'y' : case 'g' : components[ i ] = 1; break;
            case 'z' : case 'b' : components[ i ] = 2; break;
            case 'w' : case 'a' : components[ i ] = 3; break;
            case '0' : components[ i ] = 4; break;
            case '1' : components[ i ] = 5; break;
            default : return -1;
        }
    }
    return (Int32) length;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraph::WidthOf( const CORE::CString& op, const GUCEF::vector< UInt32 >& w, const CORE::CDataNode& attributes )
{GUCEF_TRACE;

    const Int32 id = FindOp( op );
    if ( id < 0 )
        return 0;
    const Int32 count = (Int32) w.size();
    if ( id != OP_CUSTOM && ( count < OpTable[ id ].minOperands || count > OpTable[ id ].maxOperands ) )
        return 0;

    switch ( id )
    {
        case OP_CONST :
        {
            const UInt32 n = ValueCount( attributes );
            return n >= 1 && n <= 4 ? n : 0;
        }
        case OP_BOOL : case OP_TEXTUREOBJECT : case OP_TIME : case OP_OBJECTRADIUS : case OP_PIXELDEPTH : case OP_TWOSIDEDSIGN :
        case OP_PERINSTANCERANDOM : case OP_PERINSTANCEFADE : case OP_PARTICLERANDOM : case OP_EXPOSURE :
            return 1;
        case OP_PARAM : case OP_COLLECTIONPARAM :
            return 0;
        case OP_TEXCOORD : case OP_SCREENPOSITION : case OP_VIEWSIZE :
            return 2;
        case OP_WORLDPOSITION : case OP_OBJECTPOSITION : case OP_OBJECTBOUNDS : case OP_OBJECTORIENTATION : case OP_CAMERAPOSITION :
        case OP_CAMERAVECTOR : case OP_VERTEXNORMALWS : case OP_VERTEXTANGENTWS : case OP_PIXELNORMALWS : case OP_REFLECTIONVECTORWS :
        case OP_SUNDIRECTION : case OP_SUNILLUMINANCE : case OP_LIGHTVECTOR : case OP_DECALPOSITION :
            return 3;
        case OP_VERTEXCOLOR : case OP_PARTICLECOLOR : case OP_DYNAMICPARAMETER :
            return 4;
        case OP_SCENEDEPTH :
            return count == 0 || 2 == w[ 0 ] ? 1 : 0;
        case OP_SCENECOLOR :
            return count == 0 || 2 == w[ 0 ] ? 3 : 0;
        case OP_SCENETEXTURE :
            return count == 0 || 2 == w[ 0 ] ? 4 : 0;
        case OP_ADD : case OP_SUB : case OP_MUL : case OP_DIV : case OP_MIN : case OP_MAX : case OP_POW : case OP_FMOD : case OP_ATAN2 : case OP_STEP :
        case OP_CLAMP : case OP_LERP : case OP_SMOOTHSTEP : case OP_REMAP :
            return Broadcast( w, 0, w.size() - 1 );
        case OP_IF :
            if ( 1 != w[ 0 ] || 1 != w[ 1 ] )
                return 0;
            return Broadcast( w, 2, 4 );
        case OP_ABS : case OP_SIGN : case OP_FLOOR : case OP_CEIL : case OP_FRAC : case OP_ROUND : case OP_SATURATE : case OP_ONEMINUS :
        case OP_NEGATE : case OP_SQRT : case OP_RSQRT : case OP_EXP : case OP_EXP2 : case OP_LOG : case OP_LOG2 : case OP_SIN : case OP_COS :
        case OP_TAN : case OP_ASIN : case OP_ACOS : case OP_ATAN : case OP_DDX : case OP_DDY : case OP_NORMALIZE :
            return w[ 0 ] >= 1 && w[ 0 ] <= 4 ? w[ 0 ] : 0;
        case OP_DOT : case OP_DISTANCE :
            return w[ 0 ] == w[ 1 ] && w[ 0 ] >= 1 && w[ 0 ] <= 4 ? 1 : 0;
        case OP_CROSS :
            return 3 == w[ 0 ] && 3 == w[ 1 ] ? 3 : 0;
        case OP_LENGTH :
            return w[ 0 ] >= 1 && w[ 0 ] <= 4 ? 1 : 0;
        case OP_SWIZZLE :
        {
            Int32 components[ 4 ];
            const Int32 n = ParseSwizzle( attributes.GetAttributeValueOrChildValueByName( "mask" ).AsString(), components );
            if ( n < 0 )
                return 0;
            for ( Int32 i=0; i<n; ++i )
                if ( components[ i ] < 4 && (UInt32) components[ i ] >= w[ 0 ] )
                    return 0;
            return (UInt32) n;
        }
        case OP_APPEND :
        {
            UInt32 sum = 0;
            for ( Int32 i=0; i<count; ++i )
                sum += w[ i ];
            return sum <= 4 ? sum : 0;
        }
        case OP_TRANSFORM :
            return 3 == w[ 0 ] ? 3 : 0;
        case OP_ROTATEABOUTAXIS :
            return 3 == w[ 0 ] && 1 == w[ 1 ] && 3 == w[ 2 ] && 3 == w[ 3 ] ? 3 : 0;
        case OP_SAMPLE2D :
        {
            if ( 1 != w[ 0 ] || w[ 1 ] < 2 || w[ 1 ] > 3 )
                return 0;
            const CORE::CString mip = attributes.GetAttributeValueOrChildValueByName( "mip" ).AsString();
            if ( mip.IsNULLOrEmpty() || "default" == mip )
                return 2 == count ? 4 : 0;
            if ( "bias" == mip || "level" == mip )
                return 3 == count && 1 == w[ 2 ] ? 4 : 0;
            if ( "grad" == mip )
                return 4 == count && 2 == w[ 2 ] && 2 == w[ 3 ] ? 4 : 0;
            return 0;
        }
        case OP_SAMPLECUBE :
        {
            if ( 1 != w[ 0 ] || 3 != w[ 1 ] )
                return 0;
            const CORE::CString mip = attributes.GetAttributeValueOrChildValueByName( "mip" ).AsString();
            if ( mip.IsNULLOrEmpty() || "default" == mip )
                return 2 == count ? 4 : 0;
            return "level" == mip && 3 == count && 1 == w[ 2 ] ? 4 : 0;
        }
        case OP_TEXTURESIZE :
            return 1 == w[ 0 ] ? 2 : 0;
        case OP_NOISE :
            return 3 == w[ 0 ] && ( 1 == count || 1 == w[ 1 ] ) ? 1 : 0;
        case OP_UNITYGRADIENTNOISE : case OP_UNITYSIMPLENOISE :
            return 2 == w[ 0 ] && 1 == w[ 1 ] ? 1 : 0;
        case OP_UNITYVORONOI :
            return 2 == w[ 0 ] && 1 == w[ 1 ] && 1 == w[ 2 ] ? 2 : 0;
        case OP_DITHER :
            return w[ 0 ] >= 1 && w[ 0 ] <= 4 && 2 == w[ 1 ] ? w[ 0 ] : 0;
        case OP_BLACKBODY :
            return 1 == w[ 0 ] ? 3 : 0;
        case OP_SPHEREMASK :
            return w[ 0 ] == w[ 1 ] && w[ 0 ] >= 1 && w[ 0 ] <= 4 && 1 == w[ 2 ] && 1 == w[ 3 ] ? 1 : 0;
        case OP_FRESNEL :
            return 1 == w[ 0 ] && 1 == w[ 1 ] && ( 2 == count || 3 == w[ 2 ] ) ? 1 : 0;
        case OP_DEPTHFADE :
            return 1 == w[ 0 ] && 1 == w[ 1 ] ? 1 : 0;
        case OP_POM :
        {
            if ( 1 != w[ 0 ] || 2 != w[ 1 ] || 1 != w[ 2 ] || 1 != w[ 3 ] || 1 != w[ 4 ] || 1 != w[ 5 ] )
                return 0;
            const CORE::CString outputs = attributes.GetAttributeValueOrChildValueByName( "outputs" ).AsString();
            if ( outputs.IsNULLOrEmpty() || "uv" == outputs )
                return 2;
            return "pixelDepthOffset" == outputs || "shadow" == outputs ? 1 : 0;
        }
        case OP_CUSTOM :
        {
            const Int32 outputWidth = attributes.GetAttributeValueOrChildValueByName( "outputWidth" ).AsInt32( 0 );
            for ( Int32 i=0; i<count; ++i )
                if ( w[ i ] < 1 || w[ i ] > 4 )
                    return 0;
            return outputWidth >= 1 && outputWidth <= 4 ? (UInt32) outputWidth : 0;
        }
        case OP_HUESHIFT :
            return 3 == w[ 0 ] && 1 == w[ 1 ] ? 3 : 0;
        case OP_COLOURSPACE :
            return 3 == w[ 0 ] ? 3 : 0;
        case OP_SPEEDTREEWIND :
        {
            if ( 3 != w[ 0 ] || 3 != w[ 1 ] || 4 != w[ 2 ] || 1 != w[ 3 ] )
                return 0;
            for ( Int32 i=4; i<count; ++i )
                if ( 4 != w[ i ] )
                    return 0;
            return 3;
        }
        default :
            return 0;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::AddNode( const CORE::CString& op, const GUCEF::vector< Int32 >& in, UInt32 width, const CORE::CDataNode* nodeAttributes )
{GUCEF_TRACE;

    SNode node;
    node.op = op;
    node.in = in;
    node.width = width;
    if ( GUCEF_NULL != nodeAttributes )
        node.attributes = *nodeAttributes;
    nodes.push_back( node );
    return (Int32) nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::AddConstant( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( count < 1 || count > 4 )
        return -1;
    SNode node;
    node.op = "const";
    node.width = count;
    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    node.attributes.SetValuesOfChildByName( "value", list );
    nodes.push_back( node );
    return (Int32) nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::AddParameterNode( const CORE::CString& parameterName )
{GUCEF_TRACE;

    const UInt32 width = GetParameterWidth( parameterName );
    if ( 0 == width )
        return -1;
    SNode node;
    node.op = "param";
    node.width = width;
    node.attributes.SetAttribute( "name", parameterName );
    nodes.push_back( node );
    return (Int32) nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::AddTextureNode( const CORE::CString& textureName )
{GUCEF_TRACE;

    if ( !HasTexture( textureName ) )
        return -1;
    SNode node;
    node.op = "textureObject";
    node.width = 1;
    node.attributes.SetAttribute( "texture", textureName );
    nodes.push_back( node );
    return (Int32) nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraph::AddCollectionNode( UInt32 collectionIndex )
{GUCEF_TRACE;

    const UInt32 width = GetCollectionWidth( collectionIndex );
    if ( 0 == width )
        return -1;
    SNode node;
    node.op = "collectionParam";
    node.width = width;
    node.attributes.SetAttribute( "index", collectionIndex );
    nodes.push_back( node );
    return (Int32) nodes.size() - 1;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::AddParameter( const CORE::CString& parameterName, const CORE::CString& type, const Float32* defaults, UInt32 count )
{GUCEF_TRACE;

    UInt32 width = 0;
    if ( "float" == type || "bool" == type ) width = 1;
    else if ( "float2" == type ) width = 2;
    else if ( "float3" == type ) width = 3;
    else if ( "float4" == type ) width = 4;
    if ( 0 == width || 0 != GetParameterWidth( parameterName ) )
        return false;
    CORE::CDataNode* parameter = parameters.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    parameter->SetAttribute( "name", parameterName );
    parameter->SetAttribute( "type", type );
    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<width; ++i )
        list.push_back( CORE::CVariant( i < count && GUCEF_NULL != defaults ? defaults[ i ] : 0.0f ) );
    parameter->SetValuesOfChildByName( "default", list );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::AddTexture( const CORE::CString& textureName, const CORE::CString& kind, bool srgb )
{GUCEF_TRACE;

    if ( textureName.IsNULLOrEmpty() || HasTexture( textureName ) )
        return false;
    CORE::CDataNode* texture = textures.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    texture->SetAttribute( "name", textureName );
    texture->SetAttribute( "kind", kind );
    texture->SetAttribute( "srgb", srgb );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraph::GetTextureKind( const CORE::CString& textureName ) const
{GUCEF_TRACE;

    for ( const CORE::CDataNode* t = textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
    {
        if ( t->GetAttributeValueOrChildValueByName( "name" ).AsString() != textureName )
            continue;
        const CORE::CString kind = t->GetAttributeValueOrChildValueByName( "kind" ).AsString();
        return kind.IsNULLOrEmpty() ? CORE::CString( "2d" ) : kind;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraph::AddCollection( const CORE::CString& collection, const CORE::CString& parameter, const CORE::CString& type )
{GUCEF_TRACE;

    UInt32 index = 0;
    for ( const CORE::CDataNode* c = collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext() )
        ++index;
    CORE::CDataNode* entry = collections.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "collection", collection );
    entry->SetAttribute( "parameter", parameter );
    entry->SetAttribute( "type", type );
    return index;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraph::GetParameterWidth( const CORE::CString& parameterName ) const
{GUCEF_TRACE;

    for ( const CORE::CDataNode* p = parameters.GetFirstChild(); GUCEF_NULL != p; p = p->GetNext() )
    {
        if ( p->GetAttributeValueOrChildValueByName( "name" ).AsString() != parameterName )
            continue;
        const CORE::CString type = p->GetAttributeValueOrChildValueByName( "type" ).AsString();
        if ( "float" == type || "bool" == type ) return 1;
        if ( "float2" == type ) return 2;
        if ( "float3" == type ) return 3;
        if ( "float4" == type ) return 4;
        return 0;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraph::GetCollectionWidth( UInt32 collectionIndex ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    for ( const CORE::CDataNode* c = collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext(), ++index )
    {
        if ( index != collectionIndex )
            continue;
        const CORE::CString type = c->GetAttributeValueOrChildValueByName( "type" ).AsString();
        if ( "float" == type ) return 1;
        if ( "float4" == type ) return 4;
        return 0;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::HasTexture( const CORE::CString& textureName ) const
{GUCEF_TRACE;

    for ( const CORE::CDataNode* t = textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
        if ( t->GetAttributeValueOrChildValueByName( "name" ).AsString() == textureName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::HasIdentityAxes( void ) const
{GUCEF_TRACE;

    static const Float32 identity[ 9 ] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    for ( UInt32 i=0; i<9; ++i )
        if ( sourceAxes[ i ] != identity[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraph::SetSourceAxes( const Float32* axes )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<9; ++i )
        sourceAxes[ i ] = axes[ i ];
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::IsVertexOutput( const CORE::CString& output )
{GUCEF_TRACE;

    return "worldPositionOffset" == output || "positionOS" == output || output.StartsWith( "customizedUV" );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::GetStageNodes( EStage stage, GUCEF::vector< Int32 >& order ) const
{GUCEF_TRACE;

    GUCEF::vector< Int32 > roots;
    GUCEF::map< CORE::CString, Int32 >::const_iterator out = outputs.begin();
    while ( out != outputs.end() )
    {
        if ( IsVertexOutput( (*out).first ) == ( STAGE_VERTEX == stage ) )
            roots.push_back( (*out).second );
        ++out;
    }
    return GetEvaluationOrder( roots, order );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::CheckStageLegality( CORE::CString& problem ) const
{GUCEF_TRACE;

    GUCEF::vector< Int32 > order;
    if ( !GetStageNodes( STAGE_VERTEX, order ) )
        { problem = "the vertex outputs refer to nodes that are not there"; return false; }
    for ( size_t o=0; o<order.size(); ++o )
    {
        const SNode& node = nodes[ order[ o ] ];
        const Int32 id = FindOp( node.op );
        const CORE::CString where = "node " + CORE::ToString( order[ o ] ) + " (" + node.op + ") is needed by a vertex output and ";
        switch ( id )
        {
            case OP_DDX : case OP_DDY : case OP_PIXELNORMALWS : case OP_PIXELDEPTH : case OP_SCENEDEPTH : case OP_SCENECOLOR :
            case OP_SCENETEXTURE : case OP_SCREENPOSITION : case OP_TWOSIDEDSIGN : case OP_DITHER : case OP_POM : case OP_DEPTHFADE :
                problem = where + "only exists per pixel";
                return false;
            case OP_FRESNEL :
                if ( node.in.size() < 3 )
                    { problem = where + "uses the pixel normal: it needs a normal operand"; return false; }
                break;
            case OP_SAMPLE2D : case OP_SAMPLECUBE :
                if ( "level" != node.attributes.GetAttributeValueOrChildValueByName( "mip" ).AsString() )
                    { problem = where + "has no mip level: a vertex has no derivatives"; return false; }
                break;
            default :
                break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::GetEvaluationOrder( const GUCEF::vector< Int32 >& roots, GUCEF::vector< Int32 >& order ) const
{GUCEF_TRACE;

    order.clear();
    const size_t count = nodes.size();
    GUCEF::vector< UInt8 > state( count, 0 );         // 0 not seen, 1 on the stack, 2 done
    GUCEF::vector< Int32 > stackNode;
    GUCEF::vector< size_t > stackNext;
    for ( size_t r=0; r<roots.size(); ++r )
    {
        if ( roots[ r ] < 0 || (size_t) roots[ r ] >= count )
            return false;
        if ( 0 != state[ roots[ r ] ] )
            continue;
        stackNode.push_back( roots[ r ] );
        stackNext.push_back( 0 );
        state[ roots[ r ] ] = 1;
        while ( !stackNode.empty() )
        {
            const Int32 node = stackNode.back();
            size_t& next = stackNext.back();
            if ( next < nodes[ node ].in.size() )
            {
                const Int32 operand = nodes[ node ].in[ next ];
                ++next;
                if ( operand < 0 || (size_t) operand >= count )
                    return false;
                if ( 1 == state[ operand ] )
                    return false;
                if ( 0 == state[ operand ] )
                {
                    state[ operand ] = 1;
                    stackNode.push_back( operand );
                    stackNext.push_back( 0 );
                }
            }
            else
            {
                state[ node ] = 2;
                order.push_back( node );
                stackNode.pop_back();
                stackNext.pop_back();
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !IsOneOf( domain, Domains, ARRAYCOUNT( Domains ) ) )
        { problem = "the domain '" + domain + "' is not known"; return false; }
    if ( !IsOneOf( shadingModel, ShadingModels, ARRAYCOUNT( ShadingModels ) ) )
        { problem = "the shading model '" + shadingModel + "' is not known"; return false; }
    if ( !IsOneOf( blend, Blends, ARRAYCOUNT( Blends ) ) )
        { problem = "the blend '" + blend + "' is not known"; return false; }
    if ( !IsOneOf( translucencyLighting, TranslucencyLightings, ARRAYCOUNT( TranslucencyLightings ) ) )
        { problem = "the translucency lighting '" + translucencyLighting + "' is not known"; return false; }
    if ( !IsOneOf( refractionMode, RefractionModes, ARRAYCOUNT( RefractionModes ) ) )
        { problem = "the refraction mode '" + refractionMode + "' is not known"; return false; }
    if ( !IsOneOf( source, Sources, ARRAYCOUNT( Sources ) ) )
        { problem = "the source '" + source + "' is not known"; return false; }
    if ( "subsurfaceProfile" == shadingModel && subsurfaceProfile.IsNULLOrEmpty() )
        { problem = "the shading model subsurfaceProfile needs the resource of a subsurface profile in 'subsurfaceProfile'"; return false; }
    if ( "subsurfaceProfile" != shadingModel && !subsurfaceProfile.IsNULLOrEmpty() )
        { problem = "the subsurface profile '" + subsurfaceProfile + "' belongs to the shading model subsurfaceProfile, not to " + shadingModel; return false; }
    if ( !( unitsPerMetre > 0.0f ) )
        { problem = "the units per metre are not above zero"; return false; }
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float32* axis = &sourceAxes[ a * 3 ];
        const Float32 length = sqrtf( axis[ 0 ] * axis[ 0 ] + axis[ 1 ] * axis[ 1 ] + axis[ 2 ] * axis[ 2 ] );
        if ( !( fabsf( length - 1.0f ) < 1e-3f ) )
            { problem = "the source axes are not unit vectors"; return false; }
        for ( UInt32 b=a+1; b<3; ++b )
        {
            const Float32* other = &sourceAxes[ b * 3 ];
            if ( !( fabsf( axis[ 0 ] * other[ 0 ] + axis[ 1 ] * other[ 1 ] + axis[ 2 ] * other[ 2 ] ) < 1e-3f ) )
                { problem = "the source axes are not perpendicular"; return false; }
        }
    }

    // the operands and the ops
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        const SNode& node = nodes[ i ];
        const CORE::CString where = "node " + CORE::ToString( (UInt32) i ) + " (" + node.op + ")";
        const Int32 id = FindOp( node.op );
        if ( id < 0 )
            { problem = "node " + CORE::ToString( (UInt32) i ) + " has the op '" + node.op + "', which is not known"; return false; }
        const Int32 count = (Int32) node.in.size();
        if ( OP_CUSTOM != id && ( count < OpTable[ id ].minOperands || count > OpTable[ id ].maxOperands ) )
            { problem = where + " has " + CORE::ToString( (UInt32) count ) + " operands"; return false; }
        for ( size_t k=0; k<node.in.size(); ++k )
            if ( node.in[ k ] < 0 || (size_t) node.in[ k ] >= nodes.size() )
                { problem = where + " refers to the node " + CORE::ToString( node.in[ k ] ) + ", which is not there"; return false; }
    }

    // no cycle, and the order in which the widths are checked
    GUCEF::vector< Int32 > roots;
    for ( size_t i=0; i<nodes.size(); ++i )
        roots.push_back( (Int32) i );
    GUCEF::vector< Int32 > order;
    if ( !GetEvaluationOrder( roots, order ) )
        { problem = "the graph has a cycle"; return false; }

    for ( size_t o=0; o<order.size(); ++o )
    {
        const size_t i = (size_t) order[ o ];
        const SNode& node = nodes[ i ];
        const Int32 id = FindOp( node.op );
        const CORE::CString where = "node " + CORE::ToString( (UInt32) i ) + " (" + node.op + ")";
        GUCEF::vector< UInt32 > widths;
        for ( size_t k=0; k<node.in.size(); ++k )
            widths.push_back( nodes[ node.in[ k ] ].width );

        UInt32 width = 0;
        if ( OP_PARAM == id )
        {
            const CORE::CString parameter = node.attributes.GetAttributeValueOrChildValueByName( "name" ).AsString();
            width = GetParameterWidth( parameter );
            if ( 0 == width )
                { problem = where + " names the parameter '" + parameter + "', which is not defined"; return false; }
        }
        else
        if ( OP_COLLECTIONPARAM == id )
        {
            const Int32 index = node.attributes.GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 );
            width = index >= 0 ? GetCollectionWidth( (UInt32) index ) : 0;
            if ( 0 == width )
                { problem = where + " refers to the collection " + CORE::ToString( index ) + ", which is not defined"; return false; }
        }
        else
        {
            width = WidthOf( node.op, widths, node.attributes );
            if ( 0 == width )
                { problem = where + ": the operands, widths or attributes do not fit the op"; return false; }
        }
        if ( width != node.width )
            { problem = where + " has the width " + CORE::ToString( node.width ) + " but its operands give " + CORE::ToString( width ); return false; }

        if ( OP_OBJECTPOSITION == id )
        {
            const CORE::CString kind = node.attributes.GetAttributeValueOrChildValueByName( "kind" ).AsString();
            if ( !kind.IsNULLOrEmpty() && "pivot" != kind && "boundsCenter" != kind )
                { problem = where + " has the kind '" + kind + "': pivot or boundsCenter"; return false; }
        }
        else
        if ( OP_TEXTUREOBJECT == id )
        {
            const CORE::CString texture = node.attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString();
            if ( !HasTexture( texture ) )
                { problem = where + " names the texture '" + texture + "', which is not defined"; return false; }
        }
        else
        if ( OP_SAMPLE2D == id || OP_SAMPLECUBE == id || OP_TEXTURESIZE == id || OP_POM == id )
        {
            if ( FindOp( nodes[ node.in[ 0 ] ].op ) != OP_TEXTUREOBJECT )
                { problem = where + " does not sample a textureObject"; return false; }
            const CORE::CString texture = nodes[ node.in[ 0 ] ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString();
            if ( OP_SAMPLE2D == id && 3 == nodes[ node.in[ 1 ] ].width && "2dArray" != GetTextureKind( texture ) )
                { problem = where + " has a slice and the texture '" + texture + "' is not of the kind 2dArray"; return false; }
        }
        else
        if ( OP_TEXCOORD == id )
        {
            if ( node.attributes.GetAttributeValueOrChildValueByName( "set" ).AsInt32( 0 ) < 0 ||
                 node.attributes.GetAttributeValueOrChildValueByName( "set" ).AsInt32( 0 ) > 7 )
                { problem = where + " has a texture coordinate set outside 0 .. 7"; return false; }
        }
        else
        if ( OP_CUSTOM == id )
        {
            if ( node.attributes.GetAttributeValueOrChildValueByName( "code" ).AsString().IsNULLOrEmpty() )
                { problem = where + " has no code"; return false; }
            CORE::CString::StringVector names;
            node.attributes.GetValuesOfChildByName( "inputNames", names );
            if ( names.size() != node.in.size() )
                { problem = where + " does not name every input"; return false; }
        }
    }

    // the outputs
    GUCEF::map< CORE::CString, Int32 >::const_iterator out = outputs.begin();
    while ( out != outputs.end() )
    {
        const UInt32 expected = GetOutputWidth( (*out).first );
        if ( 0 == expected )
            { problem = "'" + (*out).first + "' is not an output"; return false; }
        if ( (*out).second < 0 || (size_t) (*out).second >= nodes.size() )
            { problem = "the output '" + (*out).first + "' refers to a node that is not there"; return false; }
        const UInt32 width = nodes[ (*out).second ].width;
        if ( width != expected && 1 != width )
            { problem = "the output '" + (*out).first + "' takes " + CORE::ToString( expected ) + " floats and the node has " + CORE::ToString( width ); return false; }
        ++out;
    }
    if ( !CheckStageLegality( problem ) )
        return false;
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::SerializeGraph( CORE::CDataNode& node, bool withName ) const
{GUCEF_TRACE;

    node.SetAttribute( "format", "gupmatgraph" );
    node.SetAttribute( "version", (UInt32) 1 );
    if ( withName )
        node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    node.SetAttribute( "unitsPerMetre", unitsPerMetre );
    if ( !HasIdentityAxes() )
    {
        CORE::CDataNode::TVariantVector axes;
        for ( UInt32 i=0; i<9; ++i )
            axes.push_back( CORE::CVariant( sourceAxes[ i ] ) );
        node.SetValuesOfChildByName( "sourceAxes", axes );
    }
    node.SetAttribute( "domain", domain );
    node.SetAttribute( "shadingModel", shadingModel );
    node.SetAttribute( "blend", blend );
    node.SetAttribute( "twoSided", twoSided );
    node.SetAttribute( "opacityMaskClip", opacityMaskClip );
    node.SetAttribute( "ditherOpacityMask", ditherOpacityMask );
    node.SetAttribute( "tangentSpaceNormal", tangentSpaceNormal );
    node.SetAttribute( "translucencyLighting", translucencyLighting );
    node.SetAttribute( "refractionMode", refractionMode );
    if ( !subsurfaceProfile.IsNULLOrEmpty() )
        node.SetAttribute( "subsurfaceProfile", subsurfaceProfile );
    if ( decal.GetAttCount() > 0 || decal.HasChildren() )
        *node.AddChild( "decal", GUCEF_DATATYPE_OBJECT ) = decal;

    const CORE::CDataNode* lists[ 3 ] = { &parameters, &textures, &collections };
    const char* const listNames[ 3 ] = { "parameters", "textures", "collections" };
    for ( UInt32 l=0; l<3; ++l )
    {
        CORE::CDataNode* list = node.AddChild( listNames[ l ], GUCEF_DATATYPE_ARRAY );
        for ( const CORE::CDataNode* e = lists[ l ]->GetFirstChild(); GUCEF_NULL != e; e = e->GetNext() )
            list->AddChild( *e );
    }

    CORE::CDataNode* nodeList = node.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<nodes.size(); ++i )
    {
        const SNode& n = nodes[ i ];
        CORE::CDataNode* entry = nodeList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "op", n.op );
        entry->SetAttribute( "width", n.width );
        if ( !n.in.empty() )
        {
            CORE::CDataNode::TVariantVector ids;
            for ( size_t k=0; k<n.in.size(); ++k )
                ids.push_back( CORE::CVariant( n.in[ k ] ) );
            entry->SetValuesOfChildByName( "in", ids );
        }
        for ( UInt32 a=0; a<n.attributes.GetAttCount(); ++a )
        {
            const CORE::CDataNode::TKeyValuePair* attribute = n.attributes.GetAttribute( a );
            if ( GUCEF_NULL != attribute )
                entry->SetAttribute( attribute->first, attribute->second );
        }
        for ( const CORE::CDataNode* c = n.attributes.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext() )
            entry->AddChild( *c );
    }

    CORE::CDataNode* outputList = node.AddChild( "outputs", GUCEF_DATATYPE_OBJECT );
    GUCEF::map< CORE::CString, Int32 >::const_iterator out = outputs.begin();
    while ( out != outputs.end() )
    {
        outputList->SetAttribute( (*out).first, (*out).second );
        ++out;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return SerializeGraph( node, true );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::ResolveWidths( void )
{GUCEF_TRACE;

    GUCEF::vector< Int32 > roots;
    for ( size_t i=0; i<nodes.size(); ++i )
        roots.push_back( (Int32) i );
    GUCEF::vector< Int32 > order;
    if ( !GetEvaluationOrder( roots, order ) )
        return false;
    for ( size_t o=0; o<order.size(); ++o )
    {
        SNode& node = nodes[ order[ o ] ];
        if ( 0 != node.width )
            continue;
        if ( "param" == node.op )
        {
            node.width = GetParameterWidth( node.attributes.GetAttributeValueOrChildValueByName( "name" ).AsString() );
            continue;
        }
        if ( "collectionParam" == node.op )
        {
            const Int32 index = node.attributes.GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 );
            node.width = index >= 0 ? GetCollectionWidth( (UInt32) index ) : 0;
            continue;
        }
        GUCEF::vector< UInt32 > widths;
        bool known = true;
        for ( size_t k=0; k<node.in.size(); ++k )
        {
            if ( node.in[ k ] < 0 || (size_t) node.in[ k ] >= nodes.size() )
                known = false;
            else
                widths.push_back( nodes[ node.in[ k ] ].width );
        }
        if ( known )
            node.width = WidthOf( node.op, widths, node.attributes );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraph::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString() != "gupmatgraph" )
        return false;
    if ( node.GetAttributeValueOrChildValueByName( "version" ).AsInt32( 0 ) != 1 )
        return false;

    const CMaterialGraph defaults;
    name = ReadString( node, "name", defaults.name );
    source = ReadString( node, "source", defaults.source );
    unitsPerMetre = node.GetAttributeValueOrChildValueByName( "unitsPerMetre" ).AsFloat32( defaults.unitsPerMetre );
    domain = ReadString( node, "domain", defaults.domain );
    shadingModel = ReadString( node, "shadingModel", defaults.shadingModel );
    blend = ReadString( node, "blend", defaults.blend );
    twoSided = node.GetAttributeValueOrChildValueByName( "twoSided" ).AsBool( defaults.twoSided );
    opacityMaskClip = node.GetAttributeValueOrChildValueByName( "opacityMaskClip" ).AsFloat32( defaults.opacityMaskClip );
    ditherOpacityMask = node.GetAttributeValueOrChildValueByName( "ditherOpacityMask" ).AsBool( defaults.ditherOpacityMask );
    tangentSpaceNormal = node.GetAttributeValueOrChildValueByName( "tangentSpaceNormal" ).AsBool( defaults.tangentSpaceNormal );
    translucencyLighting = ReadString( node, "translucencyLighting", defaults.translucencyLighting );
    refractionMode = ReadString( node, "refractionMode", defaults.refractionMode );
    subsurfaceProfile = ReadString( node, "subsurfaceProfile", defaults.subsurfaceProfile );

    SetSourceAxes( defaults.sourceAxes );
    CORE::CDataNode::TVariantVector axes;
    if ( node.GetValuesOfChildByName( "sourceAxes", axes ) )
    {
        if ( 9 != axes.size() )
            return false;
        for ( UInt32 i=0; i<9; ++i )
            sourceAxes[ i ] = axes[ i ].AsFloat32( defaults.sourceAxes[ i ] );
    }

    decal = defaults.decal;
    const CORE::CDataNode* decalNode = node.FindChild( "decal" );
    if ( GUCEF_NULL != decalNode )
        decal = *decalNode;
    decal.SetName( "decal" );

    CORE::CDataNode* lists[ 3 ] = { &parameters, &textures, &collections };
    const char* const listNames[ 3 ] = { "parameters", "textures", "collections" };
    for ( UInt32 l=0; l<3; ++l )
    {
        *lists[ l ] = CORE::CDataNode( listNames[ l ], GUCEF_DATATYPE_ARRAY );
        const CORE::CDataNode* list = node.FindChild( listNames[ l ] );
        if ( GUCEF_NULL != list )
            for ( const CORE::CDataNode* e = list->GetFirstChild(); GUCEF_NULL != e; e = e->GetNext() )
                lists[ l ]->AddChild( *e );
    }

    nodes.clear();
    const CORE::CDataNode* nodeList = node.FindChild( "nodes" );
    if ( GUCEF_NULL != nodeList )
    {
        for ( const CORE::CDataNode* e = nodeList->GetFirstChild(); GUCEF_NULL != e; e = e->GetNext() )
        {
            SNode n;
            n.op = e->GetAttributeValueOrChildValueByName( "op" ).AsString();
            n.width = (UInt32) e->GetAttributeValueOrChildValueByName( "width" ).AsInt32( 0 );
            CORE::CDataNode::TVariantVector ids;
            e->GetValuesOfChildByName( "in", ids );
            for ( size_t k=0; k<ids.size(); ++k )
                n.in.push_back( ids[ k ].AsInt32( -1 ) );
            for ( UInt32 a=0; a<e->GetAttCount(); ++a )
            {
                const CORE::CDataNode::TKeyValuePair* attribute = e->GetAttribute( a );
                if ( GUCEF_NULL != attribute && attribute->first != "op" && attribute->first != "width" )
                    n.attributes.SetAttribute( attribute->first, attribute->second );
            }
            for ( const CORE::CDataNode* c = e->GetFirstChild(); GUCEF_NULL != c; c = c->GetNext() )
                if ( c->GetName() != "in" )
                    n.attributes.AddChild( *c );
            nodes.push_back( n );
        }
    }

    outputs.clear();
    const CORE::CDataNode* outputList = node.FindChild( "outputs" );
    if ( GUCEF_NULL != outputList )
        for ( UInt32 a=0; a<outputList->GetAttCount(); ++a )
        {
            const CORE::CDataNode::TKeyValuePair* attribute = outputList->GetAttribute( a );
            if ( GUCEF_NULL != attribute )
                outputs[ attribute->first ] = attribute->second.AsInt32( -1 );
        }
    ResolveWidths();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
