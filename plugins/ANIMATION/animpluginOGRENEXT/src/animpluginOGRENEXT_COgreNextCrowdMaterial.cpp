/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"


#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

#include "animpluginOGRENEXT_COgreNextCrowdMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** What the vertex shaders of the look for dissolving give to the pixels */
const char* const DissolveInterpolants =
    "INTERPOLANT( float3 gucefCrowdPoint, @counter(texcoord) );\n";

/** The vertex in the pose. The rows of the matrices of its bones are added up: of two frames of the clip and, while a change of clips goes on, of two frames of the clip before */
const char* const PoseStart =
    "float4 gucefCrowdPose = GucefObjectData3;\n"
    "float4 gucefCrowdLook = GucefObjectData8;\n"
    "int gucefCrowdFrameSize = int( gucefCrowdLook.w );\n"
    "float4 gucefCrowdX = float4( 0.0, 0.0, 0.0, 0.0 );\n"
    "float4 gucefCrowdY = float4( 0.0, 0.0, 0.0, 0.0 );\n"
    "float4 gucefCrowdZ = float4( 0.0, 0.0, 0.0, 0.0 );\n"
    "int gucefCrowdRow;\n"
    "float2 gucefCrowdWeight;\n";

/** The same position for the stock shader, which takes it from the vertex of the mesh */
const char* const PoseEnd =
    "worldPos.xyz += mul( float4( gucefCrowdPos.xyz - inVs_vertex.xyz, 0.0 ), worldMat ).xyz;\n"
    "#undef inputPos\n"
    "#define inputPos gucefCrowdPos\n";

/** The axes of the QTangent in the pose */
const char* const PoseNormals =
    "float4 gucefCrowdQ = normalize( float4( inVs_qtangent ) );\n"
    "float3 gucefCrowdN = float3( 1.0 - 2.0 * ( gucefCrowdQ.y * gucefCrowdQ.y + gucefCrowdQ.z * gucefCrowdQ.z ), 2.0 * ( gucefCrowdQ.x * gucefCrowdQ.y + gucefCrowdQ.w * gucefCrowdQ.z ), 2.0 * ( gucefCrowdQ.x * gucefCrowdQ.z - gucefCrowdQ.w * gucefCrowdQ.y ) );\n"
    "float3 gucefCrowdT = float3( 2.0 * ( gucefCrowdQ.x * gucefCrowdQ.y - gucefCrowdQ.w * gucefCrowdQ.z ), 1.0 - 2.0 * ( gucefCrowdQ.x * gucefCrowdQ.x + gucefCrowdQ.z * gucefCrowdQ.z ), 2.0 * ( gucefCrowdQ.y * gucefCrowdQ.z + gucefCrowdQ.w * gucefCrowdQ.x ) );\n"
    "gucefCrowdN = normalize( float3( dot( gucefCrowdX.xyz, gucefCrowdN ), dot( gucefCrowdY.xyz, gucefCrowdN ), dot( gucefCrowdZ.xyz, gucefCrowdN ) ) );\n"
    "gucefCrowdT = normalize( float3( dot( gucefCrowdX.xyz, gucefCrowdT ), dot( gucefCrowdY.xyz, gucefCrowdT ), dot( gucefCrowdZ.xyz, gucefCrowdT ) ) );\n"
    "float3 gucefCrowdWorldN = normalize( mul( float4( gucefCrowdN, 0.0 ), worldMat ).xyz );\n"
    "inputNormal = midf3_c( gucefCrowdN );\n";

/** Variables of the stock shader that only some passes have: where they are not, these are written and nothing reads them */
const char* const OptionalNames[ 2 ] = { "worldNorm", "inputTangent" };

const char* const OptionalValues =
    "worldNorm = midf3_c( gucefCrowdWorldN );\n"
    "inputTangent = midf3_c( gucefCrowdT );\n";

const char* const OutlinePush =
    "worldPos.xyz += gucefCrowdWorldN * ( gucefCrowdLook.z * mul( float4( worldPos.xyz, 1.0 ), passBuf.viewProj ).w );\n";

/** The square of a colour of three bytes in one float */
const char* const PixelFunctions =
    "float3 GucefCrowdColour( float bytes )\n"
    "{\n"
    "    float b = floor( bytes / 65536.0 );\n"
    "    float g = floor( ( bytes - b * 65536.0 ) / 256.0 );\n"
    "    float3 c = float3( bytes - b * 65536.0 - g * 256.0, g, b ) / 255.0;\n"
    "    return c * c;\n"
    "}\n";

