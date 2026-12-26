/*
 *  assetpluginUNITY: the built-in resources of the Unity editor the importer knows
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

#ifndef GUCEF_CORE_CXXHASH64_H
#include "gucefCORE_CXxHash64.h"
#define GUCEF_CORE_CXXHASH64_H
#endif /* GUCEF_CORE_CXXHASH64_H ? */

#include "assetpluginUNITY_CUnityBuiltins.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CUnityBuiltins::UrpLitShaderGuid = "933532a4fcc9baf4fa0491de14d08ed7";

const Int64 CUnityBuiltins::MaterialMainObjectId;
const Int64 CUnityBuiltins::TextureMainObjectId;
const Int64 CUnityBuiltins::ShaderMainObjectId;
const Int64 CUnityBuiltins::MonoScriptMainObjectId;
const Int64 CUnityBuiltins::PrefabMainObjectId;
const Int64 CUnityBuiltins::AvatarObjectId;
const Int64 CUnityBuiltins::DefaultMaterialId;
const Int64 CUnityBuiltins::DefaultParticleMaterialId;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Adds a vertex: position, normal and UV (Unity's UV: v up; stored with v down as the model keeps them) */
UInt32
AddVertex( ASSETCONVERTER::CAssetSubMesh& subMesh, Float32 px, Float32 py, Float32 pz, Float32 nx, Float32 ny, Float32 nz, Float32 u, Float32 v )
{
    const UInt32 index = (UInt32) ( subMesh.m_positions.size() / 3 );
    subMesh.m_positions.push_back( px ); subMesh.m_positions.push_back( py ); subMesh.m_positions.push_back( pz );
    subMesh.m_normals.push_back( nx ); subMesh.m_normals.push_back( ny ); subMesh.m_normals.push_back( nz );
    subMesh.m_uvSets[ 0 ].push_back( u ); subMesh.m_uvSets[ 0 ].push_back( 1.0f - v );
    return index;
}

/** Adds the triangle so that its right-handed normal, (b - a) x (c - a), points along the normal of its vertices */
void
AddTriangle( ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 a, UInt32 b, UInt32 c )
{
    const Float32* p = &subMesh.m_positions[ 0 ];
    const Float32 e1[ 3 ] = { p[ b*3 ] - p[ a*3 ], p[ b*3+1 ] - p[ a*3+1 ], p[ b*3+2 ] - p[ a*3+2 ] };
    const Float32 e2[ 3 ] = { p[ c*3 ] - p[ a*3 ], p[ c*3+1 ] - p[ a*3+1 ], p[ c*3+2 ] - p[ a*3+2 ] };
    const Float32 n[ 3 ] = { e1[ 1 ] * e2[ 2 ] - e1[ 2 ] * e2[ 1 ], e1[ 2 ] * e2[ 0 ] - e1[ 0 ] * e2[ 2 ], e1[ 0 ] * e2[ 1 ] - e1[ 1 ] * e2[ 0 ] };
    const Float32* vn = &subMesh.m_normals[ a*3 ];
    subMesh.m_indices.push_back( a );
    if ( n[ 0 ] * vn[ 0 ] + n[ 1 ] * vn[ 1 ] + n[ 2 ] * vn[ 2 ] >= 0.0f )
    {
        subMesh.m_indices.push_back( b );
        subMesh.m_indices.push_back( c );
    }
    else
    {
        subMesh.m_indices.push_back( c );
        subMesh.m_indices.push_back( b );
    }
}

/** A quad of four vertices with one normal: corner 'origin', edges 'u' and 'v' */
void
AddQuad( ASSETCONVERTER::CAssetSubMesh& subMesh, const Float32 origin[ 3 ], const Float32 u[ 3 ], const Float32 v[ 3 ], const Float32 normal[ 3 ] )
{
    UInt32 corners[ 4 ];
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 a = ( 1 == c || 2 == c ) ? 1.0f : 0.0f;
        const Float32 b = ( 2 == c || 3 == c ) ? 1.0f : 0.0f;
        corners[ c ] = AddVertex( subMesh, origin[ 0 ] + a * u[ 0 ] + b * v[ 0 ], origin[ 1 ] + a * u[ 1 ] + b * v[ 1 ], origin[ 2 ] + a * u[ 2 ] + b * v[ 2 ],
                                  normal[ 0 ], normal[ 1 ], normal[ 2 ], a, b );
    }
    AddTriangle( subMesh, corners[ 0 ], corners[ 1 ], corners[ 2 ] );
    AddTriangle( subMesh, corners[ 0 ], corners[ 2 ], corners[ 3 ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Int64
CUnityBuiltins::GetShaderGraphMainObjectId( void )
{GUCEF_TRACE;

    return (Int64) -6465566751694194690LL;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBuiltins::IsModelRootObjectId( Int64 fileId )
{GUCEF_TRACE;

    static const char* const types[] = { "GameObject", "Transform", "MeshFilter", "MeshRenderer", "SkinnedMeshRenderer", "MeshCollider", "Animator", "LODGroup" };
    for ( size_t t=0; t<sizeof( types ) / sizeof( types[ 0 ] ); ++t )
    {
        if ( GetModelRootObjectId( types[ t ], false ) == fileId || GetModelRootObjectId( types[ t ], true ) == fileId )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Int64
CUnityBuiltins::GetModelRootObjectId( const CORE::CString& typeName, bool byPath )
{GUCEF_TRACE;

    if ( !byPath )
        return ComputeModelObjectId( typeName, "//RootNode" );
    return ComputeModelObjectId( typeName, "GameObject" == typeName ? CORE::CString( "//RootNode/root" ) : "//RootNode/root/" + typeName );
}

/*-------------------------------------------------------------------------*/

Int64
CUnityBuiltins::CombineNestedObjectId( Int64 sourceObjectId, Int64 prefabInstanceId )
{GUCEF_TRACE;

    return (Int64) ( ( (UInt64) sourceObjectId ^ (UInt64) prefabInstanceId ) & 0x7FFFFFFFFFFFFFFFULL );
}

/*-------------------------------------------------------------------------*/

Int64
CUnityBuiltins::ComputeModelObjectId( const CORE::CString& typeName, const CORE::CString& identifier, UInt32 index )
{GUCEF_TRACE;

    const CORE::CString key = "Type:" + typeName + "->" + identifier + CORE::UInt32ToString( index );
    return (Int64) CORE::CXxHash64::Hash( key.C_String(), key.ByteSize() > 0 ? key.ByteSize() - 1 : 0, 0 );
}

/*-------------------------------------------------------------------------*/

const char*
CUnityBuiltins::GetShaderKindName( TShaderKind kind )
{GUCEF_TRACE;

    static const char* const names[] = { "standard", "standardSpecular", "legacyDiffuse", "urpLit", "hdrpLit", "shaderGraph", "custom",
                                         "builtinParticle", "builtinSprite", "builtinUnknown", "missing", "urpSimpleLit", "urpUnlit",
                                         "urpParticlesUnlit", "urpParticlesLit", "hdrpUnlit", "renderPipeline", "builtinUnlit", "builtinSky" };
    return kind < SHADERKIND_COUNT ? names[ kind ] : "";
}

/*-------------------------------------------------------------------------*/

const CUnityBuiltins::SBuiltinShader*
CUnityBuiltins::FindBuiltinShader( Int64 fileId )
{GUCEF_TRACE;

    // the file ids and names of the built-in extra resources; the blend state and colour handling are those of the
    // shader sources of Unity (Legacy Shaders/Particles/*, Mobile/Particles/*, Particles/Standard*, Unlit/*, Sprites/*, UI/Default)
    static const SBuiltinShader shaders[] =
    {
        { 200, "Legacy Shaders/Particles/Additive", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ADDITIVE, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_TintColor", 2.0f, "", "", false, true, GUCEF_NULL },
        { 201, "Legacy Shaders/Particles/~Additive-Multiply", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_TintColor", 2.0f, "", "", false, true, "~Additive-Multiply adds the colour and darkens by the inverse of the texture alpha: it is drawn premultiplied" },
        { 202, "Legacy Shaders/Particles/Additive (Soft)", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_SOFTADDITIVE, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, "Additive (Soft) blends one, one minus the source colour with the colour premultiplied by its alpha: it is drawn as soft additive with the source alpha" },
        { 203, "Legacy Shaders/Particles/Alpha Blended", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_TintColor", 2.0f, "", "", false, true, GUCEF_NULL },
        { 205, "Legacy Shaders/Particles/Multiply", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_MULTIPLY, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, "Multiply fades the colour to white by its alpha before it multiplies: the fade is not applied" },
        { 206, "Legacy Shaders/Particles/Multiply (Double)", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_MULTIPLY, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, "Multiply (Double) multiplies twice the colour faded to grey by its alpha: it is drawn as multiply" },
        { 207, "Legacy Shaders/Particles/Alpha Blended Premultiply", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, "Alpha Blended Premultiply multiplies the colour by the particle alpha before it blends: the texture is taken as premultiplied" },
        { 208, "Legacy Shaders/Particles/VertexLit Blended", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "_EmisColor", "", true, true, GUCEF_NULL },
        { 209, "Legacy Shaders/Particles/Anim Alpha Blended", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_TintColor", 2.0f, "", "", false, true, "the blending between the frames of the flipbook is not carried: the frames switch" },
        { 210, "Particles/Standard Surface", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, true, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_Color", 1.0f, "_EmissionColor", "_Cutoff", true, false, GUCEF_NULL },
        { 211, "Particles/Standard Unlit", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, true, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_Color", 1.0f, "_EmissionColor", "_Cutoff", false, false, GUCEF_NULL },
        { 10720, "Mobile/Particles/Additive", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ADDITIVE, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, GUCEF_NULL },
        { 10721, "Mobile/Particles/Alpha Blended", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, GUCEF_NULL },
        { 10722, "Mobile/Particles/VertexLit Blended", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "_EmisColor", "", true, true, GUCEF_NULL },
        { 10723, "Mobile/Particles/Multiply", SHADERKIND_BUILTINPARTICLE, true, ASSETCONVERTER::PARTICLEBLEND_MULTIPLY, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, true, "Multiply fades the colour to white by its alpha before it multiplies: the fade is not applied" },
        { 10750, "Unlit/Transparent", SHADERKIND_BUILTINUNLIT, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10751, "Unlit/Transparent Cutout", SHADERKIND_BUILTINUNLIT, true, ASSETCONVERTER::PARTICLEBLEND_OPAQUE, false, ASSETCONVERTER::ALPHAMODE_MASK, "_MainTex", "", 1.0f, "", "_Cutoff", false, false, GUCEF_NULL },
        { 10752, "Unlit/Texture", SHADERKIND_BUILTINUNLIT, true, ASSETCONVERTER::PARTICLEBLEND_OPAQUE, false, ASSETCONVERTER::ALPHAMODE_OPAQUE, "_MainTex", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10755, "Unlit/Color", SHADERKIND_BUILTINUNLIT, true, ASSETCONVERTER::PARTICLEBLEND_OPAQUE, false, ASSETCONVERTER::ALPHAMODE_OPAQUE, "", "_Color", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10708, "Mobile/Unlit (Supports Lightmap)", SHADERKIND_BUILTINUNLIT, true, ASSETCONVERTER::PARTICLEBLEND_OPAQUE, false, ASSETCONVERTER::ALPHAMODE_OPAQUE, "_MainTex", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10753, "Sprites/Default", SHADERKIND_BUILTINSPRITE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_Color", 1.0f, "", "", false, true, GUCEF_NULL },
        { 10770, "UI/Default", SHADERKIND_BUILTINSPRITE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_Color", 1.0f, "", "", false, true, GUCEF_NULL },
        { 10800, "Sprites/Diffuse", SHADERKIND_BUILTINSPRITE, true, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "_MainTex", "_Color", 1.0f, "", "", true, true, GUCEF_NULL },
        { 103, "Skybox/Cubemap", SHADERKIND_BUILTINSKY, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 104, "Skybox/6 Sided", SHADERKIND_BUILTINSKY, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 106, "Skybox/Procedural", SHADERKIND_BUILTINSKY, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 108, "Skybox/Panoramic", SHADERKIND_BUILTINSKY, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10700, "Mobile/Skybox", SHADERKIND_BUILTINSKY, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 47, "Autodesk Interactive", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10701, "Mobile/VertexLit", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10703, "Mobile/Diffuse", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10704, "Mobile/Bumped Diffuse", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10705, "Mobile/Bumped Specular", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10706, "Mobile/Bumped Specular (1 Directional Light)", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL },
        { 10707, "Mobile/VertexLit (Only Directional Lights)", SHADERKIND_BUILTINUNKNOWN, false, ASSETCONVERTER::PARTICLEBLEND_ALPHA, false, ASSETCONVERTER::ALPHAMODE_BLEND, "", "", 1.0f, "", "", false, false, GUCEF_NULL }
    };
    for ( size_t i=0; i<sizeof( shaders ) / sizeof( shaders[ 0 ] ); ++i )
        if ( shaders[ i ].fileId == fileId )
            return &shaders[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::TParticleBlendMode
CUnityBuiltins::GetStandardParticleBlend( Int32 mode, ASSETCONVERTER::TAlphaMode& alphaMode, bool& cutout )
{GUCEF_TRACE;

    cutout = false;
    alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    switch ( mode )
    {
        case 0: alphaMode = ASSETCONVERTER::ALPHAMODE_OPAQUE; return ASSETCONVERTER::PARTICLEBLEND_OPAQUE;
        case 1: alphaMode = ASSETCONVERTER::ALPHAMODE_MASK; cutout = true; return ASSETCONVERTER::PARTICLEBLEND_OPAQUE;
        case 3: return ASSETCONVERTER::PARTICLEBLEND_PREMULTIPLIED;
        case 4: return ASSETCONVERTER::PARTICLEBLEND_ADDITIVE;
        case 5: return ASSETCONVERTER::PARTICLEBLEND_SUBTRACT;
        case 6: return ASSETCONVERTER::PARTICLEBLEND_MULTIPLY;
        default: return ASSETCONVERTER::PARTICLEBLEND_ALPHA;
    }
}

/*-------------------------------------------------------------------------*/

CUnityBuiltins::TShaderKind
CUnityBuiltins::ClassifyBuiltinShader( Int64 fileId, CORE::CString& name )
{GUCEF_TRACE;

    switch ( fileId )
    {
        case 46: name = "Standard"; return SHADERKIND_STANDARD;
        case 45: name = "Standard (Specular setup)"; return SHADERKIND_STANDARDSPECULAR;
        case 7: name = "Legacy Shaders/Diffuse"; return SHADERKIND_LEGACYDIFFUSE;
        default: break;
    }
    const SBuiltinShader* known = FindBuiltinShader( fileId );
    if ( GUCEF_NULL != known )
    {
        name = known->name;
        return known->kind;
    }
    if ( fileId >= 200 && fileId < 300 )
    {
        name = "built-in particle shader " + CORE::Int64ToString( fileId );
        return SHADERKIND_BUILTINPARTICLE;
    }
    if ( fileId >= 10700 && fileId < 10900 )
    {
        name = "built-in sprite, UI or sky shader " + CORE::Int64ToString( fileId );
        return SHADERKIND_BUILTINSPRITE;
    }
    name = "built-in shader " + CORE::Int64ToString( fileId );
    return SHADERKIND_BUILTINUNKNOWN;
}

/*-------------------------------------------------------------------------*/

CUnityBuiltins::TShaderKind
CUnityBuiltins::ClassifyPipelineShader( const CORE::CString& guid, CORE::CString& name )
{GUCEF_TRACE;

    // the GUIDs of the .meta files of the shaders in Unity's render pipeline packages
    struct SShader { const char* guid; const char* name; TShaderKind kind; };
    static const SShader shaders[] =
    {
        { "933532a4fcc9baf4fa0491de14d08ed7", "Universal Render Pipeline/Lit", SHADERKIND_URPLIT },
        { "8d2bb70cbf9db8d4da26e15b26e74248", "Universal Render Pipeline/Simple Lit", SHADERKIND_URPSIMPLELIT },
        { "650dd9526735d5b46b79224bc6e94025", "Universal Render Pipeline/Unlit", SHADERKIND_URPUNLIT },
        { "0ca6dca7396eb48e5849247ffd444914", "Universal Render Pipeline/Baked Lit", SHADERKIND_URPUNLIT },
        { "0406db5a14f94604a8c57ccfbc9f3b46", "Universal Render Pipeline/Particles/Unlit", SHADERKIND_URPPARTICLESUNLIT },
        { "b7839dad95683814aa64166edc107ae2", "Universal Render Pipeline/Particles/Lit", SHADERKIND_URPPARTICLESLIT },
        { "8516d7a69675844a7a0b7095af7c46af", "Universal Render Pipeline/Particles/Simple Lit", SHADERKIND_URPPARTICLESLIT },
        { "69c1f799e772cb6438f56c23efccb782", "Universal Render Pipeline/Terrain/Lit", SHADERKIND_RENDERPIPELINE },
        { "99134b1f0c27d54469a840832a28fadf", "Universal Render Pipeline/Nature/SpeedTree8", SHADERKIND_RENDERPIPELINE },
        { "6e4ae4064600d784cac1e41a9e6f2e59", "HDRP/Lit", SHADERKIND_HDRPLIT },
        { "c4edd00ff2db5b24391a4fcb1762e459", "HDRP/Unlit", SHADERKIND_HDRPUNLIT },
        { "81d02e8644315b742b154842a3a2f98c", "HDRP/LayeredLit", SHADERKIND_RENDERPIPELINE },
        { "1d64af84bdc970c4fae0c1e06dd95b73", "HDRP/Decal", SHADERKIND_RENDERPIPELINE }
    };
    for ( size_t i=0; i<sizeof( shaders ) / sizeof( shaders[ 0 ] ); ++i )
    {
        if ( guid == shaders[ i ].guid )
        {
            name = shaders[ i ].name;
            return shaders[ i ].kind;
        }
    }
    return SHADERKIND_MISSING;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBuiltins::IsDefaultParticleMaterial( const CORE::CString& guid, Int64 fileId )
{GUCEF_TRACE;

    // the built-in Default-Particle and Default-ParticleSystem, and URP's Runtime/Materials/ParticlesUnlit.mat
    return ( "0000000000000000f000000000000000" == guid && ( DefaultParticleMaterialId == fileId || DefaultParticleSystemMaterialId == fileId ) ) ||
           "e823cd5b5d27c0f4b8256e7c12ee3e6d" == guid;
}

/*-------------------------------------------------------------------------*/

bool
CUnityBuiltins::IsPipelineDefaultMaterial( const CORE::CString& guid, CORE::CString& name )
{GUCEF_TRACE;

    if ( "31321ba15b8f8eb4c954353edc038b1d" == guid ) { name = "the Lit material of URP"; return true; }
    if ( "6a1143ee683302f4aa628c052723efc1" == guid ) { name = "the Simple Lit material of URP"; return true; }
    if ( "73c176f402d2c2f4d929aa5da7585d17" == guid ) { name = "the default material of HDRP"; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

const CUnityBuiltins::SDefaultTerrainMaterial*
CUnityBuiltins::FindDefaultTerrainMaterial( const CORE::CString& guid )
{GUCEF_TRACE;

    static const SDefaultTerrainMaterial table[] =
    {
        { "594ea882c5a793440b60ff72d896021e", "the TerrainLit material of URP", false, 0.1f },
        { "22ff8771d87ef27429e670136399094b", "the default terrain material of HDRP", false, 0.1f }
    };
    for ( size_t i=0; i<sizeof( table ) / sizeof( table[ 0 ] ); ++i )
        if ( guid == table[ i ].guid )
            return &table[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUnityBuiltins::MakeDefaultParticleMaterial( ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    material = ASSETCONVERTER::CAssetMaterial();
    material.m_name = "Default-Particle";
    for ( UInt32 c=0; c<4; ++c )
        material.m_baseColorFactor[ c ] = 1.0f;
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 1.0f;
    material.m_unlit = true;
    material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
    material.m_source.shaderName = "Universal Render Pipeline/Particles/Unlit";
    material.m_source.properties.SetAttribute( "builtin", (Int64) DefaultParticleMaterialId );
    material.m_source.properties.SetAttribute( "shaderKind", GetShaderKindName( SHADERKIND_URPPARTICLESUNLIT ) );
    // what the particle reader takes the blending from: a transparent surface, alpha blended
    CORE::CDataNode* floats = material.m_source.properties.AddChild( "floats", GUCEF_DATATYPE_OBJECT );
    floats->SetAttribute( "_Surface", 1.0f );
    floats->SetAttribute( "_Blend", 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CUnityBuiltins::GetBuiltinMeshName( Int64 fileId, CORE::CString& name )
{GUCEF_TRACE;

    switch ( fileId )
    {
        case 10202: name = "Cube"; return true;
        case 10206: name = "Cylinder"; return true;
        case 10207: name = "Sphere"; return true;
        case 10208: name = "Capsule"; return true;
        case 10209: name = "Plane"; return true;
        case 10210: name = "Quad"; return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityBuiltins::MakeBuiltinMesh( Int64 fileId, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    mesh = ASSETCONVERTER::CAssetMesh();
    if ( !GetBuiltinMeshName( fileId, mesh.name ) )
        return false;
    ASSETCONVERTER::CAssetSubMesh subMesh;
    switch ( fileId )
    {
        case 10202:
        {
            // a cube of one unit around the origin, a face per side
            for ( UInt32 axis=0; axis<3; ++axis )
            {
                for ( Int32 side=-1; side<=1; side+=2 )
                {
                    Float32 normal[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    normal[ axis ] = (Float32) side;
                    Float32 u[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    Float32 v[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    u[ ( axis + 1 ) % 3 ] = 1.0f;
                    v[ ( axis + 2 ) % 3 ] = 1.0f;
                    Float32 origin[ 3 ] = { -0.5f, -0.5f, -0.5f };
                    origin[ axis ] = 0.5f * (Float32) side;
                    AddQuad( subMesh, origin, u, v, normal );
                }
            }
            break;
        }
        case 10209:
        case 10210:
        {
            // the plane: ten by ten units on XZ facing up; the quad: one unit on XY facing -Z
            const bool plane = 10209 == fileId;
            const Float32 size = plane ? 10.0f : 1.0f;
            const Float32 origin[ 3 ] = { -0.5f * size, plane ? 0.0f : -0.5f * size, plane ? -0.5f * size : 0.0f };
            const Float32 u[ 3 ] = { size, 0.0f, 0.0f };
            const Float32 v[ 3 ] = { 0.0f, plane ? 0.0f : size, plane ? size : 0.0f };
            const Float32 normal[ 3 ] = { 0.0f, plane ? 1.0f : 0.0f, plane ? 0.0f : -1.0f };
            AddQuad( subMesh, origin, u, v, normal );
            break;
        }
        case 10207:
        {
            // a sphere of radius 0.5: 24 segments around, 16 rings
            const UInt32 segments = 24;
            const UInt32 rings = 16;
            const Float32 pi = 3.14159265358979f;
            for ( UInt32 r=0; r<=rings; ++r )
            {
                const Float32 theta = pi * (Float32) r / (Float32) rings;
                for ( UInt32 s=0; s<=segments; ++s )
                {
                    const Float32 phi = 2.0f * pi * (Float32) s / (Float32) segments;
                    const Float32 nx = sinf( theta ) * cosf( phi );
                    const Float32 ny = cosf( theta );
                    const Float32 nz = sinf( theta ) * sinf( phi );
                    AddVertex( subMesh, 0.5f * nx, 0.5f * ny, 0.5f * nz, nx, ny, nz, (Float32) s / (Float32) segments, 1.0f - (Float32) r / (Float32) rings );
                }
            }
            for ( UInt32 r=0; r<rings; ++r )
            {
                for ( UInt32 s=0; s<segments; ++s )
                {
                    const UInt32 a = r * ( segments + 1 ) + s;
                    const UInt32 b = a + segments + 1;
                    if ( r > 0 )
                        AddTriangle( subMesh, a, a + 1, b );
                    if ( r + 1 < rings )
                        AddTriangle( subMesh, a + 1, b + 1, b );
                }
            }
            break;
        }
        case 10208:
        {
            // the capsule: radius 0.5, two units high; the hemispheres of a sphere 0.5 above and below the middle,
            // the equator row twice for the band between them
            const UInt32 segments = 24;
            const UInt32 rings = 16;
            const UInt32 half = rings / 2;
            const UInt32 rows = rings + 2;
            const Float32 pi = 3.14159265358979f;
            for ( UInt32 r=0; r<rows; ++r )
            {
                const UInt32 ring = r <= half ? r : r - 1;
                const Float32 shift = r <= half ? 0.5f : -0.5f;
                const Float32 theta = pi * (Float32) ring / (Float32) rings;
                const Float32 height = shift + 0.5f * cosf( theta );
                for ( UInt32 s=0; s<=segments; ++s )
                {
                    const Float32 phi = 2.0f * pi * (Float32) s / (Float32) segments;
                    const Float32 nx = sinf( theta ) * cosf( phi );
                    const Float32 ny = cosf( theta );
                    const Float32 nz = sinf( theta ) * sinf( phi );
                    AddVertex( subMesh, 0.5f * nx, height, 0.5f * nz, nx, ny, nz, (Float32) s / (Float32) segments, 0.5f + 0.25f * height );
                }
            }
            for ( UInt32 r=0; r+1<rows; ++r )
            {
                for ( UInt32 s=0; s<segments; ++s )
                {
                    const UInt32 a = r * ( segments + 1 ) + s;
                    const UInt32 b = a + segments + 1;
                    if ( r > 0 )
                        AddTriangle( subMesh, a, a + 1, b );
                    if ( r + 2 < rows )
                        AddTriangle( subMesh, a + 1, b + 1, b );
                }
            }
            break;
        }
        case 10206:
        {
            // the cylinder: radius 0.5, two units high, 20 sides and the two caps
            const UInt32 segments = 20;
            const Float32 pi = 3.14159265358979f;
            for ( UInt32 r=0; r<2; ++r )
            {
                const Float32 y = 0 == r ? 1.0f : -1.0f;
                for ( UInt32 s=0; s<=segments; ++s )
                {
                    const Float32 phi = 2.0f * pi * (Float32) s / (Float32) segments;
                    AddVertex( subMesh, 0.5f * cosf( phi ), y, 0.5f * sinf( phi ), cosf( phi ), 0.0f, sinf( phi ), (Float32) s / (Float32) segments, 0 == r ? 1.0f : 0.0f );
                }
            }
            for ( UInt32 s=0; s<segments; ++s )
            {
                const UInt32 a = s;
                const UInt32 b = a + segments + 1;
                AddTriangle( subMesh, a, a + 1, b );
                AddTriangle( subMesh, a + 1, b + 1, b );
            }
            for ( UInt32 r=0; r<2; ++r )
            {
                const Float32 y = 0 == r ? 1.0f : -1.0f;
                const UInt32 centre = (UInt32) ( subMesh.m_positions.size() / 3 );
                AddVertex( subMesh, 0.0f, y, 0.0f, 0.0f, y, 0.0f, 0.5f, 0.5f );
                for ( UInt32 s=0; s<=segments; ++s )
                {
                    const Float32 phi = 2.0f * pi * (Float32) s / (Float32) segments;
                    AddVertex( subMesh, 0.5f * cosf( phi ), y, 0.5f * sinf( phi ), 0.0f, y, 0.0f, 0.5f + 0.5f * cosf( phi ), 0.5f + 0.5f * sinf( phi ) );
                }
                for ( UInt32 s=0; s<segments; ++s )
                {
                    const UInt32 a = centre + 1 + s;
                    if ( 0 == r )
                        AddTriangle( subMesh, centre, a + 1, a );
                    else
                        AddTriangle( subMesh, a, a + 1, centre );
                }
            }
            break;
        }
        default:
            return false;
    }
    mesh.subMeshes.push_back( subMesh );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityBuiltins::MakeDefaultMaterial( ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    material = ASSETCONVERTER::CAssetMaterial();
    material.m_name = "Default-Material";
    for ( UInt32 c=0; c<4; ++c )
        material.m_baseColorFactor[ c ] = 1.0f;
    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 0.5f;
    material.m_source.shaderName = "Standard";
    material.m_source.properties.SetAttribute( "builtin", (Int64) DefaultMaterialId );
    material.m_source.properties.SetAttribute( "shaderKind", "builtinDefault" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
