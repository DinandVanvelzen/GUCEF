/*
 *  AssetConverterLib: the size that a texture needs for the surface it is on and the view of the product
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
#include <algorithm>

#ifndef ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#include "AssetConverterLib_CTextureSizeRule.h"
#define ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#endif /* ASSETCONVERTERLIB_CTEXTURESIZERULE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CTextureSizeRule::CoverOfNewLayout = 0.7f;
const UInt32 CTextureSizeRule::LeastSide;
const UInt32 CTextureSizeRule::LeastScaledSide;

namespace {

/** A surface that uses less of its texture reads single texels of it, such as the colours of a palette: no size follows from that */
const Float64 LeastCover = 1.0e-6;

/** The rule asks for no more than this: a larger size says that the texture is no layout of the surface */
const Float64 LargestSide = 32768.0;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** What the meshes of a scene say about one texture */
class CTextureNeed
{
    public:

    CTextureNeed( void )
        : m_isUnknown( false )
        , m_surface( 0.0 )
        , m_cover( 0.0 )
        , m_largestSurface( 0.0 )
        , m_largestCover( 0.0 )
    {GUCEF_TRACE;

    }

    void SetUnknown( void )
    {GUCEF_TRACE;

        m_isUnknown = true;
    }

    void Add( Float64 surface, Float64 cover )
    {GUCEF_TRACE;

        m_surface += surface;
        m_cover += cover;
    }

    /** Ends a mesh as it is shown in one place: the place with the most surface for a texture counts */
    void EndPlace( void )
    {GUCEF_TRACE;

        if ( m_surface > 0.0 && m_cover < LeastCover )
            m_isUnknown = true;
        else
        if ( m_surface > 0.0 && ( m_largestCover <= 0.0 || m_surface * m_largestCover > m_largestSurface * m_cover ) )
        {
            m_largestSurface = m_surface;
            m_largestCover = m_cover;
        }
        m_surface = m_cover = 0.0;
    }

    bool IsKnown( void ) const
    {GUCEF_TRACE;

        return !m_isUnknown && m_largestCover > 0.0;
    }

    Float64 GetSurface( void ) const
    {GUCEF_TRACE;

        return m_largestSurface;
    }

    Float64 GetCover( void ) const
    {GUCEF_TRACE;

        return m_largestCover;
    }

    private:

    bool m_isUnknown;
    Float64 m_surface;          /**< of the place that is measured, in square metres */
    Float64 m_cover;            /**< of the place that is measured */
    Float64 m_largestSurface;
    Float64 m_largestCover;
};
typedef GUCEF::vector< CTextureNeed > TNeedVector;
typedef GUCEF::vector< bool > TFlagVector;

/*-------------------------------------------------------------------------*/

void
Mark( TFlagVector& flags, Int32 index )
{GUCEF_TRACE;

    if ( index >= 0 && (size_t) index < flags.size() )
        flags[ index ] = true;
}

/*-------------------------------------------------------------------------*/

void
SetUnknown( TNeedVector& needs, Int32 texture )
{GUCEF_TRACE;

    if ( texture >= 0 && (size_t) texture < needs.size() )
        needs[ texture ].SetUnknown();
}

/*-------------------------------------------------------------------------*/

/** The textures that an extension of a material names, such as detail maps, have a tiling of their own */
void
SetUnknownInExtension( TNeedVector& needs, const CORE::CDataNode& node )
{GUCEF_TRACE;

    SetUnknown( needs, node.GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 ) );
    for ( CORE::CDataNode::const_iterator i = node.ConstBegin(); i != node.ConstEnd(); ++i )
        SetUnknownInExtension( needs, *(*i) );
}

/*-------------------------------------------------------------------------*/