const char* const DissolveFunctions =
    "float GucefCrowdHash( float3 p )\n"
    "{\n"
    "    p = fract( p * float3( 0.1031, 0.1030, 0.0973 ) );\n"
    "    p += float3( dot( p, p.yzx + 33.33 ), dot( p, p.yzx + 33.33 ), dot( p, p.yzx + 33.33 ) );\n"
    "    return fract( ( p.x + p.y ) * p.z );\n"
    "}\n"
    "float GucefCrowdNoise( float3 p )\n"
    "{\n"
    "    float3 i = floor( p ) + float3( 64.0, 64.0, 64.0 );\n"
    "    float3 f = fract( p );\n"
    "    f = f * f * ( float3( 3.0, 3.0, 3.0 ) - 2.0 * f );\n"
    "    float4 low = float4( GucefCrowdHash( i ), GucefCrowdHash( i + float3( 1.0, 0.0, 0.0 ) ), GucefCrowdHash( i + float3( 0.0, 1.0, 0.0 ) ), GucefCrowdHash( i + float3( 1.0, 1.0, 0.0 ) ) );\n"
    "    float4 high = float4( GucefCrowdHash( i + float3( 0.0, 0.0, 1.0 ) ), GucefCrowdHash( i + float3( 1.0, 0.0, 1.0 ) ), GucefCrowdHash( i + float3( 0.0, 1.0, 1.0 ) ), GucefCrowdHash( i + float3( 1.0, 1.0, 1.0 ) ) );\n"
    "    float4 m = low + ( high - low ) * f.z;\n"
    "    float2 n = m.xy + ( m.zw - m.xy ) * f.y;\n"
    "    return n.x + ( n.y - n.x ) * f.x;\n"
    "}\n";

const char* const DissolvePixels =
    "float gucefCrowdRest = GucefCrowdNoise( inPs.gucefCrowdPoint * GucefObjectData9.x ) - GucefObjectData8.x;\n"
    "if( gucefCrowdRest < 0.0 )\n"
    "    discard;\n";

const char* const TintPixels =
    "pixelData.diffuse.xyz *= midf3_c( float3( 1.0, 1.0, 1.0 ) + ( GucefCrowdColour( GucefObjectData7.x ) - float3( 1.0, 1.0, 1.0 ) ) * GucefObjectData7.y );\n";

const char* const GlowPixels =
    "finalColour += midf3_c( GucefCrowdColour( GucefObjectData7.z ) * GucefObjectData7.w );\n";

/** The edge of what is left glows */
const char* const EdgePixels =
    "finalColour += midf3_c( GucefCrowdColour( GucefObjectData7.z ) * ( max( GucefObjectData7.w, 1.0 ) * 2.0 * max( 1.0 - gucefCrowdRest * 12.0, 0.0 ) ) );\n";

const char* const OutlinePixels =
    "outPs_colour0 = float4( GucefCrowdColour( GucefObjectData8.y ), 1.0 );\n";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension    TExtension;

/** The two attributes that the stock shader has only for skeletons */
const char*
GetAttributes( const CORE::CString& shaderProfile )
{GUCEF_TRACE;

    if ( "hlsl" == shaderProfile )
        return "uint4 blendIndices : BLENDINDICES;\nfloat4 blendWeights : BLENDWEIGHT;\n";
    if ( "metal" == shaderProfile )
        return "uint4 blendIndices [[attribute(VES_BLEND_INDICES)]];\nfloat4 blendWeights [[attribute(VES_BLEND_WEIGHTS)]];\n";
    return "vulkan_layout( OGRE_BLENDINDICES ) in uvec4 blendIndices;\nvulkan_layout( OGRE_BLENDWEIGHT ) in vec4 blendWeights;\n";
}

/*-------------------------------------------------------------------------*/

