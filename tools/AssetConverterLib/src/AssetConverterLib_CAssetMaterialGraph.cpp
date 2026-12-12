/*
 *  AssetConverterLib: the engine-neutral material graph (IR)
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetMaterialGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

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

const SOpInfo OpTable[ CAssetMaterialGraph::OP_COUNT ] =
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
    { "sample2d", 2, 4 }, { "sampleCube", 2, 2 }, { "textureSize", 1, 1 },
    { "noise", 1, 2 }, { "unityGradientNoise", 2, 2 }, { "unitySimpleNoise", 2, 2 }, { "unityVoronoi", 3, 3 }, { "dither", 2, 2 },
    { "blackBody", 1, 1 }, { "sphereMask", 4, 4 }, { "fresnel", 2, 3 }, { "depthFade", 2, 2 }, { "pom", 6, 6 },
    { "custom", 0, 16 }, { "hueShift", 2, 2 }, { "colourSpace", 1, 1 }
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
    { "water.colorScaleBehind", 3 }, { "lightFunction", 3 }, { "emissiveOnly", 3 },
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

CAssetMaterialGraph::SNode::SNode( void )
    : op()
    , in()
    , attributes( "attributes", GUCEF_DATATYPE_OBJECT )
    , width( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetMaterialGraph::CAssetMaterialGraph( void )
    : name()
    , source()
    , domain( "surface" )
    , shadingModel( "defaultLit" )
    , blend( "opaque" )
    , translucencyLighting( "volumetricNonDirectional" )
    , refractionMode( "indexOfRefraction" )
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

}

/*-------------------------------------------------------------------------*/

Int32
CAssetMaterialGraph::FindOp( const CORE::CString& opName )
{GUCEF_TRACE;

    for ( Int32 i=0; i<(Int32) OP_COUNT; ++i )
        if ( opName == OpTable[ i ].name )
            return i;
    return -1;
}

/*-------------------------------------------------------------------------*/

const char*
CAssetMaterialGraph::GetOpName( Int32 op )
{GUCEF_TRACE;

    return op >= 0 && op < (Int32) OP_COUNT ? OpTable[ op ].name : "";
}

/*-------------------------------------------------------------------------*/

const char* const*
CAssetMaterialGraph::GetOutputNames( UInt32& count )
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
CAssetMaterialGraph::GetOutputWidth( const CORE::CString& output )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<OutputCount; ++i )
        if ( output == OutputTable[ i ].name )
            return OutputTable[ i ].width;
    return 0;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetMaterialGraph::ParseSwizzle( const CORE::CString& mask, Int32 components[ 4 ] )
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
CAssetMaterialGraph::WidthOf( const CORE::CString& op, const GUCEF::vector< UInt32 >& w, const CORE::CDataNode& attributes )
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
            if ( 1 != w[ 0 ] || 2 != w[ 1 ] )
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
            return 1 == w[ 0 ] && 3 == w[ 1 ] ? 4 : 0;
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
        default :
            return 0;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CAssetMaterialGraph::AddNode( const CORE::CString& op, const GUCEF::vector< Int32 >& in, UInt32 width, const CORE::CDataNode* nodeAttributes )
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
CAssetMaterialGraph::AddConstant( const Float32* values, UInt32 count )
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
CAssetMaterialGraph::AddParameterNode( const CORE::CString& parameterName )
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
CAssetMaterialGraph::AddTextureNode( const CORE::CString& textureName )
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
CAssetMaterialGraph::AddCollectionNode( UInt32 collectionIndex )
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
CAssetMaterialGraph::AddParameter( const CORE::CString& parameterName, const CORE::CString& type, const Float32* defaults, UInt32 count )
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
CAssetMaterialGraph::AddTexture( const CORE::CString& textureName, const CORE::CString& kind, bool srgb )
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

UInt32
CAssetMaterialGraph::AddCollection( const CORE::CString& collection, const CORE::CString& parameter, const CORE::CString& type )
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
CAssetMaterialGraph::GetParameterWidth( const CORE::CString& parameterName ) const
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
CAssetMaterialGraph::GetCollectionWidth( UInt32 collectionIndex ) const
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
CAssetMaterialGraph::HasTexture( const CORE::CString& textureName ) const
{GUCEF_TRACE;

    for ( const CORE::CDataNode* t = textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
        if ( t->GetAttributeValueOrChildValueByName( "name" ).AsString() == textureName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterialGraph::GetEvaluationOrder( const GUCEF::vector< Int32 >& roots, GUCEF::vector< Int32 >& order ) const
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
CAssetMaterialGraph::Validate( CORE::CString& problem ) const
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
    if ( !( unitsPerMetre > 0.0f ) )
        { problem = "the units per metre are not above zero"; return false; }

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
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterialGraph::SerializeGraph( CORE::CDataNode& node, bool withName ) const
{GUCEF_TRACE;

    node.SetAttribute( "format", "gupmatgraph" );
    node.SetAttribute( "version", (UInt32) 1 );
    if ( withName )
        node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    node.SetAttribute( "unitsPerMetre", unitsPerMetre );
    node.SetAttribute( "domain", domain );
    node.SetAttribute( "shadingModel", shadingModel );
    node.SetAttribute( "blend", blend );
    node.SetAttribute( "twoSided", twoSided );
    node.SetAttribute( "opacityMaskClip", opacityMaskClip );
    node.SetAttribute( "ditherOpacityMask", ditherOpacityMask );
    node.SetAttribute( "tangentSpaceNormal", tangentSpaceNormal );
    node.SetAttribute( "translucencyLighting", translucencyLighting );
    node.SetAttribute( "refractionMode", refractionMode );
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
CAssetMaterialGraph::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return SerializeGraph( node, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetMaterialGraph::GetHash( void ) const
{GUCEF_TRACE;

    CORE::CDataNode node( "graph", GUCEF_DATATYPE_OBJECT );
    SerializeGraph( node, false );
    return CCanonicalJson::Hash( node );
}

/*-------------------------------------------------------------------------*/

bool
CAssetMaterialGraph::ResolveWidths( void )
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
CAssetMaterialGraph::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString() != "gupmatgraph" )
        return false;
    if ( node.GetAttributeValueOrChildValueByName( "version" ).AsInt32( 0 ) != 1 )
        return false;

    const CAssetMaterialGraph defaults;
    typedef CAssetValueCodec C;
    name = C::ReadString( node, "name", defaults.name );
    source = C::ReadString( node, "source", defaults.source );
    unitsPerMetre = C::ReadFloat( node, "unitsPerMetre", defaults.unitsPerMetre );
    domain = C::ReadString( node, "domain", defaults.domain );
    shadingModel = C::ReadString( node, "shadingModel", defaults.shadingModel );
    blend = C::ReadString( node, "blend", defaults.blend );
    twoSided = C::ReadBool( node, "twoSided", defaults.twoSided );
    opacityMaskClip = C::ReadFloat( node, "opacityMaskClip", defaults.opacityMaskClip );
    ditherOpacityMask = C::ReadBool( node, "ditherOpacityMask", defaults.ditherOpacityMask );
    tangentSpaceNormal = C::ReadBool( node, "tangentSpaceNormal", defaults.tangentSpaceNormal );
    translucencyLighting = C::ReadString( node, "translucencyLighting", defaults.translucencyLighting );
    refractionMode = C::ReadString( node, "refractionMode", defaults.refractionMode );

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

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