/** The surface of the triangles in square metres and what they cover of the texture coordinates; false without texture coordinates */
bool
Measure( const CAssetSubMesh& subMesh, UInt32 uvSet, const MATH::TFloat32Matrix4D& matrix, Float64& surface, Float64& cover )
{GUCEF_TRACE;

    surface = cover = 0.0;
    const size_t vertexCount = subMesh.m_positions.size() / 3;
    if ( uvSet >= CAssetSubMesh::MaxUvSets || 0 == vertexCount || subMesh.m_uvSets[ uvSet ].size() < vertexCount * 2 )
        return false;
    const CAssetSubMesh::TFloatVector& uvs = subMesh.m_uvSets[ uvSet ];
    for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
    {
        const size_t a = subMesh.m_indices[ i ];
        const size_t corners[ 2 ] = { subMesh.m_indices[ i + 1 ], subMesh.m_indices[ i + 2 ] };
        if ( a >= vertexCount || corners[ 0 ] >= vertexCount || corners[ 1 ] >= vertexCount )
            continue;
        Float64 edges[ 2 ][ 3 ];
        Float64 uvEdges[ 2 ][ 2 ];
        for ( UInt32 e=0; e<2; ++e )
        {
            Float64 along[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                along[ c ] = (Float64) subMesh.m_positions[ corners[ e ] * 3 + c ] - subMesh.m_positions[ a * 3 + c ];
            for ( UInt32 r=0; r<3; ++r )
                edges[ e ][ r ] = matrix( r, 0 ) * along[ 0 ] + matrix( r, 1 ) * along[ 1 ] + matrix( r, 2 ) * along[ 2 ];
            for ( UInt32 c=0; c<2; ++c )
                uvEdges[ e ][ c ] = (Float64) uvs[ corners[ e ] * 2 + c ] - uvs[ a * 2 + c ];
        }
        const Float64 x = edges[ 0 ][ 1 ] * edges[ 1 ][ 2 ] - edges[ 0 ][ 2 ] * edges[ 1 ][ 1 ];
        const Float64 y = edges[ 0 ][ 2 ] * edges[ 1 ][ 0 ] - edges[ 0 ][ 0 ] * edges[ 1 ][ 2 ];
        const Float64 z = edges[ 0 ][ 0 ] * edges[ 1 ][ 1 ] - edges[ 0 ][ 1 ] * edges[ 1 ][ 0 ];
        surface += 0.5 * sqrt( x * x + y * y + z * z );
        cover += 0.5 * fabs( uvEdges[ 0 ][ 0 ] * uvEdges[ 1 ][ 1 ] - uvEdges[ 0 ][ 1 ] * uvEdges[ 1 ][ 0 ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Adds what the mesh needs in one place, where the matrix gives it its size */
void
AddPlace( const CAssetScene& scene, const CAssetMesh& mesh, const MATH::TFloat32Matrix4D& matrix, Float64 scale, TNeedVector& needs, TFlagVector& isShown )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= scene.m_materials.size() )
            continue;
        isShown[ subMesh.m_materialIndex ] = true;
        GUCEF::vector< const CAssetTextureReference* > references;
        scene.m_materials[ subMesh.m_materialIndex ].GetTextureReferences( references );
        for ( size_t r=0; r<references.size(); ++r )
        {
            const CAssetTextureReference& reference = *references[ r ];
            if ( !reference.IsUsed() || (size_t) reference.textureIndex >= needs.size() )
                continue;
            // slots with one texture, such as occlusion and roughness, are the same surface
            bool isCounted = false;
            for ( size_t e=0; e<r && !isCounted; ++e )
                isCounted = references[ e ]->textureIndex == reference.textureIndex;
            if ( isCounted )
                continue;
            Float64 surface = 0.0;
            Float64 cover = 0.0;
            if ( !Measure( subMesh, reference.texCoord, matrix, surface, cover ) )
            {
                needs[ reference.textureIndex ].SetUnknown();
                continue;
            }
            if ( reference.hasTransform )
                cover *= fabs( (Float64) reference.tiling[ 0 ] * reference.tiling[ 1 ] );
            needs[ reference.textureIndex ].Add( surface * scale * scale, cover );
        }
    }
    for ( size_t t=0; t<needs.size(); ++t )
        needs[ t ].EndPlace();
}

/*-------------------------------------------------------------------------*/

/** What gives the vertices of the mesh of a node their size: the bones of its skin, or else the node */
MATH::TFloat32Matrix4D
GetPlaceOfMesh( const CAssetScene& scene, UInt32 nodeIndex )
{GUCEF_TRACE;

    const CAssetNode& node = scene.m_nodes[ nodeIndex ];
    if ( node.skin >= 0 && (size_t) node.skin < scene.m_skins.size() )
    {
        const CAssetSkin& skin = scene.m_skins[ node.skin ];
        if ( !skin.joints.empty() && skin.joints[ 0 ] < scene.m_nodes.size() )
        {
            const MATH::TFloat32Matrix4D bone = CSceneMath::GetWorld( scene, (Int32) skin.joints[ 0 ] );
            return skin.inverseBindMatrices.empty() ? bone : CSceneMath::Multiply( bone, skin.inverseBindMatrices[ 0 ] );
        }
    }
    return CSceneMath::GetWorld( scene, (Int32) nodeIndex );
}

} // namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CTextureSizeRule::GetExactSide( Float64 surface, Float64 cover, Float64 pixelSize, Float64 texelsPerPixel )
{GUCEF_TRACE;

    if ( !( surface > 0.0 && cover > 0.0 && pixelSize > 0.0 && texelsPerPixel > 0.0 ) )
        return 0.0;
    return texelsPerPixel * sqrt( surface / cover ) / pixelSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureSizeRule::ToPowerOfTwo( Float64 side )
{GUCEF_TRACE;

    // the ratio to the next smaller and to the next larger power are the same at their geometric mean
    UInt32 power = LeastSide;
    while ( power < 0x40000000 && side > power * 1.4142135623730951 )
        power *= 2;
    return power;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureSizeRule::GetSide( Float64 surface, Float64 cover, Float64 pixelSize, Float64 texelsPerPixel )
{GUCEF_TRACE;

    const Float64 side = GetExactSide( surface, cover, pixelSize, texelsPerPixel );
    return side > 0.0 ? ToPowerOfTwo( side ) : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureSizeRule::FitSide( UInt32 side, UInt32 neededSide, const CCookProfile& profile )
{GUCEF_TRACE;

    UInt32 fitted = neededSide > 0 ? neededSide : side;
    if ( 0 == neededSide && profile.m_maxTextureSize > 0 )
        fitted = std::min( fitted, profile.m_maxTextureSize );
    if ( profile.m_textureScale < 1.0f && fitted > LeastScaledSide )
        fitted = std::max( (UInt32) ( (Float64) fitted * profile.m_textureScale + 0.5 ), (UInt32) LeastScaledSide );
    if ( profile.m_maxTextureSize > 0 )
        fitted = std::min( fitted, profile.m_maxTextureSize );
    return std::min( fitted, side );
}

/*-------------------------------------------------------------------------*/

Float64
CTextureSizeRule::GetTexelsPerMetre( UInt32 side, Float64 surface, Float64 cover )
{GUCEF_TRACE;

    return surface > 0.0 && cover > 0.0 ? side * sqrt( cover / surface ) : 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureSizeRule::Apply( CAssetScene& scene, const CCookProfile& profile, const CORE::CString& reportSource, const CORE::CString& subject, CConversionReport& report )
{GUCEF_TRACE;

    if ( !( profile.m_pixelSizeAtNearest > 0.0f ) || scene.m_textures.empty() )
        return 0;

    TNeedVector needs( scene.m_textures.size() );
    TFlagVector isShown( scene.m_materials.size(), false );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh >= 0 && (size_t) scene.m_nodes[ n ].mesh < scene.m_meshes.size() )
            AddPlace( scene, scene.m_meshes[ scene.m_nodes[ n ].mesh ], GetPlaceOfMesh( scene, (UInt32) n ), 1.0, needs, isShown );
    for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
    {
        const CAssetInstanceBatch& batch = scene.m_instanceBatches[ b ];
        if ( batch.mesh < 0 || (size_t) batch.mesh >= scene.m_meshes.size() || batch.node >= scene.m_nodes.size() )
            continue;
        Float32 largest = 0.0f;
        for ( UInt32 i=0; i<batch.GetInstanceCount(); ++i )
        {
            Float32 translation[ 3 ], rotation[ 4 ], scale[ 3 ];
            batch.GetInstance( i, translation, rotation, scale );
            for ( UInt32 c=0; c<3; ++c )
                largest = std::max( largest, fabsf( scale[ c ] ) );
        }
        AddPlace( scene, scene.m_meshes[ batch.mesh ], CSceneMath::GetWorld( scene, (Int32) batch.node ), largest, needs, isShown );
    }

    // a material that is drawn in another way than on a mesh, and every use beside the slots of the materials
    TFlagVector isElsewhere( scene.m_materials.size(), false );
    for ( size_t t=0; t<scene.m_terrains.size(); ++t )
        for ( size_t l=0; l<scene.m_terrains[ t ].layers.size(); ++l )
            Mark( isElsewhere, scene.m_terrains[ t ].layers[ l ].material );
    for ( size_t d=0; d<scene.m_decals.size(); ++d )
        Mark( isElsewhere, scene.m_decals[ d ].material );
    for ( size_t p=0; p<scene.m_particleSystems.size(); ++p )
    {
        Mark( isElsewhere, scene.m_particleSystems[ p ].renderer.material );
        Mark( isElsewhere, scene.m_particleSystems[ p ].renderer.trailMaterial );
        for ( size_t o=0; o<scene.m_particleSystems[ p ].meshParticles.overrideMaterials.size(); ++o )
            Mark( isElsewhere, scene.m_particleSystems[ p ].meshParticles.overrideMaterials[ o ] );
    }
    for ( size_t g=0; g<scene.m_grooms.size(); ++g )
    {
        SetUnknown( needs, scene.m_grooms[ g ].bakedTexture );
        for ( size_t q=0; q<scene.m_grooms[ g ].groups.size(); ++q )
            Mark( isElsewhere, scene.m_grooms[ g ].groups[ q ].material );
    }
    for ( size_t l=0; l<scene.m_lights.size(); ++l )
        Mark( isElsewhere, scene.m_lights[ l ].lightFunctionMaterial );
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
    {
        GUCEF::vector< Int32 > graphTextures;
        scene.m_materials[ m ].GetGraphTextureIndices( graphTextures );
        for ( size_t g=0; g<graphTextures.size(); ++g )
            SetUnknown( needs, graphTextures[ g ] );
        SetUnknownInExtension( needs, scene.m_materials[ m ].m_extensions );
        if ( isShown[ m ] && !isElsewhere[ m ] )
            continue;
        GUCEF::vector< const CAssetTextureReference* > references;
        const CAssetMaterial& material = scene.m_materials[ m ];
        material.GetTextureReferences( references );
        for ( size_t r=0; r<references.size(); ++r )
            SetUnknown( needs, references[ r ]->textureIndex );
    }
    SetUnknown( needs, scene.m_environment.skyTexture );
    SetUnknown( needs, scene.m_environment.look.gradingLut );
    SetUnknown( needs, scene.m_environment.sky.m_skyLightCubemap );
    for ( size_t v=0; v<scene.m_lookVolumes.size(); ++v )
        SetUnknown( needs, scene.m_lookVolumes[ v ].settings.gradingLut );

    UInt32 count = 0;
    UInt32 withoutSize = 0;
    size_t largest = 0;
    for ( size_t t=0; t<scene.m_textures.size(); ++t )
    {
        CAssetTexture& texture = scene.m_textures[ t ];
        if ( texture.m_maxSize > 0 )
            continue;
        const Float64 side = needs[ t ].IsKnown() && !texture.IsCube() ? GetExactSide( needs[ t ].GetSurface(), needs[ t ].GetCover(), profile.m_pixelSizeAtNearest, profile.m_texelsPerPixel ) : 0.0;
        if ( !( side > 0.0 ) || side > LargestSide )
        {
            ++withoutSize;
            continue;
        }
        texture.m_maxSize = ToPowerOfTwo( side );
        if ( 0 == count || texture.m_maxSize > scene.m_textures[ largest ].m_maxSize )
            largest = t;
        ++count;
    }
    if ( count > 0 )
    {
        const UInt32 side = FitSide( scene.m_textures[ largest ].m_maxSize, scene.m_textures[ largest ].m_maxSize, profile );
        CORE::CString text = "the view asks for " + CORE::UInt32ToString( side ) + " texels a side at most, " +
                             CORE::Float64ToSignificantDigitsString( GetTexelsPerMetre( side, needs[ largest ].GetSurface(), needs[ largest ].GetCover() ), 3 ) + " texels per metre: " + scene.m_textures[ largest ].m_name + " is on " +
                             CORE::Float64ToSignificantDigitsString( needs[ largest ].GetSurface(), 3 ) + " m2 and covered " + CORE::Float64ToSignificantDigitsString( needs[ largest ].GetCover(), 3 ) + " times";
        if ( withoutSize > 0 )
            text += "; " + CORE::UInt32ToString( withoutSize ) + " texture(s) keep the size of the profile";
        report.AddInfo( reportSource, subject, text );
    }
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