/** Adds the rows of the four bones of a vertex at the frame 'frame' with the weight 'weight' */
CORE::CString
GetPoseRows( const char* frame, const char* weight )
{GUCEF_TRACE;

    CORE::CString text = CORE::CString( "gucefCrowdRow = int( gucefCrowdPose.w ) + int( " ) + frame + " ) * gucefCrowdFrameSize;\n" +
                         "gucefCrowdWeight = float2( 1.0 - fract( " + frame + " ), fract( " + frame + " ) ) * ( " + weight + " );\n";
    static const char* const rows[ 3 ] = { "gucefCrowdX", "gucefCrowdY", "gucefCrowdZ" };
    for ( UInt32 i=0; i<4; ++i )
    {
        const CORE::CString influence = CORE::ToString( i );
        // most vertices have less than four bones
        text += "if( inVs_blendWeights[" + influence + "] > 0.0 )\n{\n    int bone = gucefCrowdRow + int( inVs_blendIndices[" + influence + "] ) * 3;\n    float2 w = gucefCrowdWeight * inVs_blendWeights[" + influence + "];\n";
        for ( UInt32 r=0; r<3; ++r )
        {
            const CORE::CString place = "bone + " + CORE::ToString( r );
            text += CORE::CString( "    " ) + rows[ r ] + " += readOnlyFetch( gucefParameterBuf, " + place + " ) * w.x + readOnlyFetch( gucefParameterBuf, " + place + " + gucefCrowdFrameSize ) * w.y;\n";
        }
        text += "}\n";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** The text that poses the vertex of a pass */
CORE::CString
GetPoseText( COgreNextCrowdMaterial::ELook look, bool isCaster, bool hasGlobals )
{GUCEF_TRACE;

    CORE::CString text = CORE::CString( PoseStart ) + GetPoseRows( "gucefCrowdPose.x", "1.0 - gucefCrowdPose.z" ) +
                         "if( gucefCrowdPose.z > 0.0 )\n{\n" + GetPoseRows( "gucefCrowdPose.y", "gucefCrowdPose.z" ) + "}\n" +
                         "float4 gucefCrowdVertex = float4( inVs_vertex.xyz, 1.0 );\n"
                         "float4 gucefCrowdPos = float4( dot( gucefCrowdX, gucefCrowdVertex ), dot( gucefCrowdY, gucefCrowdVertex ), dot( gucefCrowdZ, gucefCrowdVertex ), 1.0 );\n";
    // shadow maps without a pixel shader leave no pixels out: the shadow of a character that dissolves shrinks
    if ( isCaster && COgreNextCrowdMaterial::LOOK_DISSOLVING == look )
        text += "gucefCrowdPos.xyz *= 1.0 - gucefCrowdLook.x;\n";
    text += PoseEnd;
    if ( !isCaster )
    {
        text += PoseNormals;
        if ( hasGlobals )
            text += OptionalValues;
        if ( COgreNextCrowdMaterial::LOOK_OUTLINE == look )
            text += OutlinePush;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** Three bytes of the roots of a colour in one float, which has them exactly */
Float32
PackColour( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    const Float32 parts[ 3 ] = { colour.r, colour.g, colour.b };
    UInt32 packed = 0;
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float32 part = parts[ i ] < 0.0f ? 0.0f : ( parts[ i ] > 1.0f ? 1.0f : parts[ i ] );
        packed |= (UInt32) ( sqrtf( part ) * 255.0f + 0.5f ) << ( 8 * i );
    }
    return (Float32) packed;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextCrowdMaterial::COgreNextCrowdMaterial( THlms& hlms, const Ogre::HlmsPbsDatablock& source, const CORE::CString& name )
    : m_hlms( hlms )
{GUCEF_TRACE;

    static const char* const suffixes[ LOOK_COUNT ] = { "/solid", "/dissolving", "/outline" };
    const CORE::CString profile = hlms.getShaderProfile();
    // Metal has no variables outside of functions
    const bool hasGlobals = "metal" != profile;
    const TExtension* sourceExtension = hlms.GetMaterialExtension( source );
    for ( UInt32 l=0; l<LOOK_COUNT; ++l )
    {
        const ELook look = (ELook) l;
        Ogre::HlmsPbsDatablock* datablock = static_cast< Ogre::HlmsPbsDatablock* >( source.clone( ( name + suffixes[ l ] ).STL_String() ) );
        for ( Ogre::uint8 v=0; v<3; ++v )
            datablock->setUserValue( v, source.getUserValue( v ) );
        if ( LOOK_OUTLINE == look )
        {
            Ogre::HlmsMacroblock macroblock = *source.getMacroblock();
            macroblock.mCullMode = Ogre::CULL_ANTICLOCKWISE;
            datablock->setMacroblock( macroblock );
        }

        TExtension extension;
        if ( GUCEF_NULL != sourceExtension )
            extension = *sourceExtension;
        extension.SetUsesObjectData( true );
        extension.SetProperty( "gucef_parameters", 1 );
        extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_attributes", GetAttributes( profile ) );
        if ( hasGlobals )
        {
            const CORE::CString type = "hlsl" == profile ? "static midf3 " : "midf3 ";
            extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_uniformStructDeclaration", type + OptionalNames[ 0 ] + ";\n" + type + OptionalNames[ 1 ] + ";\n", TExtension::PASS_COLOUR );
        }
        extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_preTransform", GetPoseText( look, false, hasGlobals ), TExtension::PASS_COLOUR );
        extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_preTransform", GetPoseText( look, true, hasGlobals ), TExtension::PASS_CASTER );
        extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_functions", CORE::CString( PixelFunctions ) + ( LOOK_DISSOLVING == look ? DissolveFunctions : "" ), TExtension::PASS_COLOUR );
        if ( LOOK_OUTLINE == look )
            extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_posExecution", OutlinePixels, TExtension::PASS_COLOUR );
        else
        {
            extension.SetPiece( Ogre::PixelShader, "custom_ps_posSampleDiffuse", TintPixels, TExtension::PASS_COLOUR );
            extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_preLights", LOOK_DISSOLVING == look ? CORE::CString( GlowPixels ) + EdgePixels : CORE::CString( GlowPixels ), TExtension::PASS_COLOUR );
        }
        if ( LOOK_DISSOLVING == look )
        {
            extension.SetPiece( Ogre::VertexShader, "GucefMaterial_VStoPS", DissolveInterpolants, TExtension::PASS_COLOUR );
            extension.SetPiece( Ogre::PixelShader, "GucefMaterial_VStoPS", DissolveInterpolants, TExtension::PASS_COLOUR );
            extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_posExecution", "outVs.gucefCrowdPoint = inVs_vertex.xyz;\n", TExtension::PASS_COLOUR );
            extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_preExecution", DissolvePixels, TExtension::PASS_COLOUR );
        }
        hlms.SetMaterialExtension( *datablock, extension );
        m_datablocks[ l ] = datablock;
    }
}

/*-------------------------------------------------------------------------*/

COgreNextCrowdMaterial::~COgreNextCrowdMaterial()
{GUCEF_TRACE;

    for ( UInt32 l=0; l<LOOK_COUNT; ++l )
        m_hlms.destroyDatablock( m_datablocks[ l ]->getName() );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPbsDatablock*
COgreNextCrowdMaterial::GetDatablock( ELook look ) const
{GUCEF_TRACE;

    return m_datablocks[ look ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdMaterial::SetPose( TObjectData& data, Float32 frame, Float32 frameBefore, Float32 weightBefore )
{GUCEF_TRACE;

    data.SetUserValue( 0, frame );
    data.SetUserValue( 1, frameBefore );
    data.SetUserValue( 2, weightBefore );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdMaterial::SetFrames( TObjectData& data, UInt32 offset, UInt32 frameSize )
{GUCEF_TRACE;

    data.SetUserValue( 3, (Float32) offset );
    data.SetUserValue( 11, (Float32) frameSize );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdMaterial::SetTint( TObjectData& data, const Ogre::ColourValue& colour, Float32 strength )
{GUCEF_TRACE;

    data.SetUserValue( 4, PackColour( colour ) );
    data.SetUserValue( 5, strength );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdMaterial::SetGlow( TObjectData& data, const Ogre::ColourValue& colour, Float32 strength )
{GUCEF_TRACE;

    data.SetUserValue( 6, PackColour( colour ) );
    data.SetUserValue( 7, strength );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdMaterial::SetDissolve( TObjectData& data, Float32 dissolve, Float32 grain )
{GUCEF_TRACE;

    data.SetUserValue( 8, dissolve );
    data.SetUserValue( 12, grain );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCrowdMaterial::SetOutline( TObjectData& data, const Ogre::ColourValue& colour, Float32 width )
{GUCEF_TRACE;

    data.SetUserValue( 9, PackColour( colour ) );
    data.SetUserValue( 10, width );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
