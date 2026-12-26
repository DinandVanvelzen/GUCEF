/*
 *  AssetConverterLib: a post-processor that bakes the look of the source meshes onto the reduced ones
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
#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#include "gucefLIGHTBAKE_CUvChartPacker.h"
#define GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#endif /* GUCEF_LIGHTBAKE_CUVCHARTPACKER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#include "AssetConverterLib_CFoliageCardReducer.h"
#define ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#endif /* ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#include "AssetConverterLib_CSurfaceComparison.h"
#define ASSETCONVERTERLIB_CSURFACECOMPARISON_H
#endif /* ASSETCONVERTERLIB_CSURFACECOMPARISON_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#include "AssetConverterLib_CSurfaceTransferBaker.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#include "AssetConverterLib_CSurfaceTransferMethodSelector.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#include "AssetConverterLib_CTextureSizeRule.h"
#define ASSETCONVERTERLIB_CTEXTURESIZERULE_H
#endif /* ASSETCONVERTERLIB_CTEXTURESIZERULE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#include "AssetConverterLib_CHiddenTriangleFinder.h"
#define ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H
#endif /* ASSETCONVERTERLIB_CHIDDENTRIANGLEFINDER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#include "AssetConverterLib_CMeshSimplifyLevel.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETUNER_H
#include "AssetConverterLib_CSurfaceTuner.h"
#define ASSETCONVERTERLIB_CSURFACETUNER_H
#endif /* ASSETCONVERTERLIB_CSURFACETUNER_H ? */

#include "AssetConverterLib_CTransferSurfacePostProcessor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CTransferSurfacePostProcessor::TypeName = "TransferSurface";
const CORE::CString CTransferSurfacePostProcessor::ExtrasName = "transferredSurfaces";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAssetSubMesh::TFloatVector TFloatVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;
typedef GUCEF::vector< bool > TBoolVector;
typedef MATH::TFloat32Vector3D TVector3;

/** An edge with other normals on its two sides is a border of islands: inside an island the filter would mix them */
const Float32 HardEdgeAngle = 30.0f;

/** The texels between two islands: at least that many, and the side of the texture by this */
const UInt32 LeastPadding = 2;
const UInt32 PaddingPart = 256;

/** The texels per unit of length of sides that face up and down against those of the walls */
const Float32 TopWeight = 1.3f;
const Float32 BottomWeight = 0.5f;
const Float32 LevelSide = 0.5f;

const UInt32 LeastSide = 16;
const UInt32 MostSide = 4096;

/** The most that a texture gets when nothing is known about the view */
const UInt32 SideWithoutView = 1024;

/** The part of the samples without a hit that is a warning */
const Float32 MissedLimit = 0.02f;

/** The side of a picture in the contact sheet */
const UInt32 SheetCellSide = 128;

CORE::CString
Percent( Float32 part )
{GUCEF_TRACE;

    return CORE::ToString( floorf( part * 1000.0f + 0.5f ) / 10.0f ) + " %";
}

/** An extension that is the same for the whole surface, so a baked material can have it too */
bool
CanCarry( const CORE::CDataNode& extension )
{GUCEF_TRACE;

    static const char* const even[] = { "KHR_materials_unlit", "KHR_materials_emissive_strength", "KHR_materials_specular", "KHR_materials_ior", "GUCEF_materials_shading" };
    for ( size_t e=0; e<sizeof( even ) / sizeof( even[ 0 ] ); ++e )
        if ( extension.GetName() == even[ e ] )
            return GUCEF_NULL == extension.FindChild( "specularTexture" ) && GUCEF_NULL == extension.FindChild( "specularColorTexture" );
    return false;
}

/** The surface of the triangles, without the scale of the node. 'densities' has a factor per triangle for each side, empty for none */
Float64
GetSurface( const CAssetSubMesh& subMesh, const TFloatVector& densities )
{GUCEF_TRACE;

    Float64 surface = 0.0;
    for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
    {
        TVector3 corners[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const size_t first = (size_t) subMesh.m_indices[ i+c ] * 3;
            if ( first + 2 < subMesh.m_positions.size() )
                corners[ c ] = TVector3( subMesh.m_positions[ first ], subMesh.m_positions[ first+1 ], subMesh.m_positions[ first+2 ] );
        }
        const Float64 density = i / 3 < densities.size() ? densities[ i / 3 ] : 1.0;
        surface += 0.5 * density * density * ( corners[ 1 ] - corners[ 0 ] ).Cross( corners[ 2 ] - corners[ 0 ] ).GetLength();
    }
    return surface;
}

Float64
GetSurface( const CAssetMesh& mesh )
{GUCEF_TRACE;

    const TFloatVector none;
    Float64 surface = 0.0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        surface += GetSurface( mesh.subMeshes[ s ], none );
    return surface;
}

/*-------------------------------------------------------------------------*/

/** The scale of a node without a skin, which gives the vertices their place */
Float32
GetScale( const MATH::TFloat32Matrix4D& world )
{GUCEF_TRACE;

    const TVector3 columns[ 3 ] = { TVector3( world( 0, 0 ), world( 1, 0 ), world( 2, 0 ) ), TVector3( world( 0, 1 ), world( 1, 1 ), world( 2, 1 ) ), TVector3( world( 0, 2 ), world( 1, 2 ), world( 2, 2 ) ) };
    return powf( fabsf( columns[ 0 ].Dot( columns[ 1 ].Cross( columns[ 2 ] ) ) ), 1.0f / 3.0f );
}

/*-------------------------------------------------------------------------*/

/** The largest scale of a node that shows the mesh, 1 for none */
Float32
GetLargestScale( const CAssetScene& scene, UInt32 mesh )
{GUCEF_TRACE;

    Float32 largest = 0.0f;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh == (Int32) mesh )
            largest = std::max( largest, scene.m_nodes[ n ].skin >= 0 && (size_t) scene.m_nodes[ n ].skin < scene.m_skins.size() ? 1.0f : GetScale( scene.GetWorldMatrix( (UInt32) n ) ) );
    return largest > 0.0f ? largest : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** The lowest and the highest point of the meshes of a scene as its nodes place them */
void
GetHeights( const CAssetScene& scene, Float32 heights[ 2 ] )
{GUCEF_TRACE;

    heights[ 0 ] = heights[ 1 ] = 0.0f;
    bool isFirst = true;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        if ( scene.m_nodes[ n ].mesh < 0 || (size_t) scene.m_nodes[ n ].mesh >= scene.m_meshes.size() )
            continue;
        const bool isSkinned = scene.m_nodes[ n ].skin >= 0 && (size_t) scene.m_nodes[ n ].skin < scene.m_skins.size();
        const MATH::TFloat32Matrix4D world = isSkinned ? MATH::TFloat32Matrix4D() : scene.GetWorldMatrix( (UInt32) n );
        const CAssetMesh& mesh = scene.m_meshes[ (size_t) scene.m_nodes[ n ].mesh ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            for ( size_t p=0; p+2<mesh.subMeshes[ s ].m_positions.size(); p+=3 )
            {
                const Float32* const at = &mesh.subMeshes[ s ].m_positions[ p ];
                const Float32 height = world( 1, 0 ) * at[ 0 ] + world( 1, 1 ) * at[ 1 ] + world( 1, 2 ) * at[ 2 ] + world( 1, 3 );
                heights[ 0 ] = isFirst ? height : std::min( heights[ 0 ], height );
                heights[ 1 ] = isFirst ? height : std::max( heights[ 1 ], height );
                isFirst = false;
            }
    }
}

/*-------------------------------------------------------------------------*/

/** Transfers the surface of one mesh of a scene */
class CMeshTransfer
{
    public:

