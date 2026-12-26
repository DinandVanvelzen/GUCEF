/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTRADIAN_H
#include "gucefMATH_CTRadian.h"
#define GUCEF_MATH_CTRADIAN_H
#endif /* GUCEF_MATH_CTRADIAN_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CMaterialPlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialPlan::CMaterialPlan( void )
    : m_datablock( DATABLOCK_PBS )
    , m_detailMaps()
    , m_hasGraph( false )
    , m_graph()
    , m_uvSets()
{GUCEF_TRACE;

    for ( UInt32 s=0; s<TEXTURESLOT_COUNT; ++s )
        m_textureUvSets[ s ] = 0;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialPlan::IsPicture( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    return reference.IsUsed() && reference.textureIndex >= 0 && (size_t) reference.textureIndex < scene.m_textures.size() &&
           !scene.m_textures[ reference.textureIndex ].m_missing && !scene.m_textures[ reference.textureIndex ].IsCube();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Matrix3D
CMaterialPlan::GetUvTransform( const ASSETCONVERTER::CAssetTextureReference& reference )
{GUCEF_TRACE;

    if ( !reference.hasTransform )
        return MATH::TFloat32Matrix3D();
    MATH::TFloat32Matrix3D transform = MATH::TFloat32Matrix3D::Scale2D( MATH::TFloat32Vector2D( reference.tiling[ 0 ], reference.tiling[ 1 ] ) );
    if ( 0.0f != reference.rotation )
        transform = MATH::TFloat32Matrix3D::Rotation2D( MATH::TFloat32Radian( reference.rotation ) ) * transform;
    return MATH::TFloat32Matrix3D::Translation2D( MATH::TFloat32Vector2D( reference.offset[ 0 ], reference.offset[ 1 ] ) ) * transform;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialPlan::IsIdentity( const MATH::TFloat32Matrix3D& transform )
{GUCEF_TRACE;

    return transform == MATH::TFloat32Matrix3D();
}

/*-------------------------------------------------------------------------*/

void
CMaterialPlan::Build( const ASSETCONVERTER::CAssetScene& scene, Int32 materialIndex, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    *this = CMaterialPlan();
    if ( materialIndex < 0 || (size_t) materialIndex >= scene.m_materials.size() )
        return;
    const ASSETCONVERTER::CAssetMaterial& material = scene.m_materials[ (size_t) materialIndex ];

    // what the submeshes with the material have
    UInt32 sourceSets = 0;
    bool skinned = false;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
            if ( subMesh.m_materialIndex != materialIndex )
                continue;
            sourceSets = std::max( sourceSets, subMesh.GetUvSetCount() );
            skinned = skinned || subMesh.IsSkinned();
        }
    }

    // a decal that multiplies or adds to the surface under it is not lit itself
    const bool isDecal = ASSETCONVERTER::CAssetMaterial::DOMAIN_DECAL == material.m_domain;
    const bool isEmissiveDecal = isDecal && ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE == material.m_decalBlend;
    const bool isUnlit = material.m_unlit || isEmissiveDecal || ( isDecal && ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN == material.m_decalBlend );
    m_datablock = !isUnlit ? DATABLOCK_PBS : ( skinned ? DATABLOCK_PBS_EMISSIVE : DATABLOCK_UNLIT );

    const ASSETCONVERTER::CAssetTextureReference& colour = isEmissiveDecal && material.m_emissiveTexture.IsUsed() ? material.m_emissiveTexture : material.m_baseColorTexture;
    if ( IsPicture( scene, colour ) )
        m_textures[ TEXTURESLOT_COLOUR ] = colour;
    if ( DATABLOCK_PBS == m_datablock )
    {
        if ( IsPicture( scene, material.m_metallicRoughnessTexture ) )
            m_textures[ TEXTURESLOT_METALROUGHNESS ] = material.m_metallicRoughnessTexture;
        if ( IsPicture( scene, material.m_normalTexture ) )
            m_textures[ TEXTURESLOT_NORMAL ] = material.m_normalTexture;
        if ( IsPicture( scene, material.m_emissiveTexture ) )
            m_textures[ TEXTURESLOT_EMISSIVE ] = material.m_emissiveTexture;
        if ( IsPicture( scene, material.m_occlusionTexture ) && material.m_occlusionTexture.scale > 0.0f )
            m_textures[ TEXTURESLOT_OCCLUSION ] = material.m_occlusionTexture;
        if ( m_detailMaps.Read( material ) )
        {
            if ( IsPicture( scene, m_detailMaps.GetAlbedo() ) )
                m_textures[ TEXTURESLOT_DETAIL_ALBEDO ] = m_detailMaps.GetAlbedo();
            if ( IsPicture( scene, m_detailMaps.GetNormal() ) )
                m_textures[ TEXTURESLOT_DETAIL_NORMAL ] = m_detailMaps.GetNormal();
            if ( IsPicture( scene, m_detailMaps.GetMask() ) )
                m_textures[ TEXTURESLOT_DETAIL_MASK ] = m_detailMaps.GetMask();
        }
    }
    PlanUvSets( sourceSets, material.m_name, report );
}

/*-------------------------------------------------------------------------*/

void
CMaterialPlan::Build( const CMaterialGraphFacts& graph )
{GUCEF_TRACE;

    *this = CMaterialPlan();
    m_hasGraph = true;
    m_graph = graph;
}

/*-------------------------------------------------------------------------*/

void
CMaterialPlan::PlanUvSets( UInt32 sourceSets, const CORE::CString& materialName, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const UInt32 maxSets = ASSETCONVERTER::CAssetSubMesh::MaxUvSets;
    MATH::TFloat32Matrix3D transforms[ TEXTURESLOT_COUNT ];
    for ( UInt32 t=0; t<TEXTURESLOT_COUNT; ++t )
    {
        ASSETCONVERTER::CAssetTextureReference& texture = m_textures[ t ];
        if ( !texture.IsUsed() )
            continue;
        if ( texture.texCoord >= maxSets )
        {
            report.AddApproximation( COgreNextCooker::TargetName, materialName, "a texture reads UV set " + CORE::UInt32ToString( texture.texCoord ) + ", which the mesh cannot have: it reads the first" );
            texture.texCoord = 0;
        }
        sourceSets = std::max( sourceSets, texture.texCoord + 1 );
        if ( DATABLOCK_UNLIT != m_datablock )
            transforms[ t ] = GetUvTransform( texture );
    }

    // the sets of the source first, each as the first texture that reads it needs it; as it is when one needs it like that
    sourceSets = std::min( sourceSets, maxSets );
    GUCEF::vector< MATH::TFloat32Matrix3D > planned;
    for ( UInt32 set=0; set<sourceSets; ++set )
    {
        Int32 choice = -1;
        for ( UInt32 t=0; t<TEXTURESLOT_COUNT; ++t )
        {
            if ( !m_textures[ t ].IsUsed() || m_textures[ t ].texCoord != set )
                continue;
            if ( choice < 0 || IsIdentity( transforms[ t ] ) )
                choice = (Int32) t;
        }
        ASSETCONVERTER::CAssetTextureReference source( 0, set );
        if ( choice >= 0 && DATABLOCK_UNLIT != m_datablock )
            source = m_textures[ choice ];
        m_uvSets.push_back( source );
        planned.push_back( choice >= 0 ? transforms[ choice ] : MATH::TFloat32Matrix3D() );
    }

    // then a set for every other transform
    for ( UInt32 t=0; t<TEXTURESLOT_COUNT; ++t )
    {
        if ( !m_textures[ t ].IsUsed() )
            continue;
        size_t found = m_uvSets.size();
        for ( size_t u=0; u<m_uvSets.size() && found == m_uvSets.size(); ++u )
            if ( m_uvSets[ u ].texCoord == m_textures[ t ].texCoord && planned[ u ] == transforms[ t ] )
                found = u;
        if ( found == m_uvSets.size() )
        {
            if ( m_uvSets.size() < maxSets )
            {
                m_uvSets.push_back( m_textures[ t ] );
                planned.push_back( transforms[ t ] );
            }
            else
            {
                found = m_textures[ t ].texCoord;
                report.AddApproximation( COgreNextCooker::TargetName, materialName, "the textures have more transforms than the mesh has room for UV sets (" + CORE::UInt32ToString( maxSets ) +
                                         "): the transform of one is not applied" );
            }
        }
        m_textureUvSets[ t ] = (UInt32) found;
    }
}

/*-------------------------------------------------------------------------*/

CMaterialPlan::TDatablock
CMaterialPlan::GetDatablock( void ) const
{GUCEF_TRACE;

    return m_datablock;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialPlan::IsLit( void ) const
{GUCEF_TRACE;

    return DATABLOCK_PBS == m_datablock;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialPlan::ReadsVertexColours( void ) const
{GUCEF_TRACE;

    return m_hasGraph && m_graph.ReadsVertexColours();
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetTextureReference&
CMaterialPlan::GetTexture( TTextureSlot slot ) const
{GUCEF_TRACE;

    return m_textures[ slot ];
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialPlan::GetUvSet( TTextureSlot slot ) const
{GUCEF_TRACE;

    return m_textureUvSets[ slot ];
}

/*-------------------------------------------------------------------------*/

const CMaterialDetailMaps&
CMaterialPlan::GetDetailMaps( void ) const
{GUCEF_TRACE;

    return m_detailMaps;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialPlan::NeedsTangents( UInt32& uvSet ) const
{GUCEF_TRACE;

    if ( m_hasGraph )
    {
        uvSet = 0;
        return m_graph.NeedsTangents();
    }
    if ( m_textures[ TEXTURESLOT_NORMAL ].IsUsed() )
        uvSet = m_textureUvSets[ TEXTURESLOT_NORMAL ];
    else
    if ( m_textures[ TEXTURESLOT_DETAIL_NORMAL ].IsUsed() )
        uvSet = m_textureUvSets[ TEXTURESLOT_DETAIL_NORMAL ];
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialPlan::GetNeededUvSets( void ) const
{GUCEF_TRACE;

    UInt32 needed = m_hasGraph ? std::min( m_graph.GetUvSetCount(), (UInt32) ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) : 0;
    for ( UInt32 t=0; t<TEXTURESLOT_COUNT; ++t )
        if ( m_textures[ t ].IsUsed() )
            needed = std::max( needed, m_textureUvSets[ t ] + 1 );
    return needed;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialPlan::ApplyUvSets( ASSETCONVERTER::CAssetSubMesh& subMesh ) const
{GUCEF_TRACE;

    const size_t valueCount = (size_t) subMesh.GetVertexCount() * 2;
    const UInt32 needed = GetNeededUvSets();
    bool complete = true;
    ASSETCONVERTER::CAssetSubMesh::TFloatVector cooked[ ASSETCONVERTER::CAssetSubMesh::MaxUvSets ];
    for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
    {
        const UInt32 sourceSet = u < m_uvSets.size() ? m_uvSets[ u ].texCoord : u;
        const ASSETCONVERTER::CAssetSubMesh::TFloatVector& source = subMesh.m_uvSets[ sourceSet ];
        if ( source.size() < valueCount )
        {
            if ( u >= needed )
                break;
            cooked[ u ].assign( valueCount, 0.0f );
            complete = false;
            continue;
        }
        cooked[ u ] = source;
        if ( u >= m_uvSets.size() || DATABLOCK_UNLIT == m_datablock )
            continue;
        const MATH::TFloat32Matrix3D transform = GetUvTransform( m_uvSets[ u ] );
        if ( IsIdentity( transform ) )
            continue;
        for ( size_t v=0; v<valueCount; v+=2 )
        {
            cooked[ u ][ v ]     = transform( 0, 0 ) * source[ v ] + transform( 0, 1 ) * source[ v+1 ] + transform( 0, 2 );
            cooked[ u ][ v + 1 ] = transform( 1, 0 ) * source[ v ] + transform( 1, 1 ) * source[ v+1 ] + transform( 1, 2 );
        }
    }
    for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
        subMesh.m_uvSets[ u ].swap( cooked[ u ] );
    return complete;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
