/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <OgreHlms.h>

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#include "pluginglueOGRENEXT_CMaterialGraphPieceWriter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATERIAL::CMaterialGraph            TGraph;
typedef MATERIAL::CMaterialGraphStagePlan   TPlan;

namespace {

/** The names of a texture slot of the stock HLMS: a table set up with aggregate initialisation */
struct STextureSlot
{
    Ogre::PbsTextureTypes type;
    const char* property;
    const char* index;
};

// first those that shadow maps have too
const STextureSlot TextureSlots[ CMaterialGraphPieceWriter::MaxTextures ] =
{
    { Ogre::PBSM_DIFFUSE,       "diffuse_map",          "texIndex_diffuseIdx" },
    { Ogre::PBSM_DETAIL0,       "detail_map0",          "texIndex_detailMapIdx0" },
    { Ogre::PBSM_DETAIL1,       "detail_map1",          "texIndex_detailMapIdx1" },
    { Ogre::PBSM_DETAIL2,       "detail_map2",          "texIndex_detailMapIdx2" },
    { Ogre::PBSM_DETAIL3,       "detail_map3",          "texIndex_detailMapIdx3" },
    { Ogre::PBSM_DETAIL_WEIGHT, "detail_weight_map",    "texIndex_weightMapIdx" },
    { Ogre::PBSM_SPECULAR,      "specular_map",         "texIndex_specularIdx" },
    { Ogre::PBSM_ROUGHNESS,     "roughness_map",        "texIndex_roughnessIdx" },
    { Ogre::PBSM_EMISSIVE,      "emissive_map",         "texIndex_emissiveMapIdx" },
    { Ogre::PBSM_NORMAL,        "normal_map_tex",       "texIndex_normalIdx" },
    { Ogre::PBSM_DETAIL0_NM,    "detail_map_nm0",       "texIndex_detailNormMapIdx0" },
    { Ogre::PBSM_DETAIL1_NM,    "detail_map_nm1",       "texIndex_detailNormMapIdx1" },
    { Ogre::PBSM_DETAIL2_NM,    "detail_map_nm2",       "texIndex_detailNormMapIdx2" },
    { Ogre::PBSM_DETAIL3_NM,    "detail_map_nm3",       "texIndex_detailNormMapIdx3" }
};

/** A line of the list of properties for an input: a table set up with aggregate initialisation */
struct SInputProperty
{
    UInt32 needs;
    const char* name;
};

const SInputProperty InputProperties[] =
{
    { TPlan::NEED_WORLDPOSITION | TPlan::NEED_PIXELDEPTH,   "position" },
    { TPlan::NEED_WORLDPOSITIONNOOFFSETS,                   "position_no_offset" },
    { TPlan::NEED_NORMAL | TPlan::NEED_TANGENT,             "normal" },
    { TPlan::NEED_TANGENT,                                  "tangent" },
    { TPlan::NEED_OBJECTMATRIX | TPlan::NEED_OBJECTBOUNDS,  "object" },
    { TPlan::NEED_VERTEXCOLOUR,                             "colour" },
    { TPlan::NEED_SCREENPOSITION,                           "screen" }
};

// in the order of CMaterialGraphPieceWriter::EModel, from 1 on
const char* const ModelNames[] = { "subsurface", "twoSidedFoliage", "cloth", "subsurfaceProfile", "hair" };

// what every surface has, and what the layer of a terrain has
const char* const SurfaceOutputs[] = { "baseColor", "metallic", "specular", "roughness", "emissive", "opacity", "opacityMask", "normal", "ambientOcclusion" };
const char* const LayerOutputs[] = { "baseColor", "metallic", "specular", "roughness", "emissive", "normal", "ambientOcclusion", "layerHeight" };

const char* const Components = "xyzw";

const UInt32 ProfileValueCount = 4;

bool
IsOneOf( const CORE::CString& name, const char* const* names, size_t count )
{
    for ( size_t i=0; i<count; ++i )
        if ( name == names[ i ] )
            return true;
    return false;
}

CORE::CString
Attribute( const TGraph::SNode& node, const char* name )
{
    return node.attributes.GetAttributeValueOrChildValueByName( name ).AsString();
}

/** A number that every shading language reads as a float */
CORE::CString
Number( Float32 value )
{
    CORE::CString text = CORE::Float32ToRoundTripString( value );
    if ( text.HasChar( '.' ) < 0 && text.HasChar( 'e' ) < 0 )
        text += ".0";
    return value < 0.0f ? "( " + text + " )" : text;
}

CORE::CString
TypeName( UInt32 width )
{
    return width > 1 ? "float" + CORE::ToString( width ) : CORE::CString( "float" );
}

CORE::CString
Vector( const Float32* values, UInt32 width )
{
    if ( 1 == width )
        return Number( values[ 0 ] );
    CORE::CString text = TypeName( width ) + "( ";
    for ( UInt32 c=0; c<width; ++c )
        text += ( c > 0 ? ", " : "" ) + Number( values[ c ] );
    return text + " )";
}

CORE::CString
Call( const char* function, const CORE::CString& a )
{
    return CORE::CString( function ) + "( " + a + " )";
}

CORE::CString
Call( const char* function, const CORE::CString& a, const CORE::CString& b )
{
    return CORE::CString( function ) + "( " + a + ", " + b + " )";
}

CORE::CString
Call( const char* function, const CORE::CString& a, const CORE::CString& b, const CORE::CString& c )
{
    return CORE::CString( function ) + "( " + a + ", " + b + ", " + c + " )";
}

CORE::CString
Infix( const CORE::CString& a, const char* op, const CORE::CString& b )
{
    return a + " " + op + " " + b;
}

/** The components from 'offset' of a float4 value */
CORE::CString
Swizzle( UInt32 offset, UInt32 width )
{
    CORE::CString text;
    if ( 4 != width )
    {
        text = ".";
        for ( UInt32 c=0; c<width; ++c )
            text += Components[ offset + c ];
    }
    return text;
}

CORE::CString
NodeName( Int32 id )
{
    return "gucefN" + CORE::ToString( id );
}

/** The three dot products of the rows of a matrix of the pass data and a vector */
CORE::CString
Rows( const char* matrix, const CORE::CString& vector )
{
    CORE::CString text = "float3( ";
    for ( UInt32 row=0; row<3; ++row )
        text += CORE::CString( row > 0 ? ", " : "" ) + "dot( passBuf." + matrix + CORE::ToString( row ) + ".xyz, " + vector + " )";
    return text + " )";
}

CORE::CString
Translation( const char* matrix )
{
    const CORE::CString name = CORE::CString( "passBuf." ) + matrix;
    return "float3( " + name + "0.w, " + name + "1.w, " + name + "2.w )";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphPieceWriter::CMaterialGraphPieceWriter( void )
    : m_plan( GUCEF_NULL )
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

CMaterialGraphPieceWriter::~CMaterialGraphPieceWriter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::Clear( void )
{GUCEF_TRACE;

    m_plan = GUCEF_NULL;
    for ( UInt32 i=0; i<TEXT_COUNT; ++i )
    {
        m_texts[ i ].Clear();
        m_needs[ i ] = 0;
        m_usesValues[ i ] = false;
        m_usesParticleRandom[ i ] = false;
    }
    m_usesNoise = m_usesUnityNoise = m_usesColour = m_usesWind = false;
    m_isLayer = m_hasClearCoat = m_isAnisotropic = m_hasTangent = false;
    m_isTangentSpace = true;
    m_model = MODEL_LIT;
    m_isUnlit = m_isMasked = m_hasOpacity = m_hasOffset = m_hasOcclusion = false;
    m_readsScene = m_readsSurface = m_hasCube = m_hasRefraction = m_hasVertexTextures = m_usesFaces = false;
    m_normalSpace = 0;
    m_customUvs = 0;
    m_valueBlockSize = 0;
    m_textureSizeCount = 0;
    m_textureSizeOffsets.clear();
    m_refusedNodes.clear();
    m_ignoredOutputs.clear();
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphPieceWriter::TNameVector&
CMaterialGraphPieceWriter::GetRefusedNodes( void ) const
{GUCEF_TRACE;

    return m_refusedNodes;
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphPieceWriter::TNameVector&
CMaterialGraphPieceWriter::GetIgnoredOutputs( void ) const
{GUCEF_TRACE;

    return m_ignoredOutputs;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialGraphPieceWriter::GetVertexText( void ) const
{GUCEF_TRACE;

    return m_texts[ TEXT_VERTEX ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialGraphPieceWriter::GetPixelText( void ) const
{GUCEF_TRACE;

    return m_texts[ TEXT_PIXEL ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialGraphPieceWriter::GetCasterText( void ) const
{GUCEF_TRACE;

    return m_texts[ TEXT_CASTER ];
}

/*-------------------------------------------------------------------------*/

Ogre::PbsTextureTypes
CMaterialGraphPieceWriter::GetTextureSlot( const TPlan& plan, UInt32 index )
{GUCEF_TRACE;

    return IsCubeInCubeSlot( plan, index ) ? Ogre::PBSM_REFLECTION : TextureSlots[ index < MaxTextures ? index : 0 ].type;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::IsCubeInCubeSlot( const TPlan& plan, UInt32 index )
{GUCEF_TRACE;

    // the slot of the environment map is there for pixel shaders with lights
    const TPlan::TTextureVector& textures = plan.GetTextures();
    for ( UInt32 i=0; i<textures.size() && i<=index; ++i )
        if ( "cube" == textures[ i ].kind && !textures[ i ].inOpacityMask && !textures[ i ].inVertexOutputs )
            return i == index;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::HasVertexTextures( void ) const
{GUCEF_TRACE;

    return m_hasVertexTextures;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraphPieceWriter::GetValueSize( void ) const
{GUCEF_TRACE;

    return m_valueBlockSize + m_textureSizeCount + ( MODEL_SUBSURFACEPROFILE == m_model ? ProfileValueCount : 0 );
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraphPieceWriter::GetProfileOffset( void ) const
{GUCEF_TRACE;

    return MODEL_SUBSURFACEPROFILE == m_model ? (Int32) ( m_valueBlockSize + m_textureSizeCount ) : -1;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::HasClearCoat( void ) const
{GUCEF_TRACE;

    return m_hasClearCoat;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraphPieceWriter::GetTextureSizeOffset( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_textureSizeOffsets.size() ? m_textureSizeOffsets[ index ] : -1;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::Refuse( Int32 node, const char* reason )
{GUCEF_TRACE;

    m_refusedNodes.push_back( "node " + CORE::ToString( node ) + " (" + m_plan->GetGraph().nodes[ node ].op + "): " + reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::Operand( Int32 id, UInt32 width ) const
{GUCEF_TRACE;

    const UInt32 own = m_plan->GetGraph().nodes[ id ].width;
    Float32 value[ 4 ];
    if ( m_plan->GetConstant( id, value ) )
    {
        if ( 1 == own )
            value[ 1 ] = value[ 2 ] = value[ 3 ] = value[ 0 ];
        return Vector( value, width );
    }
    const CORE::CString name = NodeName( id );
    if ( own == width || 1 != own )
        return name;
    CORE::CString text = TypeName( width ) + "( ";
    for ( UInt32 c=0; c<width; ++c )
        text += ( c > 0 ? ", " : "" ) + name;
    return text + " )";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::In( Int32 id, UInt32 index ) const
{GUCEF_TRACE;

    const Int32 operand = m_plan->GetGraph().nodes[ id ].in[ index ];
    return Operand( operand, m_plan->GetGraph().nodes[ operand ].width );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::ToSource( const CORE::CString& name, bool isPosition ) const
{GUCEF_TRACE;

    const TGraph& graph = m_plan->GetGraph();
    CORE::CString text = name;
    if ( !graph.HasIdentityAxes() )
        text = "float3( dot( " + Vector( graph.sourceAxes, 3 ) + ", " + name + " ), dot( " + Vector( graph.sourceAxes + 3, 3 ) + ", " + name + " ), dot( " + Vector( graph.sourceAxes + 6, 3 ) + ", " + name + " ) )";
    return isPosition && 1.0f != graph.unitsPerMetre ? "( " + text + " * " + Number( graph.unitsPerMetre ) + " )" : text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::ToEngine( const CORE::CString& name, bool isPosition ) const
{GUCEF_TRACE;

    const TGraph& graph = m_plan->GetGraph();
    CORE::CString text = name;
    if ( !graph.HasIdentityAxes() )
        text = "GucefGraphMul( " + Vector( graph.sourceAxes, 3 ) + ", " + Vector( graph.sourceAxes + 3, 3 ) + ", " + Vector( graph.sourceAxes + 6, 3 ) + ", " + name + " )";
    return isPosition && 1.0f != graph.unitsPerMetre ? "( " + text + " / " + Number( graph.unitsPerMetre ) + " )" : text;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::HasOutput( const char* name ) const
{GUCEF_TRACE;

    return m_plan->GetGraph().outputs.end() != m_plan->GetGraph().outputs.find( name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::GetOutput( const char* name, UInt32 width, const char* defaultValue ) const
{GUCEF_TRACE;

    const GUCEF::map< CORE::CString, Int32 >::const_iterator i = m_plan->GetGraph().outputs.find( name );
    return i != m_plan->GetGraph().outputs.end() ? Operand( (*i).second, width ) : CORE::CString( defaultValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::GetSurfaceOutput( const char* name, UInt32 width, const char* defaultValue ) const
{GUCEF_TRACE;

    // an output that is ignored has no nodes in the text
    return IsSurfaceOutput( name ) ? GetOutput( name, width, defaultValue ) : CORE::CString( defaultValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::GetTextureArguments( Int32 texture ) const
{GUCEF_TRACE;

    if ( m_isLayer )
        return "gucefLayerTexture" + CORE::ToString( texture ) + ", gucefLayerSampler" + CORE::ToString( texture );
    const CORE::CString property = TextureSlots[ texture ].property;
    return "textureMaps@value( " + property + "_idx ), samplerState@value( " + property + "_sampler )";
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraphPieceWriter::NeedTextureSize( Int32 texture )
{GUCEF_TRACE;

    if ( m_textureSizeOffsets[ texture ] < 0 )
        m_textureSizeOffsets[ texture ] = (Int32) ( m_valueBlockSize + m_textureSizeCount++ );
    return m_textureSizeOffsets[ texture ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMaterialGraphPieceWriter::GetTextureSlice( EText text, Int32 texture )
{GUCEF_TRACE;

    if ( TEXT_VERTEX == text )
    {
        // the vertex shader does not have the material in shadow maps, but it has its values
        m_usesValues[ text ] = true;
        return "readOnlyFetch( gucefParameterBuf, int( gucefParameterOffset + " + CORE::ToString( NeedTextureSize( texture ) ) + "u ) ).z";
    }
    return m_isLayer ? "gucefLayerSlice" + CORE::ToString( texture ) : CORE::CString( TextureSlots[ texture ].index );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::GetSampleExpression( EText text, Int32 id, CORE::CString& preamble, CORE::CString& expression )
{GUCEF_TRACE;

    const TGraph::SNode& node = m_plan->GetGraph().nodes[ id ];
    const Int32 texture = m_plan->GetTextureOfNode( id );
    if ( texture < 0 || (UInt32) texture >= MaxTextures )
    {
        Refuse( id, "there is no slot for the texture" );
        return false;
    }
    const CORE::CString kind = m_plan->GetTextures()[ texture ].kind;
    if ( ( "cube" == kind ) != ( TGraph::OP_SAMPLECUBE == TGraph::FindOp( node.op ) ) )
    {
        Refuse( id, "the texture is not of the kind that the node samples" );
        return false;
    }
    m_hasVertexTextures = m_hasVertexTextures || TEXT_VERTEX == text;
    const CORE::CString mip = Attribute( node, "mip" );
    if ( "cube" == kind )
    {
        const bool hasLevel = "level" == mip && node.in.size() > 2;
        if ( m_isLayer || !IsCubeInCubeSlot( *m_plan, texture ) )
        {
            // the six faces are the slices of the texture in the slot
            const CORE::CString face = NodeName( id ) + "F";
            const CORE::CString direction = NodeName( id ) + "D";
            m_usesFaces = true;
            preamble += "float3 " + direction + " = " + In( id, 1 ) + ";\n";
            preamble += "GucefGraphFace " + face + " = GucefGraphCubeFace( " + direction + ", " + ( hasLevel ? CORE::CString( "float3( 0.0, 0.0, 0.0 ), float3( 0.0, 0.0, 0.0 )" ) : "OGRE_ddx( " + direction + " ), OGRE_ddy( " + direction + " )" ) + " );\n";
            const CORE::CString place = GetTextureArguments( texture ) + ", " + face + ".uv, float( " + GetTextureSlice( text, texture ) + " ) + " + face + ".slice, ";
            expression = hasLevel ? "OGRE_SampleArray2DLevel( " + place + In( id, 2 ) + " )" : "OGRE_SampleArray2DGrad( " + place + face + ".dx, " + face + ".dy )";
            return true;
        }
        m_hasCube = true;
        expression = ( hasLevel ? "OGRE_SampleLevel( " : "OGRE_Sample( " ) + CORE::CString( "texEnvProbeMap, samplerState@value( envMapRegSampler ), " ) + In( id, 1 ) + ( hasLevel ? ", " + In( id, 2 ) : CORE::CString() ) + " )";
        return true;
    }
    // the third coordinate is the slice of a texture that is alone in its array
    const bool hasSlice = 3 == m_plan->GetGraph().nodes[ node.in[ 1 ] ].width;
    CORE::CString uv = In( id, 1 );
    CORE::CString slice = GetTextureSlice( text, texture );
    if ( hasSlice )
    {
        const CORE::CString place = NodeName( id ) + "P";
        preamble += "float3 " + place + " = " + uv + ";\n";
        uv = place + ".xy";
        slice = "float( " + slice + " ) + max( floor( " + place + ".z + 0.5 ), 0.0 )";
    }
    const CORE::CString arguments = GetTextureArguments( texture ) + ", " + uv + ", " + slice;
    if ( "level" == mip && node.in.size() > 2 )
        expression = "OGRE_SampleArray2DLevel( " + arguments + ", " + In( id, 2 ) + " )";
    else
    if ( "grad" == mip && node.in.size() > 3 )
        expression = "OGRE_SampleArray2DGrad( " + arguments + ", " + In( id, 2 ) + ", " + In( id, 3 ) + " )";
    else
    if ( "bias" == mip && node.in.size() > 2 )
    {
        // no macro of OgreNext takes a bias: the derivatives scaled by it give the same level
        const CORE::CString scale = " * exp2( " + In( id, 2 ) + " )";
        expression = "OGRE_SampleArray2DGrad( " + arguments + ", OGRE_ddx( " + uv + " )" + scale + ", OGRE_ddy( " + uv + " )" + scale + " )";
    }
    else
        expression = "OGRE_SampleArray2D( " + arguments + " )";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::GetSceneExpression( EText text, Int32 id, CORE::CString& preamble, CORE::CString& expression )
{GUCEF_TRACE;

    const TGraph& graph = m_plan->GetGraph();
    const TGraph::SNode& node = graph.nodes[ id ];
    if ( TEXT_PIXEL != text || !m_hasOpacity )
    {
        Refuse( id, "the opaque scene is there for the surfaces that are drawn after it" );
        return false;
    }
    const bool isFade = "depthFade" == node.op;
    const Int32 sceneTexture = "sceneTexture" == node.op ? node.attributes.GetAttributeValueOrChildValueByName( "id" ).AsInt32( -1 ) : ( "sceneColor" == node.op ? 0 : 1 );
    if ( sceneTexture < 0 || sceneTexture > 6 )
    {
        Refuse( id, "the scene has the textures 0, its colour, 1, its depth, 2, its normal, 3, its ambient occlusion, 4, its base colour, 5, its metalness, roughness and reflectance, and 6, the normal of its materials" );
        return false;
    }
    m_readsScene = true;
    // the coordinates of a graph count from the bottom of the picture
    CORE::CString uv = "float2( gucefPixelPos.x / passBuf.gucefGraphViewport.x, 1.0 - gucefPixelPos.y / passBuf.gucefGraphViewport.y )";
    if ( !isFade && !node.in.empty() )
    {
        const CORE::CString given = Operand( node.in[ 0 ], 2 );
        uv = "float2( ( " + given + " ).x, 1.0 - ( " + given + " ).y )";
    }
    if ( 0 == sceneTexture )
    {
        const CORE::CString colour = "( @insertpiece( GucefScene_colourBegin )" + uv + " @insertpiece( GucefScene_colourEnd ) )";
        expression = 4 == node.width ? "float4( " + colour + ".xyz, 1.0 )" : colour + ( 3 == node.width ? ".xyz" : ( 2 == node.width ? ".xy" : ".x" ) );
        return true;
    }
    if ( 2 == sceneTexture )
    {
        const CORE::CString normal = NodeName( id ) + "E";
        preamble += "float3 " + normal + ";\n{\nfloat2 gucefSceneAt = " + uv + ";\nfloat3 gucefSceneNormal = float3( 0.0, 0.0, 1.0 );\n@insertpiece( GucefScene_normal )\n" +
                    normal + " = " + Rows( "gucefGraphInvView", "gucefSceneNormal" ) + ";\n}\n";
        expression = "float4( " + ToSource( normal, false ) + ", 1.0 )";
        return true;
    }
    if ( 3 == sceneTexture )
    {
        expression = "float4( @insertpiece( GucefScene_occlusionBegin )" + uv + " @insertpiece( GucefScene_occlusionEnd ), 0.0, 0.0, 1.0 )";
        return true;
    }
    if ( sceneTexture > 3 )
    {
        m_readsSurface = true;
        const CORE::CString value = NodeName( id ) + "S";
        preamble += "float4 " + value + " = @insertpiece( GucefScene_surfaceBegin )" + uv + " @insertpiece( GucefScene_surfaceEnd );\n";
        if ( 6 == sceneTexture )
        {
            preamble += "float3 " + value + "N = GucefGraphUnfoldedNormal( " + value + ".zw );\n";
            expression = "float4( " + ToSource( value + "N", false ) + ", 1.0 )";
        }
        else
            expression = "float4( GucefGraphUnpackBytes( " + value + ( 4 == sceneTexture ? ".x, true ), 1.0 )" : ".y, false ), 1.0 )" );
        return true;
    }
    const CORE::CString scale = Number( graph.unitsPerMetre );
    const CORE::CString depth = "@insertpiece( GucefScene_depthBegin )" + uv + " @insertpiece( GucefScene_depthEnd )";
    if ( isFade )
        expression = In( id, 0 ) + " * saturate( ( " + depth + " + dot( passBuf.gucefGraphView2, float4( gucefWorldPos, 1.0 ) ) ) * " + scale + " / max( " + In( id, 1 ) + ", 1e-5 ) )";
    else
        expression = 1 == node.width ? depth + " * " + scale : TypeName( node.width ) + "( " + depth + " * " + scale + ( 4 == node.width ? ", 0.0, 0.0, 1.0 )" : ( 3 == node.width ? ", 0.0, 0.0 )" : ", 0.0 )" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::GetPomExpression( Int32 id, CORE::CString& preamble, CORE::CString& expression )
{GUCEF_TRACE;

    const TGraph::SNode& node = m_plan->GetGraph().nodes[ id ];
    const Int32 texture = m_plan->GetTextureOfNode( id );
    if ( texture < 0 || "2d" != m_plan->GetTextures()[ texture ].kind )
    {
        Refuse( id, "the texture is not of the kind 2d" );
        return false;
    }
    Int32 channel = node.attributes.GetAttributeValueOrChildValueByName( "channel" ).AsInt32( 0 );
    channel = channel < 0 ? 0 : ( channel > 3 ? 3 : channel );
    const CORE::CString outputs = Attribute( node, "outputs" );
    const bool isShadow = "shadow" == outputs;
    const bool isDepth = "pixelDepthOffset" == outputs;

    // the text of a loop needs the texture itself, which the shading languages pass to functions in different ways
    const CORE::CString n = NodeName( id );
    const CORE::CString sample = "OGRE_SampleArray2DGrad( " + GetTextureArguments( texture ) + ", ";
    const CORE::CString sampleEnd = ", " + GetTextureSlice( TEXT_PIXEL, texture ) + ", " + n + "Dx, " + n + "Dy )." + Components[ channel ];
    const CORE::CString result = isShadow || isDepth ? CORE::CString( "float " ) : CORE::CString( "float2 " );
    preamble += result + n + "R = " + ( isShadow ? CORE::CString( "1.0" ) : ( isDepth ? CORE::CString( "0.0" ) : In( id, 1 ) ) ) + ";\n{\n";
    preamble += "float2 " + n + "Uv = " + In( id, 1 ) + ";\n";
    preamble += "float2 " + n + "Dx = OGRE_ddx( " + n + "Uv );\nfloat2 " + n + "Dy = OGRE_ddy( " + n + "Uv );\n";
    preamble += "float3 " + n + "V = GucefGraphNormalize( passBuf.gucefGraphCamera.xyz - gucefWorldPos );\n";
    preamble += "float3 " + n + "T = GucefGraphNormalize( gucefTangent - gucefNormal * dot( gucefNormal, gucefTangent ) );\n";
    preamble += "float3 " + n + "B = cross( gucefNormal, " + n + "T ) * gucefReflection;\n";
    preamble += "float3 " + n + "Vt = float3( dot( " + n + "V, " + n + "T ), dot( " + n + "V, " + n + "B ), dot( " + n + "V, gucefNormal ) );\n";
    preamble += "if( " + n + "Vt.z > 1e-4 )\n{\n";
    preamble += "int " + n + "Steps = max( int( " + In( id, 4 ) + " + ( " + In( id, 3 ) + " - " + In( id, 4 ) + " ) * saturate( " + n + "Vt.z ) + 0.5 ), 1 );\n";
    preamble += "float " + n + "Height = " + In( id, 2 ) + ";\n";
    preamble += "float2 " + n + "Dir = " + n + "Vt.xy * ( -" + n + "Height / " + n + "Vt.z );\n";
    preamble += "float " + n + "Base = 1.0 - " + In( id, 5 ) + ";\n";
    preamble += "float " + n + "S0 = 0.0;\nfloat " + n + "H0 = 0.0;\nfloat " + n + "Hit = 1.0;\n";
    preamble += "for( int i = 0; i <= " + n + "Steps; ++i )\n{\n";
    preamble += "float s = float( i ) / float( " + n + "Steps );\n";
    preamble += "float h = " + sample + n + "Uv + " + n + "Dir * ( s - " + n + "Base )" + sampleEnd + ";\n";
    preamble += "if( i > 0 && s >= 1.0 - h )\n{\n";
    preamble += "float d0 = " + n + "S0 - ( 1.0 - " + n + "H0 );\nfloat d = d0 - ( s - ( 1.0 - h ) );\n";
    preamble += n + "Hit = " + n + "S0 + ( s - " + n + "S0 ) * ( abs( d ) > 1e-8 ? d0 / d : 1.0 );\nbreak;\n}\n";
    preamble += n + "S0 = s;\n" + n + "H0 = h;\n}\n";
    if ( isDepth )
        preamble += n + "R = ( " + n + "Hit - " + n + "Base ) * " + n + "Height / " + n + "Vt.z;\n";
    else
    if ( !isShadow )
        preamble += n + "R = " + n + "Uv + " + n + "Dir * ( " + n + "Hit - " + n + "Base );\n";
    else
    {
        preamble += "float3 " + n + "L = GucefGraphNormalize( passBuf.gucefGraphSun.xyz );\n";
        preamble += n + "L = float3( dot( " + n + "L, " + n + "T ), dot( " + n + "L, " + n + "B ), dot( " + n + "L, gucefNormal ) );\n";
        preamble += "if( " + n + "L.z <= 1e-4 )\n" + n + "R = 0.0;\nelse\n{\n";
        preamble += "float2 " + n + "UvHit = " + n + "Uv + " + n + "Dir * ( " + n + "Hit - " + n + "Base );\n";
        preamble += "float " + n + "Start = 1.0 - " + n + "Hit;\nfloat " + n + "O = 0.0;\n";
        preamble += "for( int j = 1; j <= " + n + "Steps; ++j )\n{\n";
        preamble += "float f = float( j ) / float( " + n + "Steps );\nfloat rise = ( 1.0 - " + n + "Start ) * f;\n";
        preamble += "float h = " + sample + n + "UvHit + " + n + "L.xy * ( " + n + "Height * rise / " + n + "L.z )" + sampleEnd + ";\n";
        preamble += n + "O = max( " + n + "O, ( h - ( " + n + "Start + rise ) ) * ( 1.0 - f ) );\n}\n";
        preamble += n + "R = 1.0 - saturate( " + n + "O * 8.0 );\n}\n";
    }
    preamble += "}\n}\n";
    expression = n + "R";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::GetTransformExpression( Int32 id, CORE::CString& preamble, CORE::CString& expression ) const
{GUCEF_TRACE;

    const TGraph::SNode& node = m_plan->GetGraph().nodes[ id ];
    const bool isPosition = "position" == Attribute( node, "kind" );
    const CORE::CString from = Attribute( node, "from" );
    const CORE::CString to = Attribute( node, "to" );
    const CORE::CString v = NodeName( id ) + "V";
    const CORE::CString w = NodeName( id ) + "W";

    // through the world in the axes and the metres of the engine
    CORE::CString world;
    preamble += "float3 " + v + " = " + In( id, 0 ) + ";\n";
    if ( "tangent" == from )
        world = "GucefGraphMul( gucefTangent, gucefBitangent, gucefNormal, " + v + " )";
    else
    if ( "local" == from || "instance" == from )
        world = "GucefGraphMul( gucefObjectX, gucefObjectY, gucefObjectZ, " + ToEngine( v, isPosition ) + " )" + ( isPosition ? " + gucefObjectPos" : "" );
    else
    if ( "view" == from )
    {
        const CORE::CString scale = Number( m_plan->GetGraph().unitsPerMetre );
        world = Rows( "gucefGraphInvView", isPosition ? "( " + v + " / " + scale + " )" : v ) + ( isPosition ? " + " + Translation( "gucefGraphInvView" ) : CORE::CString() );
    }
    else
        world = ToEngine( v, isPosition ) + ( "camera" == from && isPosition ? " + passBuf.gucefGraphCamera.xyz" : "" );
    preamble += "float3 " + w + " = " + world + ";\n";

    // a vector in the frame of the tangents or of the view has no axes of the source
    if ( "tangent" == to )
        expression = "float3( dot( " + w + ", gucefTangent ), dot( " + w + ", gucefBitangent ), dot( " + w + ", gucefNormal ) )";
    else
    if ( "local" == to || "instance" == to )
    {
        preamble += w + " = GucefGraphSolve( gucefObjectX, gucefObjectY, gucefObjectZ, " + w + ( isPosition ? " - gucefObjectPos" : "" ) + " );\n";
        expression = ToSource( w, isPosition );
    }
    else
    if ( "view" == to )
        expression = isPosition ? "( " + Rows( "gucefGraphView", w ) + " + " + Translation( "gucefGraphView" ) + " ) * " + Number( m_plan->GetGraph().unitsPerMetre ) : Rows( "gucefGraphView", w );
    else
    {
        if ( "camera" == to && isPosition )
            preamble += w + " -= passBuf.gucefGraphCamera.xyz;\n";
        expression = ToSource( w, isPosition );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::GetExpression( EText text, Int32 id, CORE::CString& preamble, CORE::CString& expression )
{GUCEF_TRACE;

    const TGraph::SNode& node = m_plan->GetGraph().nodes[ id ];
    const UInt32 w = node.width;
    const Float32 scale = m_plan->GetGraph().unitsPerMetre;
    CORE::CString a, b, c;
    if ( !node.in.empty() ) a = Operand( node.in[ 0 ], w );
    if ( node.in.size() > 1 ) b = Operand( node.in[ 1 ], w );
    if ( node.in.size() > 2 ) c = Operand( node.in[ 2 ], w );
    const CORE::CString engine = NodeName( id ) + "E";

    switch ( TGraph::FindOp( node.op ) )
    {
        case TGraph::OP_PARAM :
        case TGraph::OP_COLLECTIONPARAM :
        {
            const TPlan::SValue* value = m_plan->FindValueOfNode( id );
            if ( GUCEF_NULL == value )
            {
                Refuse( id, "the value is not in the plan" );
                return false;
            }
            m_usesValues[ text ] = true;
            expression = "readOnlyFetch( gucefParameterBuf, int( gucefParameterOffset + " + CORE::ToString( value->offset / 4 ) + "u ) )" + Swizzle( value->offset % 4, w );
            return true;
        }

        // the inputs of the scene
        case TGraph::OP_TEXCOORD :
        {
            const Int32 set = node.attributes.GetAttributeValueOrChildValueByName( "set" ).AsInt32( 0 );
            expression = "gucefUv" + CORE::ToString( set < 0 ? 0 : ( set > 7 ? 7 : set ) );
            return true;
        }
        case TGraph::OP_VERTEXCOLOR : expression = "gucefColour"; return true;
        case TGraph::OP_TIME :
        {
            const CORE::CString kind = Attribute( node, "kind" );
            const Float32 period = node.attributes.GetAttributeValueOrChildValueByName( "period" ).AsFloat32( 0.0f );
            expression = "game" == kind ? "passBuf.gucefGraphTime.y" : ( "delta" == kind ? "passBuf.gucefGraphTime.z" : "passBuf.gucefGraphTime.x" );
            if ( "period" == kind && period > 0.0f )
                expression = Call( "GucefGraphFmod", expression, Number( period ) );
            return true;
        }
        case TGraph::OP_WORLDPOSITION :
        {
            const CORE::CString kind = Attribute( node, "kind" );
            preamble += "float3 " + engine + " = " + ( "noOffsets" == kind ? "gucefWorldPosNoOffset" : "gucefWorldPos" ) + ( "cameraRelative" == kind ? " - passBuf.gucefGraphCamera.xyz" : "" ) + ";\n";
            expression = ToSource( engine, true );
            return true;
        }
        case TGraph::OP_DECALPOSITION :
        case TGraph::OP_OBJECTPOSITION :
            if ( "boundsCenter" == Attribute( node, "kind" ) )
            {
                preamble += "float3 " + engine + " = GucefGraphMul( gucefObjectX, gucefObjectY, gucefObjectZ, gucefBoundsCentre ) + gucefObjectPos;\n";
                expression = ToSource( engine, true );
                return true;
            }
            expression = ToSource( "gucefObjectPos", true );
            return true;
        case TGraph::OP_OBJECTBOUNDS :
        {
            // the box in the axes of the world around the turned box of the mesh, then that box in the axes of the source
            const TGraph& graph = m_plan->GetGraph();
            preamble += "float3 " + engine + " = abs( gucefObjectX * gucefBoundsSize.x ) + abs( gucefObjectY * gucefBoundsSize.y ) + abs( gucefObjectZ * gucefBoundsSize.z );\n";
            if ( graph.HasIdentityAxes() )
                expression = engine + " * " + Number( scale );
            else
            {
                Float32 axes[ 9 ];
                for ( UInt32 i=0; i<9; ++i )
                    axes[ i ] = graph.sourceAxes[ i ] < 0.0f ? -graph.sourceAxes[ i ] : graph.sourceAxes[ i ];
                expression = "float3( dot( " + Vector( axes, 3 ) + ", " + engine + " ), dot( " + Vector( axes + 3, 3 ) + ", " + engine + " ), dot( " + Vector( axes + 6, 3 ) + ", " + engine + " ) ) * " + Number( scale );
            }
            return true;
        }
        case TGraph::OP_OBJECTRADIUS :
            expression = "gucefBoundsRadius * sqrt( max( dot( gucefObjectX, gucefObjectX ), max( dot( gucefObjectY, gucefObjectY ), dot( gucefObjectZ, gucefObjectZ ) ) ) ) * " + Number( scale );
            return true;
        case TGraph::OP_OBJECTORIENTATION :
            preamble += "float3 " + engine + " = GucefGraphNormalize( gucefObjectZ );\n";
            expression = ToSource( engine, false );
            return true;
        case TGraph::OP_CAMERAPOSITION : expression = ToSource( "passBuf.gucefGraphCamera.xyz", true ); return true;
        case TGraph::OP_CAMERAVECTOR :
            preamble += "float3 " + engine + " = GucefGraphNormalize( passBuf.gucefGraphCamera.xyz - gucefWorldPos );\n";
            expression = ToSource( engine, false );
            return true;
        case TGraph::OP_VERTEXNORMALWS :
        case TGraph::OP_PIXELNORMALWS : expression = ToSource( "gucefNormal", false ); return true;
        case TGraph::OP_VERTEXTANGENTWS : expression = ToSource( "gucefTangent", false ); return true;
        case TGraph::OP_REFLECTIONVECTORWS :
            preamble += "float3 " + engine + " = GucefGraphNormalize( passBuf.gucefGraphCamera.xyz - gucefWorldPos );\n";
            preamble += engine + " = gucefNormal * ( 2.0 * dot( gucefNormal, " + engine + " ) ) - " + engine + ";\n";
            expression = ToSource( engine, false );
            return true;
        case TGraph::OP_SCREENPOSITION :
            expression = "pixel" == Attribute( node, "kind" ) ? "gucefPixelPos" : "gucefPixelPos / passBuf.gucefGraphViewport.xy";
            return true;
        case TGraph::OP_PIXELDEPTH :
            expression = "-dot( passBuf.gucefGraphView2, float4( gucefWorldPos, 1.0 ) ) * " + Number( scale );
            return true;
        case TGraph::OP_TWOSIDEDSIGN : expression = "gucefFaceSign"; return true;
        case TGraph::OP_PERINSTANCERANDOM : expression = "GucefObjectData2.z"; return true;
        case TGraph::OP_PERINSTANCEFADE : expression = "GucefObjectData2.w"; return true;
        case TGraph::OP_VIEWSIZE : expression = "passBuf.gucefGraphViewport.xy"; return true;
        case TGraph::OP_EXPOSURE : expression = "passBuf.gucefGraphCamera.w"; return true;
        case TGraph::OP_PARTICLECOLOR :
            m_needs[ text ] |= TPlan::NEED_VERTEXCOLOUR;
            expression = "gucefColour";
            return true;
        case TGraph::OP_PARTICLERANDOM :
            m_usesParticleRandom[ text ] = true;
            expression = "gucefParticleRandom";
            return true;
        case TGraph::OP_DYNAMICPARAMETER :
        {
            const Int32 group = node.attributes.GetAttributeValueOrChildValueByName( "group" ).AsInt32( 0 );
            if ( group < 0 || group > 3 )
            {
                Refuse( id, "the record of an object has the values of the groups 0 to 3" );
                return false;
            }
            m_needs[ text ] |= TPlan::NEED_INSTANCE;
            expression = 0 == group ? CORE::CString( "GucefObjectData3" ) : "GucefObjectData" + CORE::ToString( 6 + group );
            return true;
        }
        case TGraph::OP_LIGHTVECTOR :
            preamble += "float3 " + engine + " = GucefGraphNormalize( passBuf.gucefGraphSun.xyz );\n";
            expression = ToSource( engine, false );
            return true;
        case TGraph::OP_SUNDIRECTION : expression = ToSource( "passBuf.gucefGraphSun.xyz", false ); return true;
        case TGraph::OP_SUNILLUMINANCE : expression = "passBuf.gucefGraphSunIlluminance.xyz"; return true;

        // componentwise
        case TGraph::OP_ADD : expression = Infix( a, "+", b ); return true;
        case TGraph::OP_SUB : expression = Infix( a, "-", b ); return true;
        case TGraph::OP_MUL : expression = Infix( a, "*", b ); return true;
        case TGraph::OP_DIV : expression = Infix( a, "/", b ); return true;
        case TGraph::OP_MIN : expression = Call( "min", a, b ); return true;
        case TGraph::OP_MAX : expression = Call( "max", a, b ); return true;
        case TGraph::OP_POW : expression = Call( "GucefGraphPow", a, b ); return true;
        case TGraph::OP_FMOD : expression = Call( "GucefGraphFmod", a, b ); return true;
        case TGraph::OP_ATAN2 : expression = Call( "GucefGraphAtan2", a, b ); return true;
        case TGraph::OP_STEP : expression = Call( "step", a, b ); return true;
        case TGraph::OP_ABS : expression = Call( "abs", a ); return true;
        case TGraph::OP_SIGN : expression = Call( "sign", a ); return true;
        case TGraph::OP_FLOOR : expression = Call( "floor", a ); return true;
        case TGraph::OP_CEIL : expression = Call( "ceil", a ); return true;
        case TGraph::OP_FRAC : expression = Call( "GucefGraphFrac", a ); return true;
        case TGraph::OP_ROUND : expression = Call( "GucefGraphRound", a ); return true;
        case TGraph::OP_SATURATE : expression = Call( "saturate", a ); return true;
        case TGraph::OP_ONEMINUS : expression = "1.0 - " + a; return true;
        case TGraph::OP_NEGATE : expression = "-" + a; return true;
        case TGraph::OP_SQRT : expression = Call( "GucefGraphSqrt", a ); return true;
        case TGraph::OP_RSQRT : expression = Call( "GucefGraphRsqrt", a ); return true;
        case TGraph::OP_EXP : expression = Call( "exp", a ); return true;
        case TGraph::OP_EXP2 : expression = Call( "exp2", a ); return true;
        case TGraph::OP_LOG : expression = Call( "GucefGraphLog", a ); return true;
        case TGraph::OP_LOG2 : expression = Call( "GucefGraphLog2", a ); return true;
        case TGraph::OP_SIN : expression = Call( "sin", a ); return true;
        case TGraph::OP_COS : expression = Call( "cos", a ); return true;
        case TGraph::OP_TAN : expression = Call( "tan", a ); return true;
        case TGraph::OP_ASIN : expression = Call( "GucefGraphAsin", a ); return true;
        case TGraph::OP_ACOS : expression = Call( "GucefGraphAcos", a ); return true;
        case TGraph::OP_ATAN : expression = Call( "atan", a ); return true;
        case TGraph::OP_DDX : expression = Call( "OGRE_ddx", a ); return true;
        case TGraph::OP_DDY : expression = Call( "OGRE_ddy", a ); return true;
        case TGraph::OP_CLAMP : expression = Call( "GucefGraphClamp", a, b, c ); return true;
        case TGraph::OP_LERP : expression = a + " + ( " + b + " - " + a + " ) * " + c; return true;
        case TGraph::OP_SMOOTHSTEP : expression = Call( "GucefGraphSmoothStep", a, b, c ); return true;
        case TGraph::OP_REMAP :
            expression = "GucefGraphRemap( " + a + ", " + b + ", " + c + ", " + Operand( node.in[ 3 ], w ) + ", " + Operand( node.in[ 4 ], w ) + " )";
            return true;
        case TGraph::OP_IF :
            expression = "GucefGraphIf( " + In( id, 0 ) + ", " + In( id, 1 ) + ", " + Number( node.attributes.GetAttributeValueOrChildValueByName( "threshold" ).AsFloat32( 0.0f ) ) +
                         ", " + c + ", " + Operand( node.in[ 3 ], w ) + ", " + Operand( node.in[ 4 ], w ) + " )";
            return true;

        // vectors
        case TGraph::OP_DOT : expression = 1 == m_plan->GetGraph().nodes[ node.in[ 0 ] ].width ? Infix( In( id, 0 ), "*", In( id, 1 ) ) : Call( "dot", In( id, 0 ), In( id, 1 ) ); return true;
        case TGraph::OP_CROSS : expression = Call( "cross", In( id, 0 ), In( id, 1 ) ); return true;
        case TGraph::OP_LENGTH : expression = Call( 1 == m_plan->GetGraph().nodes[ node.in[ 0 ] ].width ? "abs" : "length", In( id, 0 ) ); return true;
        case TGraph::OP_DISTANCE :
            expression = Call( 1 == m_plan->GetGraph().nodes[ node.in[ 0 ] ].width ? "abs" : "length", Infix( In( id, 0 ), "-", In( id, 1 ) ) );
            return true;
        case TGraph::OP_NORMALIZE : expression = 1 == w ? Call( "sign", a ) : Call( "GucefGraphNormalize", a ); return true;
        case TGraph::OP_SWIZZLE :
        {
            Int32 mask[ 4 ];
            const Int32 count = TGraph::ParseSwizzle( Attribute( node, "mask" ), mask );
            const CORE::CString source = In( id, 0 );
            const bool isScalar = 1 == m_plan->GetGraph().nodes[ node.in[ 0 ] ].width;
            CORE::CString text2;
            for ( Int32 k=0; k<count; ++k )
            {
                text2 += k > 0 ? ", " : "";
                if ( mask[ k ] >= 4 )
                    text2 += 4 == mask[ k ] ? "0.0" : "1.0";
                else
                    text2 += isScalar ? source : source + "." + Components[ mask[ k ] ];
            }
            expression = 1 == count ? text2 : TypeName( w ) + "( " + text2 + " )";
            return true;
        }
        case TGraph::OP_APPEND :
        {
            for ( UInt32 k=0; k<node.in.size(); ++k )
                expression += ( k > 0 ? ", " : "" ) + In( id, k );
            expression = TypeName( w ) + "( " + expression + " )";
            return true;
        }
        case TGraph::OP_TRANSFORM : return GetTransformExpression( id, preamble, expression );
        case TGraph::OP_ROTATEABOUTAXIS :
            expression = "GucefGraphRotateAboutAxis( " + In( id, 0 ) + ", " + In( id, 1 ) + ", " + In( id, 2 ) + ", " + In( id, 3 ) + " )";
            return true;

        // textures
        case TGraph::OP_SAMPLE2D :
        case TGraph::OP_SAMPLECUBE : return GetSampleExpression( text, id, preamble, expression );
        case TGraph::OP_TEXTURESIZE :
        {
            const Int32 texture = m_plan->GetTextureOfNode( id );
            if ( texture < 0 )
                break;
            m_usesValues[ text ] = true;
            expression = "readOnlyFetch( gucefParameterBuf, int( gucefParameterOffset + " + CORE::ToString( NeedTextureSize( texture ) ) + "u ) ).xy";
            return true;
        }

        // intrinsics
        case TGraph::OP_NOISE :
        {
            static const char* const functions[ 6 ] = { "simplex", "perlinGradient", "fastGradient", "gradient", "value", "voronoi" };
            const CORE::CDataNode& at = node.attributes;
            Float32 f[ 4 ] = { 3.0f, 1.0f, 1.0f, 0.0f };
            for ( UInt32 k=0; k<6; ++k )
                if ( functions[ k ] == Attribute( node, "function" ) )
                    f[ 0 ] = (Float32) k;
            f[ 1 ] = (Float32) at.GetAttributeValueOrChildValueByName( "quality" ).AsInt32( 1 );
            f[ 2 ] = (Float32) at.GetAttributeValueOrChildValueByName( "levels" ).AsInt32( 1 );
            f[ 3 ] = at.GetAttributeValueOrChildValueByName( "turbulence" ).AsBool( false ) ? 1.0f : 0.0f;
            const Float32 g[ 4 ] = { at.GetAttributeValueOrChildValueByName( "scale" ).AsFloat32( 1.0f ), at.GetAttributeValueOrChildValueByName( "outputMin" ).AsFloat32( 0.0f ),
                                     at.GetAttributeValueOrChildValueByName( "outputMax" ).AsFloat32( 1.0f ), at.GetAttributeValueOrChildValueByName( "levelScale" ).AsFloat32( 2.0f ) };
            const Float32 h[ 4 ] = { at.GetAttributeValueOrChildValueByName( "tiling" ).AsBool( false ) ? 1.0f : 0.0f, at.GetAttributeValueOrChildValueByName( "repeatSize" ).AsFloat32( 512.0f ), 0.0f, 0.0f };
            m_usesNoise = true;
            expression = "GucefGraphNoise( " + In( id, 0 ) + ", " + Vector( f, 4 ) + ", " + Vector( g, 4 ) + ", " + Vector( h, 4 ) + " )";
            return true;
        }
        case TGraph::OP_UNITYGRADIENTNOISE :
            m_usesUnityNoise = true;
            expression = Call( "deterministic" == Attribute( node, "hash" ) ? "GucefGraphUnityGradientNoiseDeterministic" : "GucefGraphUnityGradientNoise", In( id, 0 ), In( id, 1 ) );
            return true;
        case TGraph::OP_UNITYSIMPLENOISE :
            m_usesUnityNoise = true;
            expression = Call( "deterministic" == Attribute( node, "hash" ) ? "GucefGraphUnitySimpleNoiseDeterministic" : "GucefGraphUnitySimpleNoise", In( id, 0 ), In( id, 1 ) );
            return true;
        case TGraph::OP_UNITYVORONOI :
            m_usesUnityNoise = true;
            expression = Call( "GucefGraphUnityVoronoi", In( id, 0 ), In( id, 1 ), In( id, 2 ) );
            return true;
        case TGraph::OP_DITHER : expression = Call( "GucefGraphDither", a, In( id, 1 ) ); return true;
        case TGraph::OP_BLACKBODY : m_usesColour = true; expression = Call( "GucefGraphBlackBody", In( id, 0 ) ); return true;
        case TGraph::OP_SPHEREMASK :
        {
            const UInt32 width = m_plan->GetGraph().nodes[ node.in[ 0 ] ].width;
            expression = "GucefGraphSphereMask( " + In( id, 0 ) + ", " + Operand( node.in[ 1 ], width ) + ", " + In( id, 2 ) + ", " + In( id, 3 ) + " )";
            return true;
        }
        case TGraph::OP_FRESNEL :
            // the angle is the same in the axes of the engine and of the source
            preamble += "float3 " + engine + " = GucefGraphNormalize( passBuf.gucefGraphCamera.xyz - gucefWorldPos );\n";
            expression = "GucefGraphFresnel( " + In( id, 0 ) + ", " + In( id, 1 ) + ", " + ( node.in.size() > 2 ? In( id, 2 ) + ", " + ToSource( engine, false ) : "gucefNormal, " + engine ) + " )";
            return true;
        case TGraph::OP_POM : return GetPomExpression( id, preamble, expression );
        case TGraph::OP_HUESHIFT : m_usesColour = true; expression = Call( "GucefGraphHueShift", In( id, 0 ), In( id, 1 ) ); return true;
        case TGraph::OP_COLOURSPACE :
        {
            Float32 spaces[ 2 ];
            const CORE::CString names[ 2 ] = { Attribute( node, "from" ), Attribute( node, "to" ) };
            for ( UInt32 k=0; k<2; ++k )
                spaces[ k ] = "linear" == names[ k ] ? 1.0f : ( "hsv" == names[ k ] ? 2.0f : 0.0f );
            m_usesColour = true;
            expression = Call( "GucefGraphColourSpace", In( id, 0 ), Number( spaces[ 0 ] ), Number( spaces[ 1 ] ) );
            return true;
        }

        case TGraph::OP_SPEEDTREEWIND :
        {
            // a block that is not there is all 0
            static const Float32 none[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            m_usesWind = true;
            expression = "GucefGraphTreeWind( " + In( id, 0 );
            for ( UInt32 k=1; k<4 + (UInt32) MATERIAL::CMaterialGraphIntrinsics::MaxTreeWindBlocks; ++k )
                expression += ", " + ( k < node.in.size() ? In( id, k ) : Vector( none, 4 ) );
            expression += " )";
            return true;
        }

        case TGraph::OP_SCENEDEPTH :
        case TGraph::OP_SCENECOLOR :
        case TGraph::OP_SCENETEXTURE :
        case TGraph::OP_DEPTHFADE : return GetSceneExpression( text, id, preamble, expression );
        case TGraph::OP_CUSTOM : Refuse( id, m_plan->GetCustomCodeProblem().C_String() ); return false;
        default : break;
    }
    Refuse( id, "the scene has no such input for a surface" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::WriteNodes( EText text, const TNameVector& outputs )
{GUCEF_TRACE;

    TInt32Vector nodes;
    m_plan->GetNodes( outputs, nodes, m_needs[ text ] );
    bool isWritten = true;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const TGraph::SNode& node = m_plan->GetGraph().nodes[ nodes[ n ] ];
        Float32 value[ 4 ];
        if ( "textureObject" == node.op || m_plan->GetConstant( nodes[ n ], value ) )
            continue;
        CORE::CString preamble, expression;
        if ( !GetExpression( text, nodes[ n ], preamble, expression ) )
        {
            isWritten = false;
            continue;
        }
        m_texts[ text ] += preamble + TypeName( node.width ) + " " + NodeName( nodes[ n ] ) + " = " + expression + ";\n";
    }
    return isWritten;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::WriteVertexOutputs( void )
{GUCEF_TRACE;

    CORE::CString& text = m_texts[ TEXT_VERTEX ];
    if ( HasOutput( "positionOS" ) )
    {
        // the place of the vertex in the mesh
        text += "float3 gucefPositionOS = " + GetOutput( "positionOS", 3, "" ) + ";\n";
        text += "gucefOffset += GucefGraphMul( gucefObjectX, gucefObjectY, gucefObjectZ, " + ToEngine( "gucefPositionOS", true ) + " ) + gucefObjectPos - gucefWorldPos;\n";
    }
    if ( HasOutput( "worldPositionOffset" ) )
    {
        text += "float3 gucefOffsetWS = " + GetOutput( "worldPositionOffset", 3, "" ) + ";\n";
        text += "gucefOffset += " + ToEngine( "gucefOffsetWS", true ) + ";\n";
    }
    for ( UInt32 set=0; set<8; ++set )
        if ( 0 != ( m_customUvs & ( 1u << set ) ) )
            text += "float2 gucefCustomUv" + CORE::ToString( set ) + " = " + GetOutput( ( "customizedUV" + CORE::ToString( set ) ).C_String(), 2, "" ) + ";\n";
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::WriteSurface( EText text )
{GUCEF_TRACE;

    CORE::CString& t = m_texts[ text ];
    t += "float gucefSurfaceOpacityMask = " + GetSurfaceOutput( "opacityMask", 1, "1.0" ) + ";\n";
    t += "float gucefSurfaceMaskClip = " + Number( m_plan->GetGraph().opacityMaskClip ) + ";\n";
    if ( TEXT_CASTER == text )
        return;
    t += "float3 gucefSurfaceBaseColor = max( " + GetSurfaceOutput( "baseColor", 3, "float3( 0.0, 0.0, 0.0 )" ) + ", 0.0 );\n";
    t += "float gucefSurfaceMetallic = " + GetSurfaceOutput( "metallic", 1, "0.0" ) + ";\n";
    t += "float gucefSurfaceSpecular = " + GetSurfaceOutput( "specular", 1, "0.5" ) + ";\n";
    t += "float gucefSurfaceRoughness = " + GetSurfaceOutput( "roughness", 1, "0.5" ) + ";\n";
    t += "float3 gucefSurfaceEmissive = " + GetSurfaceOutput( "emissive", 3, "float3( 0.0, 0.0, 0.0 )" ) + ";\n";
    t += "float gucefSurfaceOpacity = saturate( " + GetSurfaceOutput( "opacity", 1, "1.0" ) + " );\n";
    if ( m_hasRefraction )
        t += "float gucefSurfaceRefraction = " + GetSurfaceOutput( "refraction", 1, "1.0" ) + ";\n";
    if ( m_hasClearCoat )
    {
        t += "float gucefSurfaceClearCoat = " + GetSurfaceOutput( "clearCoat", 1, "1.0" ) + ";\n";
        t += "float gucefSurfaceClearCoatRoughness = " + GetSurfaceOutput( "clearCoatRoughness", 1, "0.0" ) + ";\n";
    }
    t += "float gucefSurfaceOcclusion = " + GetSurfaceOutput( "ambientOcclusion", 1, "1.0" ) + ";\n";
    if ( 0 != m_normalSpace )
    {
        t += "float3 gucefSurfaceNormal = " + GetSurfaceOutput( "normal", 3, "" ) + ";\n";
        if ( 2 == m_normalSpace && !m_plan->GetGraph().HasIdentityAxes() )
            t += "gucefSurfaceNormal = " + ToEngine( "gucefSurfaceNormal", false ) + ";\n";
    }
    WriteModel();
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::WriteModel( void )
{GUCEF_TRACE;

    CORE::CString& t = m_texts[ TEXT_PIXEL ];
    if ( m_isAnisotropic )
        t += "float gucefSurfaceAnisotropy = " + GetSurfaceOutput( "anisotropy", 1, "0.0" ) + ";\n";
    if ( m_hasTangent )
    {
        t += "float3 gucefSurfaceTangent = " + GetSurfaceOutput( "tangent", 3, "" ) + ";\n";
        if ( !m_isTangentSpace && !m_plan->GetGraph().HasIdentityAxes() )
            t += "gucefSurfaceTangent = " + ToEngine( "gucefSurfaceTangent", false ) + ";\n";
    }
    if ( MODEL_LIT == m_model )
        return;
    t += "float3 gucefSurfaceSubsurface = " + GetSurfaceOutput( "subsurfaceColor", 3, "float3( 0.0, 0.0, 0.0 )" ) + ";\n";
    t += "float gucefSurfaceCustomData0 = " + GetSurfaceOutput( "customData0", 1, "0.0" ) + ";\n";
    if ( MODEL_SUBSURFACEPROFILE != m_model )
        return;
    t += "float gucefSurfaceThickness = " + GetSurfaceOutput( "thickness", 1, "1.0" ) + ";\n";
    m_usesValues[ TEXT_PIXEL ] = true;
    for ( UInt32 i=0; i<ProfileValueCount; ++i )
        t += "float4 gucefSurfaceProfile" + CORE::ToString( i ) + " = readOnlyFetch( gucefParameterBuf, int( gucefParameterOffset + " + CORE::ToString( GetProfileOffset() + i ) + "u ) );\n";
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::WriteLayerSurface( void )
{GUCEF_TRACE;

    CORE::CString& t = m_texts[ TEXT_PIXEL ];
    t += "gucefLayer.baseColor = max( " + GetSurfaceOutput( "baseColor", 3, "float3( 0.0, 0.0, 0.0 )" ) + ", 0.0 );\n";
    t += "gucefLayer.metallic = " + GetSurfaceOutput( "metallic", 1, "0.0" ) + ";\n";
    t += "gucefLayer.specular = " + GetSurfaceOutput( "specular", 1, "0.5" ) + ";\n";
    t += "gucefLayer.roughness = " + GetSurfaceOutput( "roughness", 1, "0.5" ) + ";\n";
    t += "gucefLayer.emissive = " + GetSurfaceOutput( "emissive", 3, "float3( 0.0, 0.0, 0.0 )" ) + ";\n";
    t += "gucefLayer.occlusion = " + GetSurfaceOutput( "ambientOcclusion", 1, "1.0" ) + ";\n";
    t += "gucefLayer.height = " + GetSurfaceOutput( "layerHeight", 1, "0.5" ) + ";\n";
    if ( 0 == m_normalSpace )
        t += "gucefLayer.normal = float3( 0.0, 0.0, 1.0 );\n";
    else
    if ( 1 == m_normalSpace )
        t += "gucefLayer.normal = " + GetSurfaceOutput( "normal", 3, "" ) + ";\n";
    else
    {
        // the layers are blended in the space of the tangents
        t += "float3 gucefLayerNormal = " + GetSurfaceOutput( "normal", 3, "" ) + ";\n";
        t += "gucefLayerNormal = " + ToEngine( "gucefLayerNormal", false ) + ";\n";
        t += "gucefLayer.normal = float3( dot( gucefLayerNormal, gucefTangent ), dot( gucefLayerNormal, gucefBitangent ), dot( gucefLayerNormal, gucefNormal ) );\n";
        m_needs[ TEXT_PIXEL ] |= TPlan::NEED_NORMAL | TPlan::NEED_TANGENT;
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::SelectModel( void )
{GUCEF_TRACE;

    const TGraph& graph = m_plan->GetGraph();
    m_isUnlit = !m_isLayer && "unlit" == graph.shadingModel;
    for ( size_t i=0; !m_isLayer && i<sizeof( ModelNames ) / sizeof( ModelNames[ 0 ] ); ++i )
        if ( graph.shadingModel == ModelNames[ i ] )
            m_model = (Int32) i + 1;
    const bool isStock = !m_isLayer && !m_isUnlit && MODEL_LIT == m_model;
    m_hasClearCoat = isStock && ( "clearCoat" == graph.shadingModel || HasOutput( "clearCoat" ) );
    m_isAnisotropic = isStock && !m_hasClearCoat && HasOutput( "anisotropy" );
    m_hasTangent = ( m_isAnisotropic || MODEL_HAIR == m_model ) && HasOutput( "tangent" );
    m_isTangentSpace = graph.tangentSpaceNormal;
    m_normalSpace = MODEL_HAIR == m_model || !HasOutput( "normal" ) ? 0 : ( m_isTangentSpace ? 1 : 2 );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::IsSurfaceOutput( const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( m_isLayer )
        return IsOneOf( name, LayerOutputs, sizeof( LayerOutputs ) / sizeof( LayerOutputs[ 0 ] ) );
    if ( "normal" == name )
        return MODEL_HAIR != m_model;
    if ( IsOneOf( name, SurfaceOutputs, sizeof( SurfaceOutputs ) / sizeof( SurfaceOutputs[ 0 ] ) ) )
        return true;
    if ( "refraction" == name )
        return m_hasRefraction;
    if ( "clearCoat" == name || "clearCoatRoughness" == name )
        return m_hasClearCoat;
    if ( "anisotropy" == name )
        return m_isAnisotropic;
    if ( "tangent" == name )
        return m_hasTangent;
    if ( "subsurfaceColor" == name )
        return MODEL_SUBSURFACE == m_model || MODEL_TWOSIDEDFOLIAGE == m_model || MODEL_CLOTH == m_model;
    if ( "customData0" == name )
        return MODEL_CLOTH == m_model || MODEL_HAIR == m_model;
    return "thickness" == name && MODEL_SUBSURFACEPROFILE == m_model;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::Write( const TPlan& plan, CORE::CString& problem )
{GUCEF_TRACE;

    return WritePlan( plan, false, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::WriteLayer( const TPlan& plan, CORE::CString& problem )
{GUCEF_TRACE;

    return WritePlan( plan, true, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphPieceWriter::WritePlan( const TPlan& plan, bool isLayer, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    m_plan = &plan;
    m_isLayer = isLayer;
    const TGraph& graph = plan.GetGraph();
    if ( !graph.domain.IsNULLOrEmpty() && "surface" != graph.domain && "decal" != graph.domain )
    {
        problem = "the graph of the domain '" + graph.domain + "' is not a surface";
        Clear();
        return false;
    }
    SelectModel();
    m_isMasked = !m_isLayer && "masked" == graph.blend;
    m_hasOpacity = !m_isLayer && !m_isMasked && !graph.blend.IsNULLOrEmpty() && "opaque" != graph.blend;
    m_hasRefraction = !m_isLayer && "translucent" == graph.blend && "indexOfRefraction" == graph.refractionMode && HasOutput( "refraction" );
    if ( m_isUnlit && !m_hasRefraction )
        m_normalSpace = 0;
    m_hasOffset = !m_isLayer && ( HasOutput( "worldPositionOffset" ) || HasOutput( "positionOS" ) );
    m_hasOcclusion = !m_isUnlit && HasOutput( "ambientOcclusion" );
    m_valueBlockSize = plan.GetValueBlockSize() / 4;
    m_textureSizeOffsets.assign( plan.GetTextures().size(), -1 );

    // what the surface has
    TNameVector pixelOutputs, vertexOutputs, all;
    plan.GetStageOutputs( TGraph::STAGE_PIXEL, all );
    for ( size_t i=0; i<all.size(); ++i )
        ( IsSurfaceOutput( all[ i ] ) ? pixelOutputs : m_ignoredOutputs ).push_back( all[ i ] );
    if ( !graph.shadingModel.IsNULLOrEmpty() && "defaultLit" != graph.shadingModel && !( "clearCoat" == graph.shadingModel && m_hasClearCoat ) && !m_isUnlit && MODEL_LIT == m_model )
        m_ignoredOutputs.push_back( "shadingModel" );
    if ( m_isMasked && graph.ditherOpacityMask )
        m_ignoredOutputs.push_back( "ditherOpacityMask" );
    plan.GetStageOutputs( TGraph::STAGE_VERTEX, vertexOutputs );
    if ( m_isLayer )
    {
        // the vertices are those of the terrain
        m_ignoredOutputs.insert( m_ignoredOutputs.end(), vertexOutputs.begin(), vertexOutputs.end() );
        vertexOutputs.clear();
    }
    for ( UInt32 set=0; set<8; ++set )
        if ( !m_isLayer && HasOutput( ( "customizedUV" + CORE::ToString( set ) ).C_String() ) )
            m_customUvs |= 1u << set;

    bool isWritten = WriteNodes( TEXT_PIXEL, pixelOutputs );
    if ( m_hasRefraction )
    {
        m_readsScene = true;
        m_needs[ TEXT_PIXEL ] |= TPlan::NEED_SCREENPOSITION;
    }
    if ( m_isMasked )
        isWritten = WriteNodes( TEXT_CASTER, TNameVector( 1, "opacityMask" ) ) && isWritten;
    if ( !vertexOutputs.empty() )
        isWritten = WriteNodes( TEXT_VERTEX, vertexOutputs ) && isWritten;

    UInt32 maskTextures = 0;
    for ( size_t i=0; i<plan.GetTextures().size(); ++i )
        maskTextures += plan.GetTextures()[ i ].inOpacityMask ? 1 : 0;
    if ( plan.GetTextures().size() > MaxTextures || maskTextures > MaxMaskTextures )
    {
        problem = "the graph has " + CORE::ToString( (UInt32) plan.GetTextures().size() ) + " textures and " + CORE::ToString( maskTextures ) + " in its opacity mask: there is room for " +
                  CORE::ToString( (UInt32) MaxTextures ) + " and " + CORE::ToString( (UInt32) MaxMaskTextures );
        isWritten = false;
    }
    else
    if ( !isWritten )
    {
        problem = "the graph has nodes that cannot be written";
        for ( size_t i=0; i<m_refusedNodes.size(); ++i )
            problem += ( i > 0 ? ", " : ": " ) + m_refusedNodes[ i ];
    }
    if ( !isWritten )
    {
        const TNameVector refused = m_refusedNodes;
        Clear();
        m_refusedNodes = refused;
        return false;
    }

    if ( m_isLayer )
    {
        WriteLayerSurface();
        m_texts[ TEXT_PIXEL ] = "{\n" + m_texts[ TEXT_PIXEL ] + "}\n";
    }
    else
        WriteSurface( TEXT_PIXEL );
    if ( m_isMasked )
        WriteSurface( TEXT_CASTER );
    if ( !vertexOutputs.empty() )
        WriteVertexOutputs();
    m_plan = GUCEF_NULL;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphPieceWriter::AddTo( COgreNextMaterialExtension& extension ) const
{GUCEF_TRACE;

    typedef COgreNextMaterialExtension TExtension;
    const bool hasVertex = !m_texts[ TEXT_VERTEX ].IsNULLOrEmpty();
    extension.SetProperty( "gucef_graph", 1 );
    if ( m_usesNoise )
        extension.SetProperty( "gucef_graph_noise", 1 );
    if ( m_usesUnityNoise )
        extension.SetProperty( "gucef_graph_unity_noise", 1 );
    if ( m_usesWind )
        extension.SetProperty( "gucef_graph_wind", 1 );
    if ( m_usesColour )
        extension.SetProperty( "gucef_graph_colour", 1 );
    if ( m_usesFaces )
        extension.SetProperty( "gucef_graph_faces", 1 );
    if ( m_hasVertexTextures )
        extension.SetProperty( "gucef_graph_vs_textures", 1 );
    if ( m_usesValues[ TEXT_VERTEX ] || m_usesValues[ TEXT_PIXEL ] )
        extension.SetProperty( "gucef_parameters", 1, TExtension::PASS_COLOUR );
    if ( m_usesValues[ TEXT_VERTEX ] || m_usesValues[ TEXT_CASTER ] )
        extension.SetProperty( "gucef_parameters", 1, TExtension::PASS_CASTER );
    // the record of an object can name values of its own
    if ( 0 != ( ( m_needs[ TEXT_VERTEX ] | m_needs[ TEXT_PIXEL ] ) & TPlan::NEED_INSTANCE ) || GetValueSize() > 0 )
        extension.SetUsesObjectData( true );
    if ( 0 != ( m_needs[ TEXT_PIXEL ] & TPlan::NEED_SCREENPOSITION ) )
        extension.SetProperty( "hlms_vpos", 1, TExtension::PASS_COLOUR );
    if ( 0 != ( m_needs[ TEXT_CASTER ] & TPlan::NEED_SCREENPOSITION ) )
        extension.SetProperty( "hlms_vpos", 1, TExtension::PASS_CASTER );

    if ( 0 != ( ( m_needs[ TEXT_VERTEX ] | m_needs[ TEXT_PIXEL ] | m_needs[ TEXT_CASTER ] ) & TPlan::NEED_OBJECTBOUNDS ) )
        extension.SetProperty( "gucef_graph_bounds", 1 );
    if ( m_readsScene )
        extension.SetProperty( "gucef_graph_reads_scene", 1, TExtension::PASS_COLOUR );
    if ( m_readsSurface )
        extension.SetProperty( "gucef_graph_reads_surface", 1, TExtension::PASS_COLOUR );
    if ( m_hasRefraction )
        extension.SetProperty( "gucef_graph_refraction", 1, TExtension::PASS_COLOUR );
    if ( m_hasCube )
        extension.SetProperty( "gucef_graph_cube", 1, TExtension::PASS_COLOUR );

    extension.SetProperty( "gucef_graph_ps", 1, TExtension::PASS_COLOUR );
    if ( !m_isLayer )
        extension.SetPiece( Ogre::PixelShader, "GucefGraph_ps_code", m_texts[ TEXT_PIXEL ], TExtension::PASS_COLOUR );
    else
        extension.SetProperty( "gucef_graph_layers", 1, TExtension::PASS_COLOUR );
    if ( m_isMasked )
    {
        extension.SetProperty( "gucef_graph_ps", 1, TExtension::PASS_CASTER );
        extension.SetPiece( Ogre::PixelShader, "GucefGraph_ps_code", m_texts[ TEXT_CASTER ], TExtension::PASS_CASTER );
    }
    if ( m_isMasked || m_hasOpacity )
        extension.SetProperty( "gucef_graph_alpha", 1, TExtension::PASS_COLOUR );
    if ( m_isUnlit )
        extension.SetProperty( "gucef_graph_unlit", 1, TExtension::PASS_COLOUR );
    if ( m_hasOcclusion )
        extension.SetProperty( "gucef_graph_occlusion", 1, TExtension::PASS_COLOUR );
    if ( 0 != m_normalSpace )
        extension.SetProperty( 1 == m_normalSpace || m_isLayer ? "gucef_graph_normal_tangent" : "gucef_graph_normal_world", 1, TExtension::PASS_COLOUR );
    if ( MODEL_LIT != m_model )
        extension.SetProperty( "gucef_shading_model", m_model, TExtension::PASS_COLOUR );
    if ( m_isAnisotropic )
        extension.SetProperty( "gucef_graph_anisotropy", 1, TExtension::PASS_COLOUR );
    if ( m_hasTangent )
        extension.SetProperty( "gucef_graph_tangent", 1, TExtension::PASS_COLOUR );
    if ( m_hasTangent && !m_isTangentSpace )
        extension.SetProperty( "gucef_graph_tangent_world", 1, TExtension::PASS_COLOUR );
    if ( m_isAnisotropic || ( MODEL_LIT != m_model && MODEL_HAIR != m_model ) )
        extension.SetProperty( "gucef_model_surface", 1, TExtension::PASS_COLOUR );
    if ( m_isAnisotropic || MODEL_HAIR == m_model )
        extension.SetProperty( "gucef_model_frame", 1, TExtension::PASS_COLOUR );
    if ( 1 == m_normalSpace || m_isAnisotropic || MODEL_HAIR == m_model || 0 != ( ( m_needs[ TEXT_VERTEX ] | m_needs[ TEXT_PIXEL ] ) & TPlan::NEED_TANGENT ) )
        extension.SetProperty( "gucef_graph_wants_tangents", 1, TExtension::PASS_COLOUR );

    if ( hasVertex )
    {
        extension.SetProperty( "gucef_graph_vs", 1 );
        extension.SetPiece( Ogre::VertexShader, "GucefGraph_vs_code", m_texts[ TEXT_VERTEX ] );
        if ( m_hasOffset )
            extension.SetProperty( "gucef_graph_offset", 1 );
        for ( UInt32 set=0; set<8; ++set )
            if ( 0 != ( m_customUvs & ( 1u << set ) ) )
                extension.SetProperty( "gucef_graph_custom_uv" + CORE::ToString( set ), 1 );
    }

    for ( UInt32 t=0; t<TEXT_COUNT; ++t )
    {
        if ( m_texts[ t ].IsNULLOrEmpty() )
            continue;
        const CORE::CString prefix = TEXT_VERTEX == t ? "gucef_graph_vs_" : "gucef_graph_ps_";
        const UInt32 passes = TEXT_VERTEX == t ? TExtension::PASS_ALL : ( TEXT_PIXEL == t ? TExtension::PASS_COLOUR : TExtension::PASS_CASTER );
        UInt32 needs = m_needs[ t ];
        if ( TEXT_CASTER == t && 0 != ( needs & ( TPlan::NEED_NORMAL | TPlan::NEED_TANGENT ) ) )
            needs |= TPlan::NEED_WORLDPOSITION;
        for ( size_t i=0; i<sizeof( InputProperties ) / sizeof( InputProperties[ 0 ] ); ++i )
            if ( 0 != ( needs & InputProperties[ i ].needs ) )
                extension.SetProperty( prefix + InputProperties[ i ].name, 1, passes );
        for ( UInt32 set=0; set<8; ++set )
            if ( 0 != ( needs & ( TPlan::NEED_UV0 << set ) ) )
                extension.SetProperty( prefix + "uv" + CORE::ToString( set ), 1, passes );
        if ( m_usesValues[ t ] )
            extension.SetProperty( prefix + "parameters", 1, passes );
        if ( m_usesParticleRandom[ t ] )
            extension.SetProperty( prefix + "particle_random", 1, passes );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