    CMeshTransfer( CAssetScene& scene, UInt32 mesh, const CSurfaceTransferSettings& settings, const CORE::CString& folder, const CORE::CString& assetName, const Float32 heights[ 2 ], const CSurfacePart::TPartVector& parts, bool usesNames, CConversionReport& report )
        : m_scene( scene )
        , m_index( mesh )
        , m_settings( settings )
        , m_folder( folder )
        , m_assetName( assetName )
        , m_report( report )
        , m_mesh( scene.m_meshes[ mesh ] )
        , m_name( scene.m_meshes[ mesh ].name )
        , m_source( GUCEF_NULL )
        , m_own()
        , m_hidden()
        , m_shown()
        , m_isCut( false )
        , m_entries( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY )
        , m_node( -1 )
        , m_scale( 1.0f )
        , m_world()
        , m_kinds()
        , m_jointParents()
        , m_importance( scene, mesh, parts, usesNames )
    {GUCEF_TRACE;

        m_heights[ 0 ] = heights[ 0 ];
        m_heights[ 1 ] = heights[ 1 ];
        if ( m_name.IsNULLOrEmpty() )
            m_name = "mesh " + CORE::UInt32ToString( mesh );
    }

    bool Run( void );

    private:

    CMeshTransfer( const CMeshTransfer& src );              /**< not implemented */
    CMeshTransfer& operator=( const CMeshTransfer& src );   /**< not implemented */

    bool Transfer( bool needsLayout );
    void Restore( UInt32 targetTriangles );
    void FindPlace( void );
    CORE::CString GetKind( const CAssetSubMesh& subMesh ) const;
    void FindKinds( void );
    void GetPart( const CAssetMesh& mesh, const CHiddenTriangleFinder::TTrianglesVector& hidden, CAssetMesh& part, TUInt32Vector& uvSets ) const;
    CSurfaceTransferSettings::TMethod SelectMethod( CORE::CString& reason ) const;
    bool TransferKind( UInt32 kind, CSurfaceTransferSettings::TMethod method, const CORE::CString& reason );
    bool HasUsableLayout( const CAssetMesh& mesh, TUInt32Vector& uvSets ) const;
    UInt32 GetSide( const CAssetMesh& mesh, const TUInt32Vector& places, bool hasNewLayout, const CMaterialSurfaceSampler& surfaces, bool& isGuess ) const;
    bool MakeLayout( CAssetMesh& mesh, const TUInt32Vector& places, CSurfaceTransferSettings::TMethod method, const TUInt32Vector& oldSets, TUInt32Vector& uvSets, UInt32& side, UInt32& islands, Float32& cover, CORE::CString& problem ) const;
    bool FindMask( const CAssetSubMesh& subMesh, const CORE::CString& mask, CAssetTextureReference& reference );
    void ReadMasks( CMaterialSurfaceSampler& surfaces, CSurfaceTransferBaker::TMaskVector& masks, CORE::CString::StringVector& names );
    bool SavePicture( const IMAGE::TPixelMapPtr& picture, const CORE::CString& kindName, const char* use, TTextureUsage usage, Int32& texture );
    void Compare( const TBoolVector& isDone );

    CAssetScene& m_scene;
    UInt32 m_index;
    const CSurfaceTransferSettings& m_settings;
    CORE::CString m_folder;
    CORE::CString m_assetName;
    CConversionReport& m_report;
    CAssetMesh& m_mesh;
    CORE::CString m_name;
    CAssetMesh* m_source;                       /**< the mesh as it was before the reduction */
    CAssetMesh m_own;                           /**< a copy of the mesh when it was not reduced */
    CHiddenTriangleFinder::TTrianglesVector m_hidden;   /**< the triangles of the source that no view shows, which the result has none of */
    CAssetMesh m_shown;                         /**< with m_isCut what is left of a mesh that was not reduced */
    bool m_isCut;
    CORE::CDataNode m_entries;                  /**< what the extras of the scene get when the mesh is done */
    Int32 m_node;                               /**< the first node that shows the mesh, -1 for none */
    Float32 m_scale;                            /**< the largest scale of a node that shows it */
    MATH::TFloat32Matrix4D m_world;             /**< of that node; the identity for a skinned mesh */
    CORE::CString::StringVector m_kinds;        /**< the kinds of material that get a texture set each */
    CSurfaceTransferBaker::TInt32Vector m_jointParents;
    Float32 m_heights[ 2 ];                     /**< the lowest and the highest point of the scene */
    CSurfaceImportance m_importance;
};

/*-------------------------------------------------------------------------*/

/** Where the mesh is in the scene, and the skeleton it follows */
void
CMeshTransfer::FindPlace( void )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_scene.m_nodes.size(); ++n )
    {
        const CAssetNode& node = m_scene.m_nodes[ n ];
        if ( node.mesh != (Int32) m_index )
            continue;
        // a skin gives the vertices their place, not the node
        const bool isSkinned = node.skin >= 0 && (size_t) node.skin < m_scene.m_skins.size();
        const MATH::TFloat32Matrix4D world = isSkinned ? MATH::TFloat32Matrix4D() : m_scene.GetWorldMatrix( (UInt32) n );
        if ( m_node < 0 )
        {
            m_node = (Int32) n;
            m_world = world;
        }
        if ( !isSkinned || !m_jointParents.empty() )
            continue;
        const CAssetSkin& skin = m_scene.m_skins[ (size_t) node.skin ];
        GUCEF::map< Int32, Int32 > jointOfNode;
        for ( size_t j=0; j<skin.joints.size(); ++j )
            jointOfNode[ (Int32) skin.joints[ j ] ] = (Int32) j;
        for ( size_t j=0; j<skin.joints.size(); ++j )
        {
            Int32 parent = skin.joints[ j ] < m_scene.m_nodes.size() ? m_scene.m_nodes[ skin.joints[ j ] ].parent : -1;
            while ( parent >= 0 && jointOfNode.find( parent ) == jointOfNode.end() )
                parent = m_scene.m_nodes[ (size_t) parent ].parent;
            m_jointParents.push_back( parent >= 0 ? jointOfNode[ parent ] : -1 );
        }
    }
    m_scale = GetLargestScale( m_scene, m_index );
}

/*-------------------------------------------------------------------------*/

/** What the materials of a common texture set have to agree in */
CORE::CString
CMeshTransfer::GetKind( const CAssetSubMesh& subMesh ) const
{GUCEF_TRACE;

    if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= m_scene.m_materials.size() )
        return "opaque";
    const CAssetMaterial& material = m_scene.m_materials[ (size_t) subMesh.m_materialIndex ];
    CORE::CString kind = ALPHAMODE_MASK == material.m_alphaMode ? "cut out at " + CORE::ToString( material.m_alphaCutoff ) : CORE::CString( "opaque" );
    if ( material.m_doubleSided )
        kind += ", two sided";
    if ( material.m_unlit )
        kind += ", unlit";
    for ( CORE::CDataNode::const_iterator e = material.m_extensions.ConstBegin(); e != material.m_extensions.ConstEnd(); ++e )
        kind += ", " + (*e)->GetName() + " " + CCanonicalJson::ToJson( *(*e) );
    return kind;
}

/*-------------------------------------------------------------------------*/

void
CMeshTransfer::FindKinds( void )
{GUCEF_TRACE;

    CORE::CString::StringSet refused;
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = m_mesh.subMeshes[ s ];
        if ( 0 == subMesh.GetTriangleCount() )
            continue;
        const CORE::CString kind = GetKind( subMesh );
        const CORE::CString reason = CTransferSurfacePostProcessor::GetReasonToLeave( m_scene, subMesh );
        if ( !reason.IsNULLOrEmpty() )
        {
            m_report.AddInfo( CTransferSurfacePostProcessor::TypeName, m_name, "submesh " + CORE::ToString( (UInt32) s ) + " keeps its textures: " + reason );
            refused.insert( kind );
        }
    }
    // a kind with a submesh that stays keeps all of them: the source does not tell the two apart
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
    {
        const CORE::CString kind = GetKind( m_mesh.subMeshes[ s ] );
        if ( 0 != m_mesh.subMeshes[ s ].GetTriangleCount() && refused.find( kind ) == refused.end() && std::find( m_kinds.begin(), m_kinds.end(), kind ) == m_kinds.end() )
            m_kinds.push_back( kind );
    }
}

/*-------------------------------------------------------------------------*/

/** The submeshes of a mesh that a bake can change, without the hidden triangles, and the set of texture coordinates that each uses */
void
CMeshTransfer::GetPart( const CAssetMesh& mesh, const CHiddenTriangleFinder::TTrianglesVector& hidden, CAssetMesh& part, TUInt32Vector& uvSets ) const
{GUCEF_TRACE;

    CHiddenTriangleFinder::TTrianglesVector hiddenOfPart;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( mesh.subMeshes[ s ].GetTriangleCount() > 0 && std::find( m_kinds.begin(), m_kinds.end(), GetKind( mesh.subMeshes[ s ] ) ) != m_kinds.end() )
        {
            part.subMeshes.push_back( mesh.subMeshes[ s ] );
            hiddenOfPart.push_back( s < hidden.size() ? hidden[ s ] : TBoolVector() );
        }
    CHiddenTriangleFinder::Remove( part, hiddenOfPart );
    HasUsableLayout( part, uvSets );
}

/*-------------------------------------------------------------------------*/

CSurfaceTransferSettings::TMethod
CMeshTransfer::SelectMethod( CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( CSurfaceTransferSettings::METHOD_AUTO != m_settings.m_method )
    {
        reason = "the settings ask for it";
        return m_settings.m_method;
    }
    CAssetMesh source, reduced;
    TUInt32Vector sourceSets, reducedSets;
    GetPart( *m_source, m_hidden, source, sourceSets );
    GetPart( m_mesh, CHiddenTriangleFinder::TTrianglesVector(), reduced, reducedSets );
    CSurfaceTransferMethodSelector::CMeasures measures;
    measures.isReduced = m_source != &m_own;
    CSurfaceTransferMethodSelector::Measure( source, sourceSets, reduced, reducedSets, m_settings.m_maxDistance, measures );
    measures.surface = (Float32) ( GetSurface( reduced ) * m_scale * m_scale );
    measures.hasTextures = false;
    GUCEF::map< CORE::CString, GUCEF::set< Int32 > > materialsOfKind;
    for ( size_t s=0; s<reduced.subMeshes.size(); ++s )
    {
        const Int32 index = reduced.subMeshes[ s ].m_materialIndex;
        materialsOfKind[ GetKind( reduced.subMeshes[ s ] ) ].insert( index );
        if ( index < 0 || (size_t) index >= m_scene.m_materials.size() )
            continue;
        const CAssetMaterial& material = m_scene.m_materials[ (size_t) index ];
        const CAssetTextureReference* const slots[] = { &material.m_baseColorTexture, &material.m_normalTexture, &material.m_metallicRoughnessTexture, &material.m_occlusionTexture, &material.m_emissiveTexture };
        for ( size_t i=0; i<sizeof( slots ) / sizeof( slots[ 0 ] ); ++i )
            if ( slots[ i ]->IsUsed() )
            {
                measures.hasTextures = true;
                // a transform of the texture repeats it like coordinates beyond its sides
                measures.isTiling = measures.isTiling || ( slots[ i ]->hasTransform && ( fabsf( slots[ i ]->tiling[ 0 ] ) > 1.001f || fabsf( slots[ i ]->tiling[ 1 ] ) > 1.001f ) );
            }
    }
    measures.materials = 1;
    for ( GUCEF::map< CORE::CString, GUCEF::set< Int32 > >::const_iterator k = materialsOfKind.begin(); k != materialsOfKind.end(); ++k )
        measures.materials = std::max( measures.materials, (UInt32) (*k).second.size() );
    return CSurfaceTransferMethodSelector::Select( measures, reason );
}

/*-------------------------------------------------------------------------*/

bool
CMeshTransfer::Run( void )
{GUCEF_TRACE;

    UInt32 targetTriangles = 0;
    const bool needsLayout = m_scene.m_surfaceTransferSource.NeedsLayout( m_index, targetTriangles );
    const bool isChanged = Transfer( needsLayout );
    if ( isChanged )
    {
        // the sidecar tells it too: a conversion that is taken from the cache has no report of its steps
        CORE::CDataNode* list = m_scene.m_extras.FindChild( CTransferSurfacePostProcessor::ExtrasName );
        if ( GUCEF_NULL == list )
            list = m_scene.m_extras.AddChild( CTransferSurfacePostProcessor::ExtrasName, GUCEF_DATATYPE_ARRAY );
        for ( CORE::CDataNode::const_iterator e = m_entries.ConstBegin(); e != m_entries.ConstEnd(); ++e )
            list->AddChild( *(*e) );
    }
    else
    if ( needsLayout )
        Restore( targetTriangles );
    return isChanged;
}

/*-------------------------------------------------------------------------*/

/** Reduces the source again in the way that keeps the texture layout, for a mesh that has lost it and got no new one */
void
CMeshTransfer::Restore( UInt32 targetTriangles )
{GUCEF_TRACE;

    const CAssetMesh* const source = m_scene.m_surfaceTransferSource.FindMesh( m_index );
    if ( GUCEF_NULL == source )
        return;
    CMeshSimplifySettings simplify;
    CORE::CString problem;
    const CORE::CDataNode* const simplifySettings = m_scene.m_settings.FindChild( CSimplifyMeshesPostProcessor::TypeName );
    if ( GUCEF_NULL != simplifySettings )
        simplify.Deserialize( *simplifySettings, problem );
    const CHiddenTriangleFinder::TTrianglesVector* const hidden = m_scene.m_surfaceTransferSource.FindHiddenTriangles( m_index );
    CAssetMesh shown( *source ), reduced;
    if ( GUCEF_NULL != hidden )
        CHiddenTriangleFinder::Remove( shown, *hidden );
    CMeshSimplifyLevel level;
    const bool isReduced = CSimplifyMeshesPostProcessor::ReduceForTransfer( m_scene, m_index, shown, CHiddenTriangleFinder::TTrianglesVector(), simplify, m_settings, targetTriangles, false, reduced, level );
    m_mesh = isReduced ? reduced : shown;
    m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "there is no new layout: the mesh was reduced again with its own layout and textures" + ( isReduced ? ": " + level.ToString() : CORE::CString::Empty ) );
}

/*-------------------------------------------------------------------------*/

/** False when the mesh is as it was; with 'needsLayout' also when a part of it is */
bool
CMeshTransfer::Transfer( bool needsLayout )
{GUCEF_TRACE;

    if ( 0 == m_mesh.GetTriangleCount() || CSurfaceTransferSettings::METHOD_LEAVE == m_settings.m_method )
        return false;
    if ( !CIndexOrderOptimiser::CanRenumber( m_scene, m_index ) )
    {
        m_report.AddSkipped( CTransferSurfacePostProcessor::TypeName, m_name, "a cloth addresses the vertices by their number: the mesh keeps its textures" );
        return false;
    }
    m_source = m_scene.m_surfaceTransferSource.FindMesh( m_index );
    if ( GUCEF_NULL == m_source )
    {
        m_own = m_mesh;
        m_source = &m_own;
    }
    else
        m_hidden = *m_scene.m_surfaceTransferSource.FindHiddenTriangles( m_index );
    FindPlace();
    FindKinds();
    if ( m_kinds.empty() )
        return false;
    CORE::CString reason;
    CSurfaceTransferSettings::TMethod method = CSurfaceTransferSettings::METHOD_NEWLAYOUT;
    if ( needsLayout )
        reason = "the vertices moved to fit the source";
    else
        method = SelectMethod( reason );
    if ( CSurfaceTransferSettings::METHOD_LEAVE == method || CSurfaceTransferSettings::METHOD_KEEP == method )
    {
        m_report.AddInfo( CTransferSurfacePostProcessor::TypeName, m_name, "method " + CSurfaceTransferSettings::MethodToString( method ) + ", as " + reason + ": the mesh keeps its layout and textures" );
        return false;
    }
    if ( CSurfaceTransferSettings::METHOD_NEWLAYOUT == method && m_source == &m_own && m_settings.m_removesHidden && CHiddenTriangleFinder::CanRemove( m_scene, m_index ) )
    {
        const UInt32 count = CHiddenTriangleFinder::Find( m_scene, m_index, m_settings.GetLowestView(), m_hidden );
        if ( count > 0 )
        {
            m_shown = m_mesh;
            CHiddenTriangleFinder::Remove( m_shown, m_hidden );
            m_isCut = true;
            m_report.AddInfo( CTransferSurfacePostProcessor::TypeName, m_name, CORE::UInt32ToString( count ) + " triangles that no view shows are left out" );
        }
    }
    // the submeshes that belong to the source of a kind have to be known before the materials change
    TBoolVector isDone( m_kinds.size(), false );
    bool isChanged = false;
    for ( UInt32 k=0; k<(UInt32) m_kinds.size(); ++k )
    {
        isDone[ k ] = TransferKind( k, method, reason );
        isChanged = isChanged || isDone[ k ];
        if ( needsLayout && !isDone[ k ] )
            return false;
    }
    if ( isChanged && m_settings.m_compares )
        Compare( isDone );
    return isChanged;
}

/*-------------------------------------------------------------------------*/

/** Whether the texture coordinates of the material are inside the texture and all submeshes have one material; the sets that they use */
bool
CMeshTransfer::HasUsableLayout( const CAssetMesh& mesh, TUInt32Vector& uvSets ) const
{GUCEF_TRACE;

    bool isUsable = true;
    uvSets.assign( mesh.subMeshes.size(), 0 );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        if ( subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < m_scene.m_materials.size() )
        {
            const CAssetMaterial& material = m_scene.m_materials[ (size_t) subMesh.m_materialIndex ];
            const CAssetTextureReference* const slots[] = { &material.m_baseColorTexture, &material.m_normalTexture, &material.m_metallicRoughnessTexture, &material.m_occlusionTexture, &material.m_emissiveTexture };
            for ( size_t i=0; i<sizeof( slots ) / sizeof( slots[ 0 ] ); ++i )
                if ( slots[ i ]->IsUsed() )
                {
                    uvSets[ s ] = slots[ i ]->texCoord;
                    break;
                }
        }
        isUsable = isUsable && uvSets[ s ] < CAssetSubMesh::MaxUvSets && subMesh.m_uvSets[ uvSets[ s ] ].size() >= (size_t) subMesh.GetVertexCount() * 2 && subMesh.m_materialIndex == mesh.subMeshes[ 0 ].m_materialIndex;
        for ( size_t i=0; isUsable && i<subMesh.m_uvSets[ uvSets[ s ] ].size(); ++i )
            isUsable = subMesh.m_uvSets[ uvSets[ s ] ][ i ] >= -1.0e-3f && subMesh.m_uvSets[ uvSets[ s ] ][ i ] <= 1.001f;
    }
    return isUsable;
}

/*-------------------------------------------------------------------------*/

/** 'places' has the numbers of the submeshes in the mesh of the scene */
UInt32
CMeshTransfer::GetSide( const CAssetMesh& mesh, const TUInt32Vector& places, bool hasNewLayout, const CMaterialSurfaceSampler& surfaces, bool& isGuess ) const
{GUCEF_TRACE;

    isGuess = false;
    if ( m_settings.m_textureSize > 0 )
        return m_settings.m_textureSize;
    if ( m_settings.m_pixelSizeAtNearest > 0.0f )
    {
        // only a new layout gives the parts their texels
        Float64 surface = 0.0;
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            TFloatVector densities;
            if ( hasNewLayout )
                m_importance.GetTriangleDensities( places[ s ], mesh.subMeshes[ s ], densities );
            surface += GetSurface( mesh.subMeshes[ s ], densities );
        }
        const UInt32 side = CTextureSizeRule::GetSide( surface * m_scale * m_scale, CTextureSizeRule::CoverOfNewLayout, m_settings.m_pixelSizeAtNearest, m_settings.m_quality );
        return std::max( LeastSide, std::min( MostSide, side ) );
    }

    // nothing is known about the view: about the texels that the source has
    isGuess = true;
    GUCEF::set< Int32 > pictures;
    for ( UInt32 s=0; s<surfaces.GetSurfaceCount(); ++s )
    {
        const CMaterialSurfaceSampler::CSurface& surface = surfaces.GetSurface( s );
        pictures.insert( surface.baseColour.picture >= 0 ? surface.baseColour.picture : ( surface.normal.picture >= 0 ? surface.normal.picture : surface.metallicRoughness.picture ) );
    }
    Float64 texels = 0.0;
    for ( GUCEF::set< Int32 >::const_iterator p = pictures.begin(); p != pictures.end(); ++p )
    {
        UInt32 width = 0, height = 0;
        if ( surfaces.GetPictureSize( *p, width, height ) )
            texels += (Float64) width * height;
    }
    const UInt32 side = texels > 0.0 ? CTextureSizeRule::ToPowerOfTwo( sqrt( texels ) ) : SideWithoutView / 2;
    return std::max( LeastSide, std::min( SideWithoutView, side ) );
}

/*-------------------------------------------------------------------------*/

/** Texture coordinates and tangents for the bake. The triangles stay in their order */
bool
CMeshTransfer::MakeLayout( CAssetMesh& mesh, const TUInt32Vector& places, CSurfaceTransferSettings::TMethod method, const TUInt32Vector& oldSets, TUInt32Vector& uvSets, UInt32& side, UInt32& islands, Float32& cover, CORE::CString& problem ) const
{GUCEF_TRACE;

    uvSets = oldSets;
    islands = 0;
    cover = 0.0f;
    if ( CSurfaceTransferSettings::METHOD_REBAKE != method )
    {
        const bool isPacked = CSurfaceTransferSettings::METHOD_PACK == method;
        LIGHTBAKE::CUvChartPacker packer;
        packer.SetLayout( isPacked ? LIGHTBAKE::CUvChartPacker::LAYOUT_PACK_ISLANDS : LIGHTBAKE::CUvChartPacker::LAYOUT_NEW );
        packer.SetIsBlockAligned( true );
        packer.SetHardEdgeAngle( HardEdgeAngle );
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            LIGHTBAKE::CUvChartPacker::TVector3Vector positions, normals;
            LIGHTBAKE::CUvChartPacker::TVector2Vector uvs;
            LIGHTBAKE::CUvChartPacker::TFloatVector weights;
            TFloatVector densities;
            m_importance.GetTriangleDensities( places[ s ], subMesh, densities );
            for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
            {
                positions.push_back( LIGHTBAKE::TVector3( subMesh.m_positions[ (size_t) v*3 ], subMesh.m_positions[ (size_t) v*3+1 ], subMesh.m_positions[ (size_t) v*3+2 ] ) );
                normals.push_back( LIGHTBAKE::TVector3( subMesh.m_normals[ (size_t) v*3 ], subMesh.m_normals[ (size_t) v*3+1 ], subMesh.m_normals[ (size_t) v*3+2 ] ) );
                if ( isPacked )
                {
                    const TFloatVector& from = subMesh.m_uvSets[ oldSets[ s ] ];
                    if ( from.size() < ( (size_t) v + 1 ) * 2 )
                    {
                        problem = "submesh " + CORE::ToString( (UInt32) s ) + " has no texture coordinates";
                        return false;
                    }
                    uvs.push_back( LIGHTBAKE::TVector2( from[ (size_t) v*2 ], from[ (size_t) v*2+1 ] ) );
                }
            }
            for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
            {
                const TVector3 a( positions[ subMesh.m_indices[ i ] ].x, positions[ subMesh.m_indices[ i ] ].y, positions[ subMesh.m_indices[ i ] ].z );
                const TVector3 b( positions[ subMesh.m_indices[ i+1 ] ].x, positions[ subMesh.m_indices[ i+1 ] ].y, positions[ subMesh.m_indices[ i+1 ] ].z );
                const TVector3 c( positions[ subMesh.m_indices[ i+2 ] ].x, positions[ subMesh.m_indices[ i+2 ] ].y, positions[ subMesh.m_indices[ i+2 ] ].z );
                const TVector3 normal = ( b - a ).Cross( c - a );
                TVector3 up( m_world( 1, 0 ) * normal.x + m_world( 1, 1 ) * normal.y + m_world( 1, 2 ) * normal.z, 0.0f, 0.0f );
                const Float32 length = normal.GetLength() * m_scale;
                const Float32 upwards = length > 0.0f ? up.x / length : 0.0f;
                weights.push_back( densities[ i / 3 ] * ( upwards > LevelSide ? TopWeight : ( upwards < -LevelSide ? BottomWeight : 1.0f ) ) );
            }
            if ( isPacked )
                weights.clear();
            if ( !packer.AddMesh( positions, normals, uvs, subMesh.m_indices, weights ) )
            {
                problem = "submesh " + CORE::ToString( (UInt32) s ) + " cannot be laid out";
                return false;
            }
        }
        for ( ;; )
        {
            packer.SetPageSize( side );
            packer.SetPadding( std::max( LeastPadding, side / PaddingPart ) );
            if ( packer.Generate( GUCEF_NULL, problem ) )
                break;
            // many small islands need room for their borders
            if ( side * 2 > MostSide )
                return false;
            side *= 2;
        }
        islands = packer.GetChartCount();
        cover = packer.GetCover();
        const UInt32 set = 0 == m_mesh.lightmapUvSet ? 1 : 0;
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            const LIGHTBAKE::CUvAtlasMesh& layout = packer.GetMesh( (UInt32) s );
            const UInt32 oldCount = subMesh.GetVertexCount();
            TUInt32Vector sources( layout.GetVertexCount() );
            for ( UInt32 v=0; v<layout.GetVertexCount(); ++v )
                sources[ v ] = layout.GetSourceVertex( v );
            CMeshPreparation::AppendVertexCopies( subMesh, sources );
            subMesh.m_uvSets[ set ].resize( (size_t) subMesh.GetVertexCount() * 2, 0.0f );
            for ( UInt32 v=0; v<layout.GetVertexCount(); ++v )
            {
                subMesh.m_uvSets[ set ][ ( (size_t) oldCount + v ) * 2 ] = layout.GetLightmapUv( v ).x;
                subMesh.m_uvSets[ set ][ ( (size_t) oldCount + v ) * 2 + 1 ] = layout.GetLightmapUv( v ).y;
            }
            subMesh.m_indices.clear();
            TUInt32Vector all;
            for ( UInt32 t=0; t<layout.GetTriangleCount(); ++t )
            {
                all.push_back( t );
                for ( UInt32 c=0; c<3; ++c )
                    subMesh.m_indices.push_back( oldCount + layout.GetIndex( t, c ) );
            }
            // the sets of the old textures go, except below one that is needed
            for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
                if ( u != set && (Int32) u > m_mesh.lightmapUvSet )
                    subMesh.m_uvSets[ u ].clear();
            subMesh.m_tangents.clear();
            CAssetSubMesh compact;
            subMesh.ExtractTriangles( all, compact );
            subMesh = compact;
            uvSets[ s ] = set;
        }
    }
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( !CMeshPreparation::GenerateTangents( mesh.subMeshes[ s ], uvSets[ s ] ) )
        {
            problem = "submesh " + CORE::ToString( (UInt32) s ) + " gets no tangents";
            return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshTransfer::SavePicture( const IMAGE::TPixelMapPtr& picture, const CORE::CString& kindName, const char* use, TTextureUsage usage, Int32& texture )
{GUCEF_TRACE;

    texture = -1;
    if ( picture.IsNULL() )
        return true;
    // another conversion of the same asset can be reading the picture: it is there as a whole or not at all
    static MT::CTAtomic< UInt32 > serial( 0 );
    const CORE::CString path = CVfsPaths::Join( m_folder, kindName + "_" + use + ".png" );
    const CORE::CString partPath = path + "." + CORE::UInt32ToString( ++serial ) + ".part";
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !CTextureBaker::SavePng( partPath, *picture ) || !vfs.MoveFile( partPath, path, true ) )
    {
        vfs.DeleteFile( partPath, true );
        m_report.AddError( CTransferSurfacePostProcessor::TypeName, m_name, "the picture " + path + " cannot be written" );
        return false;
    }
    m_report.AddOutputFile( path, CORE::CString::StringVector() );
    if ( TEXTUREUSAGE_COUNT == usage )
        return true;
    CAssetTexture made;
    made.m_name = m_assetName + "_" + kindName + "_" + use;
    made.m_sources.push_back( path );
    made.m_usage = usage;
    made.m_wrapS = IMAGE::WRAPMODE_CLAMP;
    made.m_wrapT = IMAGE::WRAPMODE_CLAMP;
    made.m_maxSize = std::max( picture->GetWidthInPixels(), picture->GetHeightInPixels() );
    texture = (Int32) m_scene.m_textures.size();
    m_scene.m_textures.push_back( made );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The texture that the material of a submesh has under a name: one of its masks, or a picture that the source material names */
bool
CMeshTransfer::FindMask( const CAssetSubMesh& subMesh, const CORE::CString& mask, CAssetTextureReference& reference )
{GUCEF_TRACE;

    if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= m_scene.m_materials.size() )
        return false;
    const CAssetMaterial& material = m_scene.m_materials[ (size_t) subMesh.m_materialIndex ];
    const CAssetMaterialMask* const known = material.FindMask( mask );
    if ( GUCEF_NULL != known )
    {
        reference = known->m_texture;
        return reference.IsUsed();
    }
    const CORE::CString path = material.m_source.textures.GetAttributeValue( mask ).AsString( CORE::CString::Empty, true );
    if ( path.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) )
        return false;
    // it goes with the textures that no material uses
    CAssetTexture picture;
    picture.m_name = mask;
    picture.m_sources.push_back( path );
    picture.m_usage = TEXTUREUSAGE_MASK;
    reference = CAssetTextureReference( (Int32) m_scene.m_textures.size(), material.m_baseColorTexture.texCoord );
    m_scene.m_textures.push_back( picture );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshTransfer::ReadMasks( CMaterialSurfaceSampler& surfaces, CSurfaceTransferBaker::TMaskVector& masks, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( size_t m=0; m<m_settings.m_masks.size(); ++m )
    {
        CSurfaceTransferBaker::CMask mask;
        bool isFound = false;
        for ( size_t s=0; s<surfaces.GetMesh()->subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = surfaces.GetMesh()->subMeshes[ s ];
            CMaterialSurfaceSampler::CMap map;
            CAssetTextureReference reference;
            CORE::CString problem;
            if ( FindMask( subMesh, m_settings.m_masks[ m ], reference ) && !surfaces.AddDataMap( m_scene, m_scene.m_materials[ (size_t) subMesh.m_materialIndex ].m_name, reference, map, m_report, problem ) )
                m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the mask " + m_settings.m_masks[ m ] + " is not carried over: " + problem );
            isFound = isFound || map.picture >= 0;
            mask.maps.push_back( map );
        }
        if ( isFound )
        {
            masks.push_back( mask );
            names.push_back( m_settings.m_masks[ m ] );
        }
        else
            m_report.AddInfo( CTransferSurfacePostProcessor::TypeName, m_name, "no material has the mask " + m_settings.m_masks[ m ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshTransfer::TransferKind( UInt32 kind, CSurfaceTransferSettings::TMethod method, const CORE::CString& reason )
{GUCEF_TRACE;

    // the submeshes of the kind, of the mesh and of its source
    TUInt32Vector places;
    CAssetMesh target;
    target.name = m_name;
    Int32 firstMaterial = -1;
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
        if ( m_mesh.subMeshes[ s ].GetTriangleCount() > 0 && GetKind( m_mesh.subMeshes[ s ] ) == m_kinds[ kind ] )
        {
            places.push_back( (UInt32) s );
            target.subMeshes.push_back( m_isCut ? m_shown.subMeshes[ s ] : m_mesh.subMeshes[ s ] );
            if ( !target.subMeshes.back().HasNormals() )
                target.subMeshes.back().GenerateFlatNormals();
            if ( firstMaterial < 0 )
                firstMaterial = m_mesh.subMeshes[ s ].m_materialIndex;
        }
    TBoolVector isOccluder( m_source->subMeshes.size(), false );
    CAssetMesh part;
    CHiddenTriangleFinder::TTrianglesVector hiddenOfPart;
    bool isWhole = true;
    for ( size_t s=0; s<m_source->subMeshes.size(); ++s )
        isWhole = isWhole && GetKind( m_source->subMeshes[ s ] ) == m_kinds[ kind ];
    for ( size_t s=0; s<m_source->subMeshes.size() && !isWhole; ++s )
    {
        const CAssetSubMesh& subMesh = m_source->subMeshes[ s ];
        if ( GetKind( subMesh ) == m_kinds[ kind ] )
        {
            part.subMeshes.push_back( subMesh );
            hiddenOfPart.push_back( s < m_hidden.size() ? m_hidden[ s ] : TBoolVector() );
        }
        else
            isOccluder[ s ] = subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= m_scene.m_materials.size() || ALPHAMODE_OPAQUE == m_scene.m_materials[ (size_t) subMesh.m_materialIndex ].m_alphaMode;
    }

    TUInt32Vector oldSets, uvSets;
    const bool isUsable = HasUsableLayout( target, oldSets );
    if ( CSurfaceTransferSettings::METHOD_REBAKE == method && !isUsable )
    {
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the layout cannot be baked again, as it repeats or has several materials: a new one is made" );
        method = CSurfaceTransferSettings::METHOD_NEWLAYOUT;
    }
    const bool isPacked = CSurfaceTransferSettings::METHOD_PACK == method;
    const CAssetMesh before( isPacked ? target : CAssetMesh() );
    CMaterialSurfaceSampler surfaces;
    CORE::CString problem;
    if ( !surfaces.SetMesh( m_scene, isPacked ? before : ( isWhole ? *m_source : part ), m_report, problem ) )
    {
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the mesh keeps its textures: " + problem );
        return false;
    }
    bool isGuess = false;
    UInt32 islands = 0;
    Float32 cover = 0.0f;
    const bool hasNewLayout = CSurfaceTransferSettings::METHOD_NEWLAYOUT == method;
    const UInt32 wantedSide = GetSide( target, places, hasNewLayout, surfaces, isGuess );
    UInt32 side = wantedSide;
    if ( !MakeLayout( target, places, method, oldSets, uvSets, side, islands, cover, problem ) )
    {
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the mesh keeps its layout and textures: " + problem );
        return false;
    }
    if ( side != wantedSide )
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the islands do not fit in " + CORE::UInt32ToString( wantedSide ) + " texels a side: the textures have " + CORE::UInt32ToString( side ) );

    CSurfaceTransferBaker::CInput input;
    input.source = &surfaces;
    input.target = &target;
    input.uvSets = uvSets;
    input.isSameTriangles = isPacked;
    input.hiddenTriangles = isWhole ? m_hidden : hiddenOfPart;
    if ( !isWhole )
    {
        input.occluders = m_source;
        input.isOccluder = isOccluder;
    }
    input.jointParents = m_jointParents;
    input.side = side;
    input.up = TVector3( m_world( 1, 0 ), m_world( 1, 1 ), m_world( 1, 2 ) );
    input.lowestHeight = m_heights[ 0 ] - m_world( 1, 3 );
    input.highestHeight = m_heights[ 1 ] - m_world( 1, 3 );
    CORE::CString::StringVector maskNames;
    ReadMasks( surfaces, input.masks, maskNames );
    CSurfaceTransferSettings settings( m_settings );
    if ( firstMaterial >= 0 && (size_t) firstMaterial < m_scene.m_materials.size() && m_scene.m_materials[ (size_t) firstMaterial ].m_unlit )
        settings.m_colourOcclusion = settings.m_heightGradient = settings.m_curvature = 0.0f;
    CSurfaceTransferBaker::CResult baked;
    if ( !CSurfaceTransferBaker::Bake( input, settings, baked, problem ) )
    {
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the mesh keeps its layout and textures: " + problem );
        return false;
    }

    // the material: what the textures hold is not a factor any more
    CAssetMaterial material;
    if ( firstMaterial >= 0 && (size_t) firstMaterial < m_scene.m_materials.size() )
    {
        const CAssetMaterial& from = m_scene.m_materials[ (size_t) firstMaterial ];
        material.m_alphaMode = from.m_alphaMode;
        material.m_alphaCutoff = from.m_alphaCutoff;
        material.m_doubleSided = from.m_doubleSided;
        material.m_unlit = from.m_unlit;
        material.m_emissiveExposureWeight = from.m_emissiveExposureWeight;
        material.m_extensions = from.m_extensions;
    }
    const CORE::CString kindName = "surface" + CORE::UInt32ToString( m_index ) + ( m_kinds.size() > 1 ? "_" + CORE::UInt32ToString( kind ) : CORE::CString::Empty );
    material.m_name = m_assetName + "_" + kindName;
    Int32 colour = -1, normal = -1, normalisedNormal = -1, surface = -1, emission = -1;
    if ( !SavePicture( baked.colour, kindName, "colour", TEXTUREUSAGE_COLOUR, colour ) || !SavePicture( baked.emission, kindName, "emission", TEXTUREUSAGE_COLOUR, emission ) ||
         ( !material.m_unlit && ( !SavePicture( baked.normal, kindName, "normal", TEXTUREUSAGE_NORMAL, normal ) || !SavePicture( baked.normalisedNormal, kindName, "normal_normalised", TEXTUREUSAGE_NORMAL, normalisedNormal ) ||
                                  !SavePicture( baked.surface, kindName, "surface", TEXTUREUSAGE_MASK, surface ) ) ) )
        return false;
    // it is for people who look at the bake, no texture of the model
    Int32 none = -1;
    if ( !SavePicture( baked.missed, kindName, "missed", TEXTUREUSAGE_COUNT, none ) )
        return false;
    const UInt32 set = uvSets[ 0 ];
    for ( size_t m=0; m<baked.masks.size(); ++m )
    {
        Int32 mask = -1;
        const CORE::CString use = "mask" + CORE::UInt32ToString( (UInt32) m );
        if ( !SavePicture( baked.masks[ m ], kindName, use.C_String(), TEXTUREUSAGE_MASK, mask ) )
            return false;
        material.m_masks.push_back( CAssetMaterialMask( maskNames[ m ], CAssetTextureReference( mask, set ) ) );
    }
    for ( UInt32 c=0; c<4; ++c )
        material.m_baseColorFactor[ c ] = baked.colourFactor[ c ];
    material.m_roughnessFactor = baked.roughnessFactor;
    material.m_metallicFactor = baked.metalnessFactor;
    if ( colour >= 0 )
        material.m_baseColorTexture = CAssetTextureReference( colour, set );
    if ( normal >= 0 )
        material.m_normalTexture = CAssetTextureReference( normal, set );
    if ( normalisedNormal >= 0 )
        material.m_normalisedNormalTexture = CAssetTextureReference( normalisedNormal, set );
    if ( surface >= 0 )
        material.m_metallicRoughnessTexture = CAssetTextureReference( surface, set );
    if ( surface >= 0 && baked.hasOcclusion )
        material.m_occlusionTexture = CAssetTextureReference( surface, set );
    if ( emission >= 0 )
        material.m_emissiveTexture = CAssetTextureReference( emission, set );
    // the factor of glTF ends at 1, the rest is the strength
    const Float32 peak = std::max( 1.0f, std::max( baked.emissionFactor[ 0 ], std::max( baked.emissionFactor[ 1 ], baked.emissionFactor[ 2 ] ) ) );
    for ( UInt32 c=0; c<3; ++c )
        material.m_emissiveFactor[ c ] = baked.emissionFactor[ c ] / peak;
    material.m_emissiveStrength = peak;
    const Int32 index = (Int32) m_scene.m_materials.size();
    m_scene.m_materials.push_back( material );
    for ( size_t s=0; s<target.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = target.subMeshes[ s ];
        subMesh.m_materialIndex = index;
        if ( subMesh.m_coloursAreBaseColour )
        {
            // they are in the textures
            subMesh.m_colours.clear();
            subMesh.m_coloursAreBaseColour = false;
        }
        m_mesh.subMeshes[ places[ s ] ] = subMesh;
    }

    const CORE::CString methodName = CSurfaceTransferSettings::MethodToString( method );
    CORE::CString message = "method " + methodName + ", as " + reason + ": " + m_kinds[ kind ].SubstrFromRange( 0, std::min( 60u, m_kinds[ kind ].Length() ) ) + ", " + CORE::UInt32ToString( side ) + " x " + CORE::UInt32ToString( side ) + " texels";
    if ( isGuess )
        message += " (from the textures of the source, as the size of a pixel at the nearest view is not known)";
    if ( islands > 0 )
        message += ", " + CORE::UInt32ToString( islands ) + " islands that cover " + Percent( cover );
    if ( !isPacked )
        message += ", no hit for " + Percent( baked.missedPart ) + " of the samples";
    const CORE::CString tuning = settings.HasMap( CSurfaceTransferSettings::MAP_COLOUR ) ? CSurfaceTuner( settings ).ToString() : CORE::CString::Empty;
    if ( hasNewLayout && !m_importance.IsEven() )
        message += ", more or fewer texels by the importance of the parts";
    if ( !tuning.IsNULLOrEmpty() )
        message += ", the colours are tuned (" + tuning + ")";
    if ( baked.missedPart > MissedLimit )
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, message + ", which is more than " + Percent( MissedLimit ) + ": they have the surface of the closest place" );
    else
        m_report.AddInfo( CTransferSurfacePostProcessor::TypeName, m_name, message );
    if ( baked.partBeyond > 0.0f )
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, Percent( baked.partBeyond ) + " of the surface is in triangles that are farther from the source than maxDistance (" + CORE::ToString( m_settings.m_maxDistance ) + " of the largest side)" );

    CORE::CDataNode* const made = m_entries.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    made->SetAttribute( "mesh", m_name );
    made->SetAttribute( "material", material.m_name );
    made->SetAttribute( "method", methodName );
    made->SetAttribute( "reason", reason );
    made->SetAttribute( "textureSize", side );
    made->SetAttribute( "tangentFrame", CSurfaceTransferSettings::TangentFrameToString( m_settings.m_tangentFrame ) );
    if ( !tuning.IsNULLOrEmpty() )
        made->SetAttribute( "tuning", tuning );
    made->SetAttribute( "islands", islands );
    made->SetAttribute( "cover", cover );
    made->SetAttribute( "missed", baked.missedPart );
    if ( !baked.missed.IsNULL() )
        made->SetAttribute( "missedPicture", kindName + "_missed.png" );
    made->SetAttribute( "deviation", baked.largestDeviation * m_scale );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Compares what was baked with its source, as the first node shows it */
void
CMeshTransfer::Compare( const TBoolVector& isDone )
{GUCEF_TRACE;

    CAssetMesh source, result;
    for ( UInt32 k=0; k<(UInt32) m_kinds.size(); ++k )
    {
        if ( !isDone[ k ] )
            continue;
        for ( size_t s=0; s<m_source->subMeshes.size(); ++s )
            if ( m_source->subMeshes[ s ].GetTriangleCount() > 0 && GetKind( m_source->subMeshes[ s ] ) == m_kinds[ k ] )
            {
                source.subMeshes.push_back( m_source->subMeshes[ s ] );
                m_source->subMeshes[ s ] = CAssetSubMesh();     // it can be large, and nothing needs it any more
            }
        for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
            if ( m_mesh.subMeshes[ s ].GetTriangleCount() > 0 && GetKind( m_mesh.subMeshes[ s ] ) == m_kinds[ k ] )
                result.subMeshes.push_back( m_mesh.subMeshes[ s ] );
    }
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
        source.subMeshes[ s ].Transform( m_world );
    for ( size_t s=0; s<result.subMeshes.size(); ++s )
        result.subMeshes[ s ].Transform( m_world );

    CSurfaceComparison::CResult comparison;
    CORE::CString problem;
    if ( !CSurfaceComparison::Compare( m_scene, source, m_scene, result, m_settings.m_comparison, comparison, m_report, problem ) )
    {
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "the result cannot be compared with the source: " + problem );
        return;
    }
    CSurfaceComparison::Report( comparison, m_settings.m_comparison, m_name, m_report );

    const CORE::CString fileName = "surface" + CORE::UInt32ToString( m_index );
    IMAGE::TPixelMapPtr sheet;
    Int32 none = -1;
    if ( !CSurfaceComparison::MakeContactSheet( comparison, SheetCellSide, sheet, problem ) )
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, "there is no contact sheet: " + problem );
    else
        SavePicture( sheet, fileName, "comparison", TEXTUREUSAGE_COUNT, none );

    CORE::CDataNode document( "comparison", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "mesh", m_name );
    document.SetAttribute( "isAboveLimit", comparison.IsAboveLimit() );
    document.SetAttribute( "difference", comparison.difference );
    document.SetAttribute( "outlineDifference", comparison.outlineDifference );
    document.SetAttribute( "localDifference", comparison.localDifference );
    document.SetAttribute( "addedFlicker", comparison.addedFlicker );
    CORE::CDataNode* const views = document.AddChild( "views", GUCEF_DATATYPE_ARRAY );
    for ( size_t v=0; v<comparison.views.size(); ++v )
    {
        const CSurfaceComparison::CView& view = comparison.views[ v ];
        CORE::CDataNode* const entry = views->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "distance", view.distance );
        entry->SetAttribute( "elevation", view.elevation );
        entry->SetAttribute( "direction", view.direction );
        entry->SetAttribute( "difference", view.difference );
        entry->SetAttribute( "outlineDifference", view.outlineDifference );
        entry->SetAttribute( "localDifference", view.localDifference );
        entry->SetAttribute( "addedFlicker", view.GetAddedFlicker() );
        entry->SetAttribute( "isAboveLimit", view.isAboveLimit );
    }
    const CORE::CString path = CVfsPaths::Join( m_folder, fileName + "_comparison.json" );
    if ( CCanonicalJson::Store( path, document ) )
        m_report.AddOutputFile( path, CORE::CString::StringVector() );
    else
        m_report.AddWarning( CTransferSurfacePostProcessor::TypeName, m_name, path + " cannot be written" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTransferSurfacePostProcessor::CTransferSurfacePostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransferSurfacePostProcessor::~CTransferSurfacePostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CTransferSurfacePostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CTransferSurfacePostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    // 2: the settings that leave the method open choose it from what the reduction did to the mesh
    // 3: a normal map for each tangent frame, triangles that are never seen, meshes whose vertices were moved
    // 4: the colours are tuned, masks are carried over
    // 5: important parts get more texels
    // 6: a picture of the texels whose samples missed the source
    // 7: fewer texels between the islands
    return 7;
}

/*-------------------------------------------------------------------------*/

bool
CTransferSurfacePostProcessor::IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& /* settings */ ) const
{GUCEF_TRACE;

    return !scene.m_meshes.empty() && ( GUCEF_NULL != scene.m_settings.FindChild( TypeName ) || !scene.m_surfaceTransferSource.IsEmpty() );
}

/*-------------------------------------------------------------------------*/

bool
CTransferSurfacePostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report )
{GUCEF_TRACE;

    CSurfaceTransferSettings transfer;
    CORE::CString problem;
    if ( !transfer.Deserialize( settings, problem ) )
    {
        report.AddError( TypeName, "settings", problem );
        scene.m_surfaceTransferSource.Clear();
        return false;
    }
    const CORE::CString intermediate = settings.GetAttributeValueOrChildValueByName( SettingIntermediateDir ).AsString( CORE::CString::Empty, true );
    const CORE::CString assetPath = settings.GetAttributeValueOrChildValueByName( SettingAssetPath ).AsString( CORE::CString::Empty, true );
    if ( intermediate.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
    {
        report.AddError( TypeName, assetPath, "there is no intermediate folder for the textures" );
        scene.m_surfaceTransferSource.Clear();
        return false;
    }
    // a reduction has checked them before
    if ( scene.m_surfaceTransferSource.IsEmpty() && !CSurfaceImportance::CheckParts( scene, TypeName, report ) )
        return false;
    const CORE::CString stem = CVfsPaths::WithoutExtension( assetPath );
    TransferScene( scene, transfer, CVfsPaths::Join( intermediate, "embedded/" + stem ), CVfsPaths::NameOf( stem ), report );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTransferSurfacePostProcessor::TransferScene( CAssetScene& scene, const CSurfaceTransferSettings& settings, const CORE::CString& folder, const CORE::CString& assetName, CConversionReport& report )
{GUCEF_TRACE;

    UInt32 changed = 0;
    const size_t materialCount = scene.m_materials.size();
    Float32 heights[ 2 ];
    GetHeights( scene, heights );
    CSurfacePart::TPartVector parts;
    CORE::CString problem;
    bool usesNames = true;
    CSurfaceImportance::ReadParts( scene, parts, usesNames, problem );
    CSimplifyMeshesPostProcessor::TMeshShareVector shares;
    CSimplifyMeshesPostProcessor::GetAssetTriangles( scene, shares );
    for ( UInt32 m=0; m<(UInt32) scene.m_meshes.size(); ++m )
    {
        if ( CSimplifyMeshesPostProcessor::MESHSHARE_COLLISION == shares[ m ] )
        {
            report.AddInfo( TypeName, scene.m_meshes[ m ].name, "the mesh is only the shape of a collider: it has no surface to take over" );
            // nor a look: it would keep the materials that are replaced
            for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
                scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex = -1;
            continue;
        }
        CMeshTransfer transfer( scene, m, settings, folder, assetName, heights, parts, usesNames, report );
        if ( transfer.Run() )
            ++changed;
    }
    scene.m_surfaceTransferSource.Clear();
    // materials also come for a mesh that got its own back afterwards
    if ( changed > 0 || scene.m_materials.size() != materialCount )
    {
        scene.RemoveUnusedMaterials();
        scene.RemoveUnusedTextures();
    }
    return changed;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTransferSurfacePostProcessor::GetReasonToLeave( const CAssetScene& scene, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= scene.m_materials.size() )
        return CORE::CString::Empty;
    const CAssetMaterial& material = scene.m_materials[ (size_t) subMesh.m_materialIndex ];
    if ( CAssetMaterial::DOMAIN_SURFACE != material.m_domain )
        return "its material is that of a decal";
    if ( ALPHAMODE_BLEND == material.m_alphaMode )
        return "its material is blended";
    for ( CORE::CDataNode::const_iterator e = material.m_extensions.ConstBegin(); e != material.m_extensions.ConstEnd(); ++e )
        if ( !CanCarry( *(*e) ) )
            return "its material has " + (*e)->GetName() + ", which a bake cannot carry";
    if ( ALPHAMODE_OPAQUE != material.m_alphaMode )
    {
        CMeshSimplifySettings settings;
        CORE::CString problem;
        const CORE::CDataNode* const simplify = scene.m_settings.FindChild( CSimplifyMeshesPostProcessor::TypeName );
        if ( GUCEF_NULL != simplify )
            settings.Deserialize( *simplify, problem );
        CMeshSimplifier::TUInt32Vector places;
        CMeshSimplifier::FindPlaces( subMesh.m_positions, places );
        CFoliageCardReducer* const cards = GUCEF_NEW CFoliageCardReducer( subMesh, subMesh.m_indices, places, settings, CFoliageCardReducer::MATERIAL_CUT_OUT );
        const bool isFoliage = cards->IsFoliage();
        GUCEF_DELETE cards;
        if ( isFoliage )
            return "it is made of cards of foliage";
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CTransferSurfacePostProcessor::CanReplaceLayout( const CAssetScene& scene, UInt32 meshIndex )
{GUCEF_TRACE;

    if ( meshIndex >= scene.m_meshes.size() || !CIndexOrderOptimiser::CanRenumber( scene, meshIndex ) )
        return false;
    const CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
    if ( mesh.lightmapUvSet >= 0 )
        return false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( mesh.subMeshes[ s ].GetTriangleCount() > 0 && ( !mesh.subMeshes[ s ].HasNormals() || !GetReasonToLeave( scene, mesh.subMeshes[ s ] ).IsNULLOrEmpty() ) )
            return false;
    const Float32 scale = GetLargestScale( scene, meshIndex );
    return GetSurface( mesh ) * scale * scale <= CSurfaceTransferMethodSelector::MaxTilingSurface;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
