/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include "OgreDefaultHardwareBufferManager.h"
#include "OgreMatrix3.h"

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#include "assetcookerOGRE_CMaterialScriptWriter.h"
#include "assetcookerOGRE_CSkeletonCooker.h"
#include "assetcookerOGRE_CMeshCooker.h"
#include "assetcookerOGRE_CLodCooker.h"
#include "assetcookerOGRE_CImpostorCook.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H
#include "assetcookerOGRECOMMON_CMeshLodDocument.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H ? */

#include "assetcookerOGRE_CDotSceneWriter.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H
#include "assetcookerOGRECOMMON_CGupSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CCOLLISIONWRITER_H
#include "AssetConverterLib_CCollisionWriter.h"
#define ASSETCONVERTERLIB_CCOLLISIONWRITER_H
#endif /* ASSETCONVERTERLIB_CCOLLISIONWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPREFABREADER_H
#include "assetcookerOGRECOMMON_CPrefabReader.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPREFABREADER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPREFABREADER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#include "assetcookerOGRECOMMON_CHiddenFaceNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#include "assetcookerOGRECOMMON_CAudioCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H
#include "assetcookerOGRECOMMON_CAssetEffectBuilder.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H ? */

#include "assetcookerOGRECOMMON_CFoliageCook.h"
#include "assetcookerOGRE_CRuntimeVirtualTextureCook.h"
#include "assetcookerOGRE_CInstanceExpansionCook.h"
#include "assetcookerOGRECOMMON_CSequenceCook.h"
#include "assetcookerOGRE_CStaticInstanceCollector.h"
#include "assetcookerOGRECOMMON_CSceneLookCook.h"
#include "assetcookerOGRECOMMON_CBakedLightingCook.h"
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#include "assetcookerOGRECOMMON_CWindSourceCook.h"
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#include "assetcookerOGRE_CTerrainCooker.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#include "assetcookerOGRECOMMON_CParticleScriptWriter.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#include "AssetConverterLib_CConversionSidecar.h"

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H
#include "assetcookerOGRECOMMON_CLightProfileCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRIGLOGICCOOK_H
#include "assetcookerOGRECOMMON_CRigLogicCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRIGLOGICCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRIGLOGICCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCLOTHCOOK_H
#include "assetcookerOGRECOMMON_CClothCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCLOTHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCLOTHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHAIRCOOK_H
#include "assetcookerOGRECOMMON_CHairCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHAIRCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHAIRCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_H
#include "assetcookerOGRE.h"
#define GUCEF_ASSETCOOKER_OGRE_H
#endif /* GUCEF_ASSETCOOKER_OGRE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H
#include "assetcookerOGRE_CMaterialGraphChecker.h"
#define GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H ? */

#include "assetcookerOGRE_CAssetCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/** Degrees of an angle, with rounding noise near 0 written as 0 */
static Float32
CleanDegrees( const Ogre::Radian& angle )
{GUCEF_TRACE;

    const Float32 degrees = angle.valueDegrees();
    return fabsf( degrees ) < 1.0e-4f ? 0.0f : degrees;
}

/*-------------------------------------------------------------------------*/

/** The angles of the rotation of a node for a layer of the visual effect */
static void
NodeRotationDegrees( const MATH::TFloat32Transform3D& transform, MATH::TFloat32Vector3D& degrees )
{GUCEF_TRACE;

    Ogre::Matrix3 rotation;
    Ogre::Quaternion( transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z ).ToRotationMatrix( rotation );
    Ogre::Radian yaw, pitch, roll;
    rotation.ToEulerAnglesYXZ( yaw, pitch, roll );
    degrees = MATH::TFloat32Vector3D( CleanDegrees( pitch ), CleanDegrees( yaw ), CleanDegrees( roll ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCook::CAssetCook( const ASSETCONVERTER::CCookSettings& settings       ,
                        const ASSETCONVERTER::CCookSettings::SAsset& asset  ,
                        const CORE::CString& profileDir                     ,
                        ASSETCONVERTER::CTextureCooker& textures                            ,
                        OGRECOMMON::CMaterialNameRegistry* materialNames                ,
                        ASSETCONVERTER::CConversionReport& report           )
    : m_settings( settings )
    , m_asset( asset )
    , m_profileDir( ASSETCONVERTER::CVfsPaths::Normalize( profileDir ) )
    , m_textures( textures )
    , m_report( report )
    , m_names( settings.m_resourcePath, settings.m_variantFolder, asset.GetOutputPath(), materialNames )
    , m_scene( GUCEF_NULL )
    , m_materialNames()
    , m_defaultMaterialName()
    , m_materialScript()
    , m_skeletons()
    , m_skeletonNames()
    , m_meshes()
    , m_lodPlan( settings, SourceName, report )
    , m_impostor( GUCEF_NULL )
    , m_ok( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetCook::~CAssetCook()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_skeletons.size(); ++i )
        GUCEF_DELETE m_skeletons[ i ];
    m_skeletons.clear();
    GUCEF_DELETE m_impostor;
    m_impostor = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCook::ToVfsPath( const CORE::CString& name ) const
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::Join( m_profileDir, OGRECOMMON::COutputNames::ToOutputPath( name, m_settings.m_resourcePath ) );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::AddFile( const CORE::CString& name, const CORE::CString::StringVector& referenceNames )
{GUCEF_TRACE;

    CORE::CString::StringVector references;
    for ( size_t i=0; i<referenceNames.size(); ++i )
        if ( !referenceNames[ i ].IsNULLOrEmpty() )
            references.push_back( ToVfsPath( referenceNames[ i ] ) );
    m_report.AddOutputFile( ToVfsPath( name ), references, m_settings.m_profile.m_name );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteText( const CORE::CString& name, const CORE::CString& text )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = ToVfsPath( name );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    CORE::CDynamicBuffer bytes;
    bytes.CopyFrom( ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ), text.C_String() );
    if ( !vfs.StoreAsFile( path, bytes, 0, true ) )
    {
        m_report.AddError( SourceName, path, "the file cannot be written" );
        m_ok = false;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteFoliageFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    CAssetCook* cook = static_cast< CAssetCook* >( context );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = cook->ToVfsPath( name );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, bytes, 0, true ) )
    {
        cook->m_report.AddError( SourceName, path, "the file cannot be written" );
        cook->m_ok = false;
        return false;
    }
    cook->AddFile( name, references );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteDataObjectFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    return WriteFoliageFile( context, name, bytes, references );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::ReportFile( void* context, const CORE::CString& name, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    static_cast< CAssetCook* >( context )->AddFile( name, references );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCook::CookMesh( UInt32 mesh, Int32 skin, const TUInt32Vector& manualLevelNodes, const OGRECOMMON::CLodTable::TLevelVector& manualLevels, UInt32 droppedLevels )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    for ( size_t i=0; i<m_meshes.size(); ++i )
        if ( m_meshes[ i ].mesh == mesh && m_meshes[ i ].skin == skin )
            return m_meshes[ i ].name;

    const CORE::CString name = m_names.MakeFileName( scene.m_meshes[ mesh ].name, "mesh", "mesh" + CORE::UInt32ToString( mesh ) );
    SCookedMesh cooked;
    cooked.mesh = mesh;
    cooked.skin = skin;
    cooked.name = name;
    const size_t cookedIndex = m_meshes.size();
    m_meshes.push_back( cooked );

    // the manual levels: the meshes of the other levels, cooked first
    OGRECOMMON::CLodTable::TLevelVector levels;
    CORE::CString::StringVector references;
    for ( size_t l=0; l<manualLevelNodes.size(); ++l )
    {
        const Int32 levelMesh = scene.m_nodes[ manualLevelNodes[ l ] ].mesh;
        if ( levelMesh < 0 || (UInt32) levelMesh == mesh )
        {
            m_report.AddInfo( SourceName, scene.m_nodes[ manualLevelNodes[ l ] ].name, "the LOD level shows no other mesh than the first level: left out" );
            continue;
        }
        OGRECOMMON::CLodLevel level( manualLevels[ l ] );
        level.SetManualMeshName( CookMesh( (UInt32) levelMesh, skin, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector(), 0 ) );
        if ( level.GetManualMeshName().IsNULLOrEmpty() )
            continue;
        levels.push_back( level );
        references.push_back( level.GetManualMeshName() );
    }

    // the nodes that show the mesh, whose weight channels animate its poses
    TUInt32Vector users;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh == (Int32) mesh )
            users.push_back( (UInt32) n );

    Ogre::SkeletonPtr skeleton;
    if ( skin >= 0 && (size_t) skin < m_skeletons.size() && GUCEF_NULL != m_skeletons[ skin ] )
        skeleton = m_skeletons[ skin ]->GetSkeleton();
    if ( skin >= 0 && !skeleton )
    {
        // the skeleton was refused or failed (its own error says why): the mesh is not written as a mesh without a skin
        m_report.AddError( SourceName, scene.m_meshes[ mesh ].name, "the mesh is skinned and its skeleton was not cooked: it is not cooked without its skin" );
        m_ok = false;
        m_meshes[ cookedIndex ].name.Clear();
        return CORE::CString::Empty;
    }

    // the mesh is only written: its buffers are in memory, whatever render system there is and whichever thread this is (declared before
    // the cooker, so that it outlives the mesh)
    Ogre::DefaultHardwareBufferManagerBase buffers;
    CMeshCooker cooker( scene, m_report );
    cooker.SetBufferManager( &buffers );
    cooker.SetProfile( m_settings.m_profile );
    if ( !cooker.Build( mesh, name, m_materialNames, m_defaultMaterialName, skeleton ? skin : -1, skeleton, users ) )
    {
        m_ok = false;
        m_meshes[ cookedIndex ].name.Clear();
        return CORE::CString::Empty;
    }

    // the levels that the cooked levels of the mesh come from: the manual levels or those that are generated
    UInt32 lodLevels = 0;
    OGRECOMMON::CLodTable::TLevelVector sourceLevels;
    if ( !levels.empty() )
    {
        sourceLevels = levels;
        lodLevels = CLodCooker::ApplyManualLevels( cooker.GetMesh(), levels, m_settings.m_profile.m_lodBias, m_report );
    }
    else
    {
        UInt32 vertices = 0, triangles = 0;
        CLodCooker::CountGeometry( cooker.GetMesh(), vertices, triangles );
        CORE::CString method;
        ASSETCONVERTER::CAssetLodGroup::TGeneratedVector generated;
        const OGRECOMMON::CAssetLodPlan::TGeneration generation = m_lodPlan.GetGeneration( mesh, scene.m_meshes[ mesh ].name, !manualLevelNodes.empty(), vertices, triangles, sourceLevels, method, generated );
        const OGRECOMMON::CLodGeneratorSettings generatorSettings( m_settings.m_lodSettings, scene, scene.m_meshes[ mesh ] );
        bool isComplete = true;
        const bool isSimplified = OGRECOMMON::CAssetLodPlan::GENERATION_NONE != generation && !generatorSettings.UsesEngineGenerator() &&
                                  !( OGRECOMMON::CAssetLodPlan::GENERATION_TABLE == generation && ( method.Equals( "constant", false ) || method.Equals( "collapseCost", false ) ) );
        if ( isSimplified )
        {
            if ( OGRECOMMON::CAssetLodPlan::GENERATION_TABLE == generation )
                generated.clear();
            isComplete = cooker.SimplifyLevels( generated, generatorSettings, 100.0f, m_settings.m_profile.m_lodBias, sourceLevels, lodLevels );
        }
        else
        if ( OGRECOMMON::CAssetLodPlan::GENERATION_TABLE == generation )
            lodLevels = CLodCooker::GenerateLevels( cooker.GetMesh(), sourceLevels, method, generatorSettings, m_settings.m_profile.m_lodBias, m_report );
        else
        if ( OGRECOMMON::CAssetLodPlan::GENERATION_SETTINGS == generation )
            lodLevels = CLodCooker::GenerateFromSettings( cooker.GetMesh(), generated, generatorSettings, 100.0f, m_settings.m_profile.m_lodBias, sourceLevels, m_report );
        if ( !isComplete || ( lodLevels > 0 && !isSimplified && !cooker.FitLevels() ) )
        {
            m_ok = false;
            m_meshes[ cookedIndex ].name.Clear();
            return CORE::CString::Empty;
        }
        const UInt32 startLevel = lodLevels > 0 ? m_lodPlan.GetGeneratedStartLevel() : 0;
        if ( startLevel > 0 )
        {
            droppedLevels = CLodCooker::DropFirstLevels( *cooker.GetMesh(), startLevel );
            lodLevels -= droppedLevels;
            UInt32 verticesLeft = 0, trianglesLeft = 0;
            CLodCooker::CountGeometry( cooker.GetMesh(), verticesLeft, trianglesLeft );
            m_report.AddInfo( SourceName, scene.m_meshes[ mesh ].name, "MinLod " + CORE::UInt32ToString( startLevel ) + " of the LOD settings or the profile: the first " + CORE::UInt32ToString( droppedLevels ) + " level(s) are left out, " +
                                                                     CORE::UInt32ToString( verticesLeft ) + " of " + CORE::UInt32ToString( vertices ) + " vertices stay" );
        }
    }
    if ( lodLevels > 0 )
        m_report.AddInfo( SourceName, scene.m_meshes[ mesh ].name, CORE::UInt32ToString( lodLevels ) + ( levels.empty() ? " generated" : " manual" ) + " level(s) of detail" );

    // the impostor: the last manual level of the mesh, below the levels it has. The meshes that are a level of another mesh get none, nor do skinned meshes
    if ( GUCEF_NULL != m_impostor && m_impostor->IsWanted( mesh ) && skin < 0 && !m_lodPlan.IsSecondaryMesh( mesh ) )
    {
        CORE::CString impostorMesh;
        const CImpostorCook::EOutcome outcome = m_impostor->Cook( mesh, name, impostorMesh );
        if ( CImpostorCook::OUTCOME_FAILED == outcome )
        {
            m_ok = false;
        }
        else
        if ( CImpostorCook::OUTCOME_MADE == outcome )
        {
            OGRECOMMON::CLodTable::TLevelVector applied;
            CLodCooker::SelectAppliedLevels( cooker.GetMesh(), sourceLevels, m_settings.m_profile.m_lodBias, applied );
            const Float32 lastHeight = applied.empty() ? 0.0f : applied.back().GetScreenRelativeHeight();
            OGRECOMMON::CLodLevel level;
            level.SetScreenRelativeHeight( m_impostor->GetSettings().screenRelativeHeight );
            if ( !applied.empty() && !( level.GetScreenRelativeHeight() < lastHeight ) )
            {
                level.SetScreenRelativeHeight( 0.5f * lastHeight );
                m_report.AddInfo( SourceName, scene.m_meshes[ mesh ].name, "the impostor takes over below the last level of detail, at the screen relative height " + CORE::FloatToString( level.GetScreenRelativeHeight() ) + " (the setting is not below that level)" );
            }
            level.SetManualMeshName( impostorMesh );
            if ( CLodCooker::AppendManualLevel( cooker.GetMesh(), level, lastHeight, m_settings.m_profile.m_lodBias, m_report ) )
            {
                sourceLevels = applied;
                sourceLevels.push_back( level );
                references.push_back( impostorMesh );
                ++lodLevels;
            }
            else
            {
                m_ok = false;
            }
        }
    }

    // the side data of the levels: the hysteresis per level and the first source LOD that the mesh shows
    CORE::CDataNode lodDocument;
    CORE::CString lodDocumentName;
    if ( lodLevels > 0 || droppedLevels > 0 )
    {
        OGRECOMMON::CLodTable::TLevelVector appliedLevels;
        CLodCooker::SelectAppliedLevels( cooker.GetMesh(), sourceLevels, m_settings.m_profile.m_lodBias, appliedLevels );
        if ( OGRECOMMON::CMeshLodDocument::Build( droppedLevels, appliedLevels, lodDocument ) )
            lodDocumentName = ( name.EndsWith( ".mesh" ) ? name.SubstrFromRange( 0, name.Length() - 5 ) : name ) + ".meshlod.json";
    }

    cooker.Finish();
    if ( !cooker.Save( ToVfsPath( name ) ) )
    {
        m_ok = false;
        m_meshes[ cookedIndex ].name.Clear();
        return CORE::CString::Empty;
    }
    references.push_back( m_materialScript );
    if ( skeleton && skin >= 0 && (size_t) skin < m_skeletonNames.size() )
        references.push_back( m_skeletonNames[ skin ] );
    AddFile( name, references );
    if ( !lodDocumentName.IsNULLOrEmpty() )
    {
        VFS::CVFS& lodVfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString lodPath = ToVfsPath( lodDocumentName );
        lodVfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( lodPath ) );
        if ( ASSETCONVERTER::CCanonicalJson::Store( lodPath, lodDocument ) )
        {
            CORE::CString::StringVector lodReferences;
            lodReferences.push_back( name );
            AddFile( lodDocumentName, lodReferences );
        }
        else
        {
            m_report.AddError( SourceName, lodDocumentName, "the LOD data of the mesh cannot be written" );
            m_ok = false;
        }
    }
    return name;
}

/*-------------------------------------------------------------------------*/

namespace {

/** A material of the cooked script besides those of the scene: for skinned submeshes, for those with vertex colours that belong to
 *  the base colour and for the triangles that hidden face sets hide */
class CMaterialVariant
{
    public:

    /**
     *  @param material index of the material of the scene, -1 for the default material
     *  @param skinning the line of the script that asks for the skinning, empty for none
     *  @param hasVertexTint the base colour is multiplied with the vertex colours
     */
    CMaterialVariant( const CORE::CString& name, Int32 material, const CORE::CString& skinning, bool hasVertexTint )
        : m_name( name )
        , m_material( material )
        , m_skinning( skinning )
        , m_hasVertexTint( hasVertexTint )
        , m_hiddenBy( 0 )
        , m_shownName( name )
    {GUCEF_TRACE;

    }

    /** Makes this the variant of the triangles that the hidden face sets hide */
    void SetHiddenBy( const CORE::CString& name, UInt32 hiddenBy )
    {GUCEF_TRACE;

        m_name = name;
        m_hiddenBy = hiddenBy;
    }

    const CORE::CString& GetName( void ) const { return m_name; }

    Int32 GetMaterial( void ) const { return m_material; }

    const CORE::CString& GetSkinning( void ) const { return m_skinning; }

    bool HasVertexTint( void ) const { return m_hasVertexTint; }

    UInt32 GetHiddenBy( void ) const { return m_hiddenBy; }

    /** The material that shows the triangles */
    const CORE::CString& GetShownName( void ) const { return m_shownName; }

    private:

    CORE::CString m_name;
    Int32 m_material;
    CORE::CString m_skinning;
    bool m_hasVertexTint;
    UInt32 m_hiddenBy;
    CORE::CString m_shownName;
};
typedef GUCEF::vector< CMaterialVariant > TVariantVector;

/** Adds a variant under a name that is not there yet */
void
AddVariant( TVariantVector& variants, const CMaterialVariant& variant )
{GUCEF_TRACE;

    for ( size_t v=0; v<variants.size(); ++v )
        if ( variants[ v ].GetName() == variant.GetName() )
            return;
    variants.push_back( variant );
}
}

/*-------------------------------------------------------------------------*/

Int32
CAssetCook::GetSkinOf( UInt32 node ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode& source = m_scene->m_nodes[ node ];
    if ( source.mesh < 0 || (size_t) source.mesh >= m_scene->m_meshes.size() || source.skin < 0 || (size_t) source.skin >= m_scene->m_skins.size() )
        return -1;
    const ASSETCONVERTER::CAssetMesh::TSubMeshVector& subMeshes = m_scene->m_meshes[ (size_t) source.mesh ].subMeshes;
    for ( size_t s=0; s<subMeshes.size(); ++s )
        if ( subMeshes[ s ].IsSkinned() )
            return source.skin;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::Cook( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_scene = &scene;
    m_ok = true;
    const CORE::CString stem = m_names.GetAssetStem();

    {
        // the impostors of the LOD rules ("lod": { "impostor": { ... } })
        GUCEF_DELETE m_impostor;
        m_impostor = GUCEF_NEW CImpostorCook( scene, m_names, m_textures, m_profileDir, m_settings.m_resourcePath, m_report );
        CImpostorCook::SSettings impostorSettings;
        CORE::CString impostorProblem;
        if ( !impostorSettings.Read( m_settings.m_lodSettings, impostorProblem ) )
        {
            m_report.AddWarning( SourceName, stem, "the impostor settings of the LOD rules are refused: " + impostorProblem + ": no impostors are made" );
            impostorSettings.enabled = false;
        }
        if ( impostorSettings.enabled && !impostorSettings.isForTreesOnly && m_lodPlan.IsDisabled() )
        {
            m_report.AddSkipped( SourceName, stem, "LOD policy none: no impostors are made" );
            impostorSettings.enabled = false;
        }
        impostorSettings.enabled = impostorSettings.enabled && !m_lodPlan.IsDisabled();
        m_impostor->SetSettings( impostorSettings );
        m_impostor->SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
        m_impostor->SetFileSink( &CAssetCook::WriteFoliageFile, this );
        m_impostor->SetReferenceSink( &CAssetCook::ReportFile, this );
    }
    m_lodPlan.SetCanDropGeneratedLevels( true );
    m_lodPlan.Build( scene, sidecar );

    // the materials, all in one script
    bool needsDefault = false;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            needsDefault = needsDefault || scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex < 0 || (size_t) scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex >= scene.m_materials.size();
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
        m_materialNames.push_back( m_names.MakeMaterialName( scene.m_materials[ m ].m_name, "material" + CORE::UInt32ToString( (UInt32) m ), "material:" + CORE::UInt32ToString( (UInt32) m ) ) );
    if ( needsDefault )
        m_defaultMaterialName = m_names.MakeMaterialName( "Default", "Default", "default" );

    // the outfits that are worn: the intermediate says which, the pack setting "hiddenFaceSets" (a list of names, or "none") chooses
    // others. The triangles of the body that a set hides keep their place in the mesh with a material variant per material and sets
    ASSETCONVERTER::CAssetHiddenFaceSet::THiddenFaceSetVector hiddenFaceSets( scene.m_hiddenFaceSets );
    const UInt32 activeSets = OGRECOMMON::CHiddenFaceNames::GetWornSets( hiddenFaceSets, m_settings.m_settings, SourceName, stem, m_report );
    // the variants of the materials: the skinned submeshes ask for their skinning, those with a tint for their vertex colours, the triangles that sets hide draw nothing. The
    // submeshes are prepared as CMeshCooker makes them; a mesh whose skinning is refused is told when it is cooked
    TVariantVector variants;
    UInt32 hiddenVariantCount = 0;
    GUCEF::set< std::pair< UInt32, Int32 > > cookedMeshes;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        if ( m_lodPlan.IsSecondaryNode( (UInt32) n ) || scene.m_nodes[ n ].mesh < 0 || (size_t) scene.m_nodes[ n ].mesh >= scene.m_meshes.size() )
            continue;
        const Int32 skin = GetSkinOf( (UInt32) n );
        cookedMeshes.insert( std::pair< UInt32, Int32 >( (UInt32) scene.m_nodes[ n ].mesh, skin ) );
        const TUInt32Vector& levelNodes = m_lodPlan.GetLevelNodes( (UInt32) n );
        for ( size_t l=0; l<levelNodes.size(); ++l )
            if ( scene.m_nodes[ levelNodes[ l ] ].mesh >= 0 && (size_t) scene.m_nodes[ levelNodes[ l ] ].mesh < scene.m_meshes.size() )
                cookedMeshes.insert( std::pair< UInt32, Int32 >( (UInt32) scene.m_nodes[ levelNodes[ l ] ].mesh, skin ) );
    }
    // the meshes that no node shows can be shown by particles or instances, without a skin
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        const GUCEF::set< std::pair< UInt32, Int32 > >::const_iterator known = cookedMeshes.lower_bound( std::pair< UInt32, Int32 >( (UInt32) m, -1 ) );
        if ( known == cookedMeshes.end() || (*known).first != (UInt32) m )
            cookedMeshes.insert( std::pair< UInt32, Int32 >( (UInt32) m, -1 ) );
    }
    for ( GUCEF::set< std::pair< UInt32, Int32 > >::const_iterator c = cookedMeshes.begin(); c != cookedMeshes.end(); ++c )
    {
        const UInt32 skeletonBones = (*c).second >= 0 ? (UInt32) scene.m_skins[ (size_t) (*c).second ].joints.size() : 0;
        ASSETCONVERTER::CAssetMesh prepared;
        CMeshCooker::TSkinningPlanVector plans;
        if ( !CMeshCooker::PrepareSubMeshes( scene, (*c).first, skeletonBones, m_settings.m_profile, prepared, plans, GUCEF_NULL ) )
            continue;
        for ( size_t s=0; s<prepared.subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = prepared.subMeshes[ s ];
            const Int32 material = subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < scene.m_materials.size() ? subMesh.m_materialIndex : -1;
            const CORE::CString tintedName = CMeshCooker::GetTintedMaterialName( material >= 0 ? m_materialNames[ (size_t) material ] : m_defaultMaterialName, subMesh );
            CMaterialVariant variant( CMeshCooker::GetSkinnedMaterialName( tintedName, plans[ s ], subMesh.GetUvSetCount() ),
                                      material, CMeshCooker::GetSkinningScript( plans[ s ] ), subMesh.HasBaseColourTint() );
            if ( !variant.GetSkinning().IsNULLOrEmpty() || variant.HasVertexTint() )
                AddVariant( variants, variant );
            if ( 0 == subMesh.m_hiddenBy )
                continue;
            variant.SetHiddenBy( CMeshCooker::GetHiddenFaceMaterialName( variant.GetName(), scene, subMesh.m_hiddenBy ), subMesh.m_hiddenBy );
            const size_t count = variants.size();
            AddVariant( variants, variant );
            hiddenVariantCount += (UInt32) ( variants.size() - count );
        }
    }
    if ( !hiddenFaceSets.empty() )
        m_report.AddInfo( SourceName, stem, "hidden face sets: " + ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, 0xFFFFFFFF, ", " ) + "; worn (their faces of the body are not drawn): " +
                          ( 0 == activeSets ? CORE::CString( "none" ) : ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, activeSets, ", " ) ) + "; " +
                          CORE::UInt32ToString( hiddenVariantCount ) + " material variant(s) for the hidden triangles" );

    GUCEF::vector< ASSETCONVERTER::CAssetParticleSystem > particleSystems;
    CORE::CString::StringVector particleTemplates;
    CORE::CString::StringVector particleMaterials;
    GUCEF::vector< bool > soundOnly;
    ASSETCONVERTER::CAssetGasSimulation::TGasSimulationVector gasSimulations;
    GUCEF::vector< Int32 > gasNodes;
    OGRECOMMON::CAssetEffectBuilder::ReadEffectSources( sidecar, m_names, stem, SourceName, m_report, particleSystems, particleTemplates, particleMaterials, soundOnly, gasSimulations, gasNodes );

    // the meshes of the mesh particle systems: each entry cooked, and a material per submesh of it that draws the submesh per particle
    GUCEF::vector< OGRECOMMON::CParticleScriptWriter::TMeshOutputVector > particleMeshOutputs( particleSystems.size() );
    struct SMeshParticleVariant
    {
        CORE::CString name;
        Int32 material;
        UInt32 texCoord;
        bool vertexTint;
        bool mirrored;
        UInt32 system;
    };
    GUCEF::vector< SMeshParticleVariant > meshParticleVariants;
    for ( size_t p=0; p<particleSystems.size(); ++p )
    {
        const ASSETCONVERTER::CAssetParticleSystem& system = particleSystems[ p ];
        if ( ASSETCONVERTER::PARTICLERENDER_MESH != system.renderer.mode || soundOnly[ p ] )
            continue;
        const ASSETCONVERTER::CAssetParticleSystem::SMeshParticles& settings = system.meshParticles;
        particleMeshOutputs[ p ].resize( settings.meshes.size() );
        for ( size_t e=0; e<settings.meshes.size(); ++e )
        {
            const ASSETCONVERTER::CAssetParticleSystem::SMeshEntry& entry = settings.meshes[ e ];
            if ( entry.mesh < 0 || (size_t) entry.mesh >= scene.m_meshes.size() )
            {
                m_report.AddWarning( SourceName, system.name, "entry " + CORE::UInt32ToString( (UInt32) e ) + " of the mesh particles has no mesh: it is not written" );
                continue;
            }
            ASSETCONVERTER::CAssetMesh merged;
            ASSETCONVERTER::CMeshPreparation::MergeSubMeshesByMaterial( scene.m_meshes[ (size_t) entry.mesh ], merged );
            // the instance record takes five (six with the blend) texture coordinate sets after the first free one: a mesh that
            // leaves no room cannot be drawn per particle in one pass
            UInt32 texCoord = 1;
            for ( size_t s=0; s<merged.subMeshes.size(); ++s )
                texCoord = std::max( texCoord, merged.subMeshes[ s ].GetUvSetCount() );
            const UInt32 needed = texCoord + ( settings.subUvBlend ? 6 : 5 );
            if ( needed > 8 )
            {
                m_report.AddError( SourceName, scene.m_meshes[ (size_t) entry.mesh ].name, "the mesh of the mesh particles of " + system.name + " uses " + CORE::UInt32ToString( texCoord ) +
                                   " texture coordinate sets: the instance record of the particles needs " + CORE::UInt32ToString( settings.subUvBlend ? 6 : 5 ) + " more of the 8 that a vertex can have: the entry is not written" );
                m_ok = false;
                continue;
            }
            const CORE::CString meshName = CookMesh( (UInt32) entry.mesh, -1, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector(), 0 );
            if ( meshName.IsNULLOrEmpty() )
                continue;
            const bool mirrored = entry.scale[ 0 ] * entry.scale[ 1 ] * entry.scale[ 2 ] < 0.0f;
            particleMeshOutputs[ p ][ e ].SetMeshFile( meshName );
            for ( size_t s=0; s<merged.subMeshes.size(); ++s )
            {
                SMeshParticleVariant variant;
                variant.material = merged.subMeshes[ s ].m_materialIndex >= 0 && (size_t) merged.subMeshes[ s ].m_materialIndex < scene.m_materials.size() ? merged.subMeshes[ s ].m_materialIndex : -1;
                if ( !settings.overrideMaterials.empty() )
                {
                    const Int32 over = settings.overrideMaterials.size() == 1 ? settings.overrideMaterials[ 0 ] : ( s < settings.overrideMaterials.size() ? settings.overrideMaterials[ s ] : -1 );
                    if ( over >= 0 && (size_t) over < scene.m_materials.size() )
                        variant.material = over;
                }
                else
                if ( system.renderer.material >= 0 && (size_t) system.renderer.material < scene.m_materials.size() )
                    variant.material = system.renderer.material;
                variant.texCoord = texCoord;
                variant.vertexTint = merged.subMeshes[ s ].HasBaseColourTint();
                variant.mirrored = mirrored;
                variant.system = (UInt32) p;
                const CORE::CString id = CORE::UInt32ToString( (UInt32) p ) + "." + CORE::UInt32ToString( (UInt32) e ) + "." + CORE::UInt32ToString( (UInt32) s );
                variant.name = m_names.MakeMaterialName( particleMaterials[ p ] + "/mesh" + id, "particles" + id + "/mesh", "particlemesh:" + id );
                particleMeshOutputs[ p ][ e ].AddMaterial( variant.name );
                meshParticleVariants.push_back( variant );
            }
        }
    }

    // the cooked materials that the material tracks of sequences move
    OGRECOMMON::CSequenceCook::TMaterialNameMap graphMaterialNames;
    CORE::CString::StringMap graphCollectionNames;
    OGRECOMMON::CMaterialFactors materialFactors;
    if ( !scene.m_materials.empty() || needsDefault || !particleSystems.empty() )
    {
        m_materialScript = m_names.MakeFileName( stem, "material", "asset" );
        CMaterialScriptWriter script( scene, m_textures, m_settings.m_profile, m_report );
        // a scene read back from the intermediate has its sequences in the sidecar; one that cannot be read is reported by the cook of the sequences
        ASSETCONVERTER::CAssetSequence::TSequenceVector sidecarSequences;
        if ( scene.m_sequences.empty() )
            ASSETCONVERTER::CConversionSidecar::ReadSequences( sidecar, sidecarSequences );
        script.SetSequences( scene.m_sequences.empty() ? sidecarSequences : scene.m_sequences );
        // the graphs of the materials: .gupmatgraph and .gupmpc files in the codec of the cook setting
        const CMaterialGraphChecker graphChecker;
        OGRECOMMON::CMaterialGraphCook graphs( scene, m_names, m_textures, m_report, SourceName, graphChecker );
        graphs.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
        graphs.SetFileSink( &CAssetCook::WriteFoliageFile, this );
        if ( scene.m_parameterCollections.empty() )
        {
            GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > collections;
            if ( ASSETCONVERTER::CConversionSidecar::ReadParameterCollections( sidecar, collections ) )
                graphs.SetParameterCollections( collections );
        }
        if ( scene.m_subsurfaceProfiles.empty() )
        {
            GUCEF::vector< ASSETCONVERTER::CAssetSubsurfaceProfile > profiles;
            if ( ASSETCONVERTER::CConversionSidecar::ReadSubsurfaceProfiles( sidecar, profiles ) )
                graphs.SetSubsurfaceProfiles( profiles );
        }
        script.SetGraphCook( &graphs );
        script.SetSubsurfaceSplitAvailable( m_settings.m_settings.GetAttributeValueOrChildValueByName( CMaterialScriptWriter::SubsurfaceSplitSetting ).AsBool( false ) );
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            script.AddMaterial( m_materialNames[ m ], scene.m_materials[ m ] );
        if ( needsDefault )
        {
            ASSETCONVERTER::CAssetMaterial fallback;
            fallback.m_name = "Default";
            script.AddMaterial( m_defaultMaterialName, fallback );
        }
        for ( size_t v=0; v<variants.size(); ++v )
        {
            const CMaterialVariant& variant = variants[ v ];
            if ( 0 != ( variant.GetHiddenBy() & activeSets ) )
            {
                script.AddHiddenMaterial( variant.GetName(), "the triangles of " + variant.GetShownName() + " that the outfit " + ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, variant.GetHiddenBy() & activeSets, " and " ) +
                                          " hides: not drawn while it is worn (give the submeshes the material " + variant.GetShownName() + " to show them)" );
                continue;
            }
            ASSETCONVERTER::CAssetMaterial source;
            if ( variant.GetMaterial() >= 0 )
                source = scene.m_materials[ (size_t) variant.GetMaterial() ];
            else
                source.m_name = "Default";
            script.AddSkinnedMaterial( variant.GetName(), source, variant.GetSkinning(), variant.HasVertexTint() );
        }
        for ( size_t p=0; p<particleSystems.size(); ++p )
        {
            if ( soundOnly[ p ] )
                script.AddHiddenMaterial( particleMaterials[ p ], "the particles of " + particleSystems[ p ].name + " draw nothing: they are simulated for the sounds they play" );
            else
            if ( ASSETCONVERTER::PARTICLERENDER_NONE != particleSystems[ p ].renderer.mode && ASSETCONVERTER::PARTICLERENDER_LIGHT != particleSystems[ p ].renderer.mode )
                script.AddParticleMaterial( particleMaterials[ p ], particleSystems[ p ] );
        }
        for ( size_t v=0; v<meshParticleVariants.size(); ++v )
            script.AddMeshParticleMaterial( meshParticleVariants[ v ].name, meshParticleVariants[ v ].material, particleSystems[ meshParticleVariants[ v ].system ],
                                            meshParticleVariants[ v ].texCoord, meshParticleVariants[ v ].vertexTint, meshParticleVariants[ v ].mirrored );
        CORE::CString::StringVector textureNames;
        for ( size_t r=0; r<script.GetReferences().size(); ++r )
        {
            CORE::CString relative;
            if ( m_textures.ToResourceName( script.GetReferences()[ r ], relative ) )
            {
                textureNames.push_back( relative );
                AddFile( relative, CORE::CString::StringVector() );
            }
        }
        textureNames.insert( textureNames.end(), script.GetGraphFiles().begin(), script.GetGraphFiles().end() );
        if ( WriteText( m_materialScript, script.GetText() ) )
            AddFile( m_materialScript, textureNames );

        const CORE::CString::StringSet& graphMaterials = graphs.GetGraphMaterials();
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            if ( graphMaterials.end() != graphMaterials.find( m_materialNames[ m ] ) )
                graphMaterialNames[ (Int32) m ].push_back( m_materialNames[ m ] );
        for ( size_t v=0; v<variants.size(); ++v )
            if ( graphMaterials.end() != graphMaterials.find( variants[ v ].GetName() ) )
                graphMaterialNames[ variants[ v ].GetMaterial() ].push_back( variants[ v ].GetName() );
        for ( size_t v=0; v<meshParticleVariants.size(); ++v )
            if ( graphMaterials.end() != graphMaterials.find( meshParticleVariants[ v ].name ) )
                graphMaterialNames[ meshParticleVariants[ v ].material ].push_back( meshParticleVariants[ v ].name );
        graphCollectionNames = graphs.GetCollectionNames();
        materialFactors = script.GetFactors();
    }

    // a skeleton per skin
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
    {
        CSkeletonCooker* cooker = GUCEF_NEW CSkeletonCooker( scene, m_report );
        cooker->SetKeyTolerance( m_settings.m_profile.m_animationTolerance );
        const CORE::CString skinName = scene.m_skins[ s ].name.IsNULLOrEmpty() ? stem : scene.m_skins[ s ].name;
        const CORE::CString name = m_names.MakeFileName( skinName, "skeleton", "skeleton" );
        if ( cooker->Build( (UInt32) s, name ) && cooker->Save( ToVfsPath( name ) ) )
        {
            AddFile( name, CORE::CString::StringVector() );
            m_skeletons.push_back( cooker );
            m_skeletonNames.push_back( name );
        }
        else
        {
            m_ok = false;
            GUCEF_DELETE cooker;
            m_skeletons.push_back( GUCEF_NULL );
            m_skeletonNames.push_back( CORE::CString::Empty );
        }
    }

    // the meshes the nodes show
    CDotSceneWriter dotScene( scene, m_report );
    OGRECOMMON::CGupSceneWriter gupScene( scene, "ogre" );
    OGRECOMMON::CMultiScenePropertySink sceneSink( dotScene, &gupScene );
    dotScene.SetMaterialNames( m_materialNames );
    gupScene.SetMaterialNames( m_materialNames );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
        if ( m_lodPlan.IsSecondaryNode( (UInt32) n ) )
        {
            dotScene.Exclude( (UInt32) n );
            gupScene.Exclude( (UInt32) n );
            continue;
        }
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.m_meshes.size() )
            continue;
        const Int32 skin = GetSkinOf( (UInt32) n );
        const CORE::CString meshName = CookMesh( (UInt32) node.mesh, skin, m_lodPlan.GetLevelNodes( (UInt32) n ), m_lodPlan.GetLevels( (UInt32) n ), m_lodPlan.GetDroppedLevels( (UInt32) n ) );
        if ( !meshName.IsNULLOrEmpty() )
        {
            dotScene.SetEntity( (UInt32) n, meshName, skin >= 0 );
            gupScene.SetRenderable( (UInt32) n, meshName, skin >= 0, false );
            // the outfits that hide submeshes of the mesh, and those of them that are worn: for applications that switch outfits
            UInt32 meshSets = 0;
            for ( size_t s=0; s<scene.m_meshes[ node.mesh ].subMeshes.size(); ++s )
                meshSets |= scene.m_meshes[ node.mesh ].subMeshes[ s ].m_hiddenBy;
            if ( 0 != meshSets )
            {
                const CORE::CString allSetsStr = ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, meshSets, "+" );
                const CORE::CString activeSetsStr = ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, meshSets & activeSets, "+" );
                dotScene.SetEntityProperty( (UInt32) n, "gucefHiddenFaceSets", allSetsStr );
                dotScene.SetEntityProperty( (UInt32) n, "gucefActiveHiddenFaceSets", activeSetsStr );
                gupScene.SetRenderableProperty( (UInt32) n, "gucefHiddenFaceSets", allSetsStr );
                gupScene.SetRenderableProperty( (UInt32) n, "gucefActiveHiddenFaceSets", activeSetsStr );
            }
        }
    }

    // the particle script: every system as a template; the systems that only a sub-emitter starts are not attached
    UInt32 particleCount = 0;
    CORE::CString visualEffectId;
    CORE::CString visualEffectFile;
    Float32 visualEffectDuration = 0.0f;
    OGRECOMMON::CAssetEffectBuilder effect( scene, m_report, SourceName, &NodeRotationDegrees, (UInt32) particleSystems.size() );
    if ( !particleSystems.empty() || !gasSimulations.empty() )
    {
        OGRECOMMON::CParticleScriptWriter particles( scene, m_report, SourceName );
        particles.SetParticleScale( m_settings.m_profile.m_particleScale );
        GUCEF::vector< bool > written( particleSystems.size(), false );
        bool lightsOrDecals = false;
        for ( size_t p=0; p<particleSystems.size(); ++p )
        {
            if ( OGRECOMMON::CAssetEffectBuilder::DrawsParticles( particleSystems[ p ] ) )
                written[ p ] = particles.AddSystem( particleTemplates[ p ], particleMaterials[ p ], particleSystems[ p ], &particleMeshOutputs[ p ] );
            else
                written[ p ] = lightsOrDecals = true;
        }
        particleCount = particles.GetSystemCount();
        CORE::CString particleName;
        if ( particleCount > 0 )
        {
            particleName = m_names.MakeFileName( stem, "particle", "asset" );
            CORE::CString::StringVector references;
            if ( !m_materialScript.IsNULLOrEmpty() )
                references.push_back( m_materialScript );
            for ( size_t p=0; p<particleMeshOutputs.size(); ++p )
                for ( size_t e=0; e<particleMeshOutputs[ p ].size(); ++e )
                    if ( particleMeshOutputs[ p ][ e ].HasMeshFile() && written[ p ] )
                        references.push_back( particleMeshOutputs[ p ][ e ].GetMeshFile() );
            if ( WriteText( particleName, particles.GetText() ) )
                AddFile( particleName, references );
        }
        // the effect of the asset: a particle layer per attached system that plays on its own
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        {
            const Int32 system = scene.m_nodes[ n ].particleSystem;
            if ( system < 0 || (size_t) system >= particleSystems.size() || !written[ system ] )
                continue;
            if ( ASSETCONVERTER::CAssetParticleSystem::IsSubEmitter( particleSystems, (UInt32) system ) )
            {
                m_report.AddSkipped( SourceName, particleSystems[ system ].name, "the system is a sub-emitter: its template is written but it is not attached to its node" );
                continue;
            }
            const ASSETCONVERTER::CAssetParticleSystem& source = particleSystems[ system ];
            if ( OGRECOMMON::CAssetEffectBuilder::DrawsParticles( source ) )
            {
                const Float32 prewarmSec = OGRECOMMON::CAssetEffectBuilder::PlaySeconds( source, source.prewarm );
                const Float32 delaySec = OGRECOMMON::CAssetEffectBuilder::PlaySeconds( source, source.startDelay.GetAverage() );
                dotScene.SetParticleSystem( (UInt32) n, particleTemplates[ system ], prewarmSec, delaySec, source.playOnAwake );
                gupScene.SetParticleSystem( (UInt32) n, particleTemplates[ system ], prewarmSec, delaySec, source.playOnAwake );
            }
            CORE::CString::StringVector meshes;
            for ( size_t e=0; e<particleMeshOutputs[ system ].size(); ++e )
                meshes.push_back( particleMeshOutputs[ system ][ e ].GetMeshFile() );
            effect.AddParticleSystem( (UInt32) n, (UInt32) system, source, particleTemplates[ system ], particleMaterials[ system ], meshes );
        }
        // the gas of the nodes: a gas layer each, after the layers of the particle systems it takes its sources from
        // (the sidecar names the node of each gas simulation: the glTF scene does not carry the index)
        for ( size_t g=0; g<gasSimulations.size() && g<gasNodes.size(); ++g )
        {
            const Int32 node = gasNodes[ g ];
            if ( node < 0 || (size_t) node >= scene.m_nodes.size() )
                continue;
            effect.AddGasSimulation( (UInt32) node, gasSimulations[ g ] );
        }
        if ( ( particleCount > 0 || lightsOrDecals || effect.HasGas() ) && effect.HasLayers() )
        {
            const CORE::CString effectId = m_names.MakeMaterialName( "effect", "effect", "effect" );
            CORE::CString problem;
            CORE::CDataNode document;
            const CORE::CString effectName = m_names.MakeFileName( stem, "gupvfx", "asset.effect" );
            if ( !effect.Serialize( effectId, document, problem ) )
            {
                m_report.AddError( SourceName, effectName, "the effect cannot be made: " + problem );
                m_ok = false;
            }
            else
            if ( ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( effectName ), document ) )
            {
                CORE::CString::StringVector references;
                if ( !particleName.IsNULLOrEmpty() )
                    references.push_back( particleName );
                if ( lightsOrDecals && !m_materialScript.IsNULLOrEmpty() )
                    references.push_back( m_materialScript );
                AddFile( effectName, references );
                visualEffectId = effectId;
                visualEffectFile = effectName;
                visualEffectDuration = effect.GetDuration();
            }
            else
            {
                m_report.AddError( SourceName, effectName, "the effect cannot be written" );
                m_ok = false;
            }
        }
    }

    // the sounds of the asset: the cooked audio files with an audio effect each, and a special effect that plays the sounds with the visual effect
    ASSETCONVERTER::CAssetAudioEffect::TAudioEffectVector audioEffects;
    ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector soundEmitters;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadAudioEffects( sidecar, audioEffects, ASSETCONVERTER::CConversionSidecar::GetIntermediateDir( m_asset.sidecarFile, m_asset.assetPath ) ) ||
         !ASSETCONVERTER::CConversionSidecar::ReadSoundEmitters( sidecar, soundEmitters ) )
        m_report.AddWarning( SourceName, stem, "an audio effect or sound emitter of the sidecar cannot be read" );
    OGRECOMMON::TCookedAudioEffectVector cookedAudio;
    if ( !audioEffects.empty() )
    {
        OGRECOMMON::CAudioCook audio( m_settings, SourceName, m_profileDir, m_names, m_report );
        if ( !audio.CookEffects( audioEffects, cookedAudio ) )
            m_ok = false;
        if ( !soundEmitters.empty() )
        {
            CORE::CString specialEffectFile;
            audio.CookSpecialEffect( stem, soundEmitters, cookedAudio, visualEffectId, visualEffectFile, visualEffectDuration,
                                    visualEffectId.IsNULLOrEmpty() ? CORE::CString::StringVector() : effect.GetSystemLayers(), specialEffectFile );
        }
    }

    // the foliage: the placement rules and the instance batches, whose nodes name their batch in the scene
    OGRECOMMON::CFoliageCook foliage( scene, m_names, m_settings.m_resourcePath, m_report, SourceName );
    foliage.SetSidecar( sidecar );
    foliage.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
    CInstanceExpansionCook expansion( scene, m_names, m_settings.m_resourcePath, m_report );
    expansion.SetSettings( m_settings.m_settings );
    expansion.SetSidecar( sidecar );
    foliage.SetBatchFileWanted( expansion.IsBatchFileWanted() );
    if ( expansion.IsBatchFileWanted() && !scene.m_instanceBatches.empty() )
    {
        // the meshes of this scene that batches show: cooked now when no node shows them
        // (the mesh of a batch is part of its sidecar data: the transforms of the glTF file carry no mesh)
        OGRECOMMON::CIScenePropertySink::TNameMap meshFiles;
        ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector batchMetadata;
        ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, batchMetadata );
        for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
        {
            const Int32 mesh = b < batchMetadata.size() ? batchMetadata[ b ].mesh : scene.m_instanceBatches[ b ].mesh;
            if ( mesh < 0 || (size_t) mesh >= scene.m_meshes.size() )
                continue;
            const CORE::CString meshName = CookMesh( (UInt32) mesh, -1, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector(), 0 );
            if ( !meshName.IsNULLOrEmpty() )
                meshFiles[ (UInt32) mesh ] = meshName;
        }
        foliage.SetMeshFiles( meshFiles );
    }
    if ( !foliage.Cook( m_materialNames, sceneSink, &CAssetCook::WriteFoliageFile, this ) )
        m_ok = false;

    // the data objects: one file each, by the cook step of their kind or as the generic container
    {
        OGRECOMMON::CDataObjectCook dataObjects( scene, m_names, m_settings, m_asset.assetPath, m_report, GetDataObjectCookStepRegistry(), SourceName );
        dataObjects.SetSidecar( sidecar );
        if ( !dataObjects.Cook( &CAssetCook::WriteDataObjectFile, this ) )
            m_ok = false;
    }

    // the terrains: a definition with its heights, blend images and layer textures each, named by the property "terrain" of their node
    CORE::CString::StringVector terrainFiles;
    {
        CTerrainCooker terrainCook( m_names, m_textures, m_settings.m_resourcePath, m_report );
        terrainCook.SetSettings( m_settings.m_settings );
        if ( !terrainCook.CookScene( scene, sidecar, foliage.GetFoliageFile(), foliage.GetGrassTypes(), sceneSink, terrainFiles, &CAssetCook::WriteFoliageFile, &CAssetCook::ReportFile, this ) )
            m_ok = false;
    }

    // the scene of the asset and of its prefabs
    GUCEF::vector< ASSETCONVERTER::CAssetPrefab > prefabs;
    OGRECOMMON::CPrefabReader::Read( sidecar, scene, SourceName, m_report, prefabs );
    const ASSETCONVERTER::CAssetPrefab* wholeAsset = OGRECOMMON::CPrefabReader::FindWholeAsset( scene, prefabs );

    // the level: the lights as the sidecar keeps them, the environment, the meshes of other assets, and the templates left out
    CORE::CString::StringVector skyFiles;
    CORE::CString::StringVector notMeshAssets;
    ASSETCONVERTER::CAssetEnvironment lookEnvironment;
    bool skyTextureRegistered = false;
    {
        GUCEF::vector< ASSETCONVERTER::CAssetLight > sidecarLights;
        if ( ASSETCONVERTER::CConversionSidecar::ReadLights( sidecar, sidecarLights ) && sidecarLights.size() == scene.m_lights.size() )
        {
            dotScene.SetLights( sidecarLights );
            gupScene.SetLights( sidecarLights );
        }

        // the decals of the scene, else those of the sidecar (the glTF nodes hold their index)
        ASSETCONVERTER::CAssetDecal::TDecalVector decals( scene.m_decals );
        if ( decals.empty() && !ASSETCONVERTER::CConversionSidecar::ReadDecals( sidecar, decals ) )
            m_report.AddWarning( SourceName, stem, "a decal of the sidecar cannot be read" );
        dotScene.SetDecals( decals );
        gupScene.SetDecals( decals );
        OGRECOMMON::CWindSourceCook::Apply( scene, sceneSink, m_report, SourceName );

        ASSETCONVERTER::CAssetEnvironment environment;
        GUCEF::vector< ASSETCONVERTER::CAssetCamera > sidecarCameras;
        if ( ASSETCONVERTER::CConversionSidecar::ReadCameras( sidecar, sidecarCameras ) && sidecarCameras.size() == scene.m_cameras.size() )
        {
            dotScene.SetCameras( sidecarCameras );
            gupScene.SetCameras( sidecarCameras );
        }

        ASSETCONVERTER::CConversionSidecar::ReadEnvironment( sidecar, environment );
        if ( environment.IsEmpty() )
        {
            environment = scene.m_environment;
        }
        else
        {
            // the node indices of the model that wrote the sidecar are not those of the intermediate read back: the sun is found by name
            const CORE::CDataNode* entry = sidecar.FindChild( "environment" );
            if ( GUCEF_NULL != entry && entry->IsAttribute( "sunNodeName" ) )
                environment.sunNode = scene.FindNode( entry->GetAttributeValue( "sunNodeName" ).AsString() );
        }
        if ( !environment.IsEmpty() )
        {
            CORE::CString skyName;
            if ( environment.skyTexture >= 0 && (size_t) environment.skyTexture < scene.m_textures.size() )
            {
                const ASSETCONVERTER::CAssetTexture& sky = scene.m_textures[ environment.skyTexture ];
                if ( m_textures.Cook( sky, skyName, m_report ) )
                {
                    if ( sky.IsCube() )
                        ASSETCONVERTER::CTextureCooker::GetCubeFaceNames( skyName, skyFiles );
                    else
                        skyFiles.push_back( skyName );
                    for ( size_t f=0; f<skyFiles.size(); ++f )
                        AddFile( skyFiles[ f ], CORE::CString::StringVector() );
                }
                else
                {
                    skyName.Clear();
                }
            }
            dotScene.SetEnvironment( environment, skyName );
            gupScene.SetEnvironment( environment, skyName );
            lookEnvironment = environment;
            skyTextureRegistered = !skyName.IsNULLOrEmpty();
        }

        // an instance of an asset that is a nested prefab is no mesh
        ASSETCONVERTER::CAssetReference::TReferenceVector relations;
        if ( ASSETCONVERTER::CConversionSidecar::ReadRelations( sidecar, relations ) )
            for ( size_t r=0; r<relations.size(); ++r )
                if ( relations[ r ].kind == ASSETCONVERTER::CAssetReference::KindInstancesPrefab )
                    notMeshAssets.push_back( relations[ r ].target );
        dotScene.SetReferencedMeshes( m_settings.m_resourcePath, notMeshAssets );
        gupScene.SetReferencedMeshes( m_settings.m_resourcePath, notMeshAssets );

        for ( size_t r=0; r<scene.m_rootNodes.size(); ++r )
            if ( scene.m_nodes[ scene.m_rootNodes[ r ] ].extras.IsAttribute( "gucefTemplates" ) )
            {
                dotScene.ExcludeFromScene( scene.m_rootNodes[ r ] );
                gupScene.ExcludeFromScene( scene.m_rootNodes[ r ] );
            }
    }

    // the light profiles: a .gupies file per profile and the "lightProfile" user data of the lights that use one (the scene file lists the files as references)
    {
        const bool hasLightProfiles = !scene.m_lightProfiles.empty() || GUCEF_NULL != sidecar.FindChild( "lightProfiles" );
        if ( hasLightProfiles )
        {
            OGRECOMMON::CLightProfileCook profiles( scene, m_names, m_report, SourceName );
            profiles.SetSidecar( sidecar );
            profiles.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
            if ( !profiles.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the rig logic: a .guprig.<codec> file per rig that the runtime can evaluate
    {
        const bool hasRigLogic = !scene.m_rigLogics.empty();
        if ( hasRigLogic )
        {
            OGRECOMMON::CRigLogicCook rigLogic( scene, m_names, m_report, SourceName );
            rigLogic.SetSidecar( sidecar );
            rigLogic.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
            if ( !rigLogic.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the cloth: a .gupcloth.<codec> file per garment simulation, named by the node property gucefCloth of the node that shows the garment
    {
        const bool hasCloth = !scene.m_cloths.empty();
        if ( hasCloth )
        {
            OGRECOMMON::CClothCook cloth( scene, m_names, m_report, SourceName );
            cloth.SetSidecar( sidecar );
            cloth.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
            if ( !cloth.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the hair: a .guphair.<codec> file per groom, named by the node property gucefHair of the node that shows the character
    {
        const bool hasHair = !scene.m_grooms.empty();
        if ( hasHair )
        {
            OGRECOMMON::CHairCook hair( scene, m_names, m_report, SourceName );
            hair.SetSidecar( sidecar );
            hair.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
            if ( !hair.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, this ) )
                m_ok = false;
        }
    }

    // the instance expansion and the sequences name nodes of the scene file: the names the writer gives them are found first
    CORE::CString::StringVector expansionFiles;
    CORE::CString::StringVector sequenceFiles;
    CORE::CString lookFile;
    CORE::CString bakedLightingFile;
    {
        const bool expandBatches = expansion.IsExpansionWanted() && !scene.m_instanceBatches.empty();
        const bool hasSequences = !scene.m_sequences.empty() || GUCEF_NULL != sidecar.FindChild( "sequences" );
        const bool hasLook = !lookEnvironment.IsEmpty() || !scene.m_lookVolumes.empty() || GUCEF_NULL != sidecar.FindChild( "lookVolumes" );
        const bool hasBakedLighting = GUCEF_NULL != sidecar.FindChild( "bakedLighting" );
        const bool hasVolumes = !scene.m_runtimeVirtualTextureVolumes.empty() || GUCEF_NULL != sidecar.FindChild( "runtimeVirtualTextureVolumes" );
        if ( expandBatches || hasSequences || hasLook || hasBakedLighting || hasVolumes )
        {
            const CDotSceneWriter::TNameMap nodeNames = dotScene.PreviewNodeNames( scene.m_rootNodes, wholeAsset, -1 );

            if ( expandBatches )
            {
                // the meshes of this scene that batches show: cooked now when no node shows them
                // (the mesh of a batch is part of its sidecar data: the transforms of the glTF file carry no mesh)
                CORE::CString::StringVector sceneMeshNames( scene.m_meshes.size() );
                ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector batchMetadata;
                ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, batchMetadata );
                for ( size_t b=0; b<batchMetadata.size() && b<scene.m_instanceBatches.size(); ++b )
                {
                    const Int32 mesh = batchMetadata[ b ].mesh;
                    if ( mesh >= 0 && (size_t) mesh < scene.m_meshes.size() && sceneMeshNames[ mesh ].IsNULLOrEmpty() )
                        sceneMeshNames[ mesh ] = CookMesh( (UInt32) mesh, -1, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector(), 0 );
                }
                expansion.SetSceneMeshNames( sceneMeshNames );
                expansion.SetNotMeshAssets( notMeshAssets );
                expansion.SetNodeNames( nodeNames );
                if ( !expansion.Cook( m_materialNames, dotScene, &CAssetCook::WriteFoliageFile, this ) )
                    m_ok = false;
                expansionFiles = expansion.GetFiles();
            }

            if ( hasSequences )
            {
                OGRECOMMON::CSequenceCook sequences( scene, m_names, m_settings.m_resourcePath, m_report, SourceName );
                sequences.SetSidecar( sidecar );
                sequences.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
                sequences.SetNodeNames( nodeNames );
                CORE::CString::StringVector effectFiles;
                for ( size_t e=0; e<cookedAudio.size(); ++e )
                    effectFiles.push_back( cookedAudio[ e ].fileName );
                sequences.SetAudioEffectFiles( effectFiles );
                sequences.SetMaterials( graphMaterialNames, graphCollectionNames );
                sequences.SetMaterialFactors( materialFactors );
                if ( !sequences.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, this ) )
                    m_ok = false;
                sequenceFiles = sequences.GetFiles();
            }

            if ( hasLook )
            {
                OGRECOMMON::CSceneLookCook look( scene, m_names, m_textures, m_report, SourceName );
                look.SetSidecar( sidecar );
                look.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
                look.SetEnvironment( lookEnvironment );
                look.SetNodeNames( nodeNames );
                look.SetSkyTextureRegistered( skyTextureRegistered );
                if ( !look.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, &CAssetCook::ReportFile, this ) )
                    m_ok = false;
                lookFile = look.GetFile();
            }

            if ( hasVolumes )
            {
                CRuntimeVirtualTextureCook volumes( scene, m_report );
                volumes.SetSidecar( sidecar );
                volumes.SetNodeNames( nodeNames );
                volumes.Cook( dotScene );
            }

            if ( hasBakedLighting )
            {
                OGRECOMMON::CBakedLightingCook bakedLighting( scene, m_names, m_textures, m_report, SourceName );
                bakedLighting.SetSidecar( sidecar );
                bakedLighting.SetCodec( m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
                bakedLighting.SetNodeNames( nodeNames );
                bakedLighting.SetIntermediateFiles( m_asset.files );
                if ( !bakedLighting.Cook( stem, sceneSink, &CAssetCook::WriteFoliageFile, &CAssetCook::ReportFile, this ) )
                    m_ok = false;
                bakedLightingFile = bakedLighting.GetFile();
            }
        }
    }

    // the objects that stand still and repeat a mesh, as instance batches. Hardware of the basic tier draws no instances, a scene for
    // stock loaders has none, and what sequences and baked lighting name keeps its entity
    CStaticInstanceCollector staticInstances( scene, m_names, m_report );
    const bool drawsInstances = ASSETCONVERTER::MATERIALTIER_BASIC != m_settings.m_profile.m_materialTier && expansion.IsBatchFileWanted() &&
                                sequenceFiles.empty() && bakedLightingFile.IsNULLOrEmpty();
    staticInstances.SetMinimumCount( drawsInstances ? m_settings.m_settings.GetAttributeValueOrChildValueByName( CStaticInstanceCollector::MinimumCountSetting ).AsUInt32( CStaticInstanceCollector::DefaultMinimumCount ) : 0 );
    for ( size_t m=0; GUCEF_NULL != m_impostor && !m_lodPlan.IsDisabled() && m<scene.m_meshes.size(); ++m )
        if ( m_impostor->IsTree( (UInt32) m ) )
            staticInstances.AddTree( (UInt32) m );
    if ( !staticInstances.Collect( wholeAsset, dotScene, &CAssetCook::WriteFoliageFile, this ) )
        m_ok = false;

    const CORE::CString sceneName = m_names.MakeFileName( stem, "scene", "asset" );
    const CORE::CString sceneText = dotScene.Write( scene.m_rootNodes, wholeAsset, -1 );
    const CDotSceneWriter::TNameMap nodeNames = dotScene.GetNodeNames();
    if ( WriteText( sceneName, sceneText ) )
    {
        CORE::CString::StringVector sceneReferences = dotScene.GetReferences();
        sceneReferences.insert( sceneReferences.end(), foliage.GetFiles().begin(), foliage.GetFiles().end() );
        sceneReferences.insert( sceneReferences.end(), expansionFiles.begin(), expansionFiles.end() );
        sceneReferences.insert( sceneReferences.end(), sequenceFiles.begin(), sequenceFiles.end() );
        sceneReferences.insert( sceneReferences.end(), terrainFiles.begin(), terrainFiles.end() );
        sceneReferences.insert( sceneReferences.end(), skyFiles.begin(), skyFiles.end() );
        if ( !lookFile.IsNULLOrEmpty() )
            sceneReferences.push_back( lookFile );
        if ( !bakedLightingFile.IsNULLOrEmpty() )
            sceneReferences.push_back( bakedLightingFile );
        if ( !staticInstances.GetFile().IsNULLOrEmpty() )
            sceneReferences.push_back( staticInstances.GetFile() );
        AddFile( sceneName, sceneReferences );
    }

    // Also emit canonical gucefSCENE (.gupscene.json) alongside DotScene (.scene)
    {
        gupScene.SetNodeNameMap( nodeNames );
        const CORE::CString gupSceneName = m_names.MakeFileName( stem, "gupscene.json", "asset.gupscene" );
        CORE::CDynamicBuffer gupBytes( 4096, true );
        CORE::CString::StringVector gupRefs;
        CORE::CString gupProblem;
        if ( gupScene.WriteJson( scene.m_rootNodes, wholeAsset, -1, stem, gupBytes, gupRefs, gupProblem ) )
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CORE::CString gupVfsPath = ToVfsPath( gupSceneName );
            vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( gupVfsPath ) );
            if ( vfs.StoreAsFile( gupVfsPath, gupBytes, 0, true ) )
            {
                gupRefs.insert( gupRefs.end(), foliage.GetFiles().begin(), foliage.GetFiles().end() );
                gupRefs.insert( gupRefs.end(), expansionFiles.begin(), expansionFiles.end() );
                gupRefs.insert( gupRefs.end(), sequenceFiles.begin(), sequenceFiles.end() );
                gupRefs.insert( gupRefs.end(), terrainFiles.begin(), terrainFiles.end() );
                gupRefs.insert( gupRefs.end(), skyFiles.begin(), skyFiles.end() );
                if ( !lookFile.IsNULLOrEmpty() )
                    gupRefs.push_back( lookFile );
                if ( !bakedLightingFile.IsNULLOrEmpty() )
                    gupRefs.push_back( bakedLightingFile );
                if ( !staticInstances.GetFile().IsNULLOrEmpty() )
                    gupRefs.push_back( staticInstances.GetFile() );
                AddFile( gupSceneName, gupRefs );
            }
            else
            {
                m_report.AddError( SourceName, gupSceneName, "the .gupscene.json file cannot be written" );
                m_ok = false;
            }
        }
        else
        {
            m_report.AddError( SourceName, gupSceneName, "the .gupscene.json document cannot be built: " + gupProblem );
            m_ok = false;
        }
    }

    for ( size_t p=0; p<prefabs.size(); ++p )
    {
        if ( &prefabs[ p ] == wholeAsset )
            continue;
        TUInt32Vector roots;
        roots.push_back( prefabs[ p ].rootNode );
        const CORE::CString prefabStem = OGRECOMMON::COutputNames::PrefabSceneStem( prefabs[ p ].name );
        const CORE::CString prefabName = m_names.MakeFileName( prefabStem, "scene", "prefab" + CORE::UInt32ToString( (UInt32) p ) );
        const CORE::CString text = dotScene.Write( roots, &prefabs[ p ], (Int32) prefabs[ p ].rootNode );
        if ( WriteText( prefabName, text ) )
            AddFile( prefabName, dotScene.GetReferences() );

        const CORE::CString gupPrefabName = m_names.MakeFileName( prefabStem, "gupscene.json", "prefab.gupscene" + CORE::UInt32ToString( (UInt32) p ) );
        CORE::CDynamicBuffer gupBytes( 4096, true );
        CORE::CString::StringVector gupRefs;
        CORE::CString gupProblem;
        if ( gupScene.WriteJson( roots, &prefabs[ p ], (Int32) prefabs[ p ].rootNode, prefabStem, gupBytes, gupRefs, gupProblem ) )
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CORE::CString gupVfsPath = ToVfsPath( gupPrefabName );
            vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( gupVfsPath ) );
            if ( vfs.StoreAsFile( gupVfsPath, gupBytes, 0, true ) )
                AddFile( gupPrefabName, gupRefs );
        }
    }

    // the colliders
    const UInt32 colliders = ASSETCONVERTER::CCollisionWriter::CountColliders( scene );
    if ( colliders > 0 )
    {
        if ( m_settings.m_colliderPolicy.Equals( "none", false ) )
        {
            m_report.AddSkipped( SourceName, stem, "collider policy none: " + CORE::UInt32ToString( colliders ) + " collider(s) not written" );
        }
        else
        {
            const CORE::CString collisionName = m_names.MakeFileName( stem + ".collision", "json", "asset.collision" );
            const CORE::CString meshFileName = m_names.MakeFileName( stem + ".collision", "bin", "asset.collision" );
            CORE::CDataNode document;
            CORE::CDynamicBuffer meshData;
            ASSETCONVERTER::CCollisionWriter::Build( scene, m_asset.assetPath, sceneName, meshFileName, nodeNames, document, meshData );
            CORE::CString::StringVector references;
            references.push_back( sceneName );
            if ( meshData.GetDataSize() > 0 )
            {
                VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
                const CORE::CString meshPath = ToVfsPath( meshFileName );
                vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( meshPath ) );
                if ( vfs.StoreAsFile( meshPath, meshData, 0, true ) )
                {
                    AddFile( meshFileName, CORE::CString::StringVector() );
                    references.push_back( meshFileName );
                }
                else
                {
                    m_report.AddError( SourceName, meshFileName, "the meshes of the colliders cannot be written" );
                    m_ok = false;
                }
            }
            if ( ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( collisionName ), document ) )
            {
                AddFile( collisionName, references );
            }
            else
            {
                m_report.AddError( SourceName, collisionName, "the colliders cannot be written" );
                m_ok = false;
            }
        }
    }

    UInt32 meshCount = 0;
    for ( size_t i=0; i<m_meshes.size(); ++i )
        if ( !m_meshes[ i ].name.IsNULLOrEmpty() )
            ++meshCount;
    m_report.AddInfo( SourceName, stem, "cooked for Ogre 1.x: " + CORE::UInt32ToString( meshCount ) + " mesh(es), " + CORE::UInt32ToString( (UInt32) scene.m_skins.size() ) + " skeleton(s), " +
                      CORE::UInt32ToString( (UInt32) scene.m_materials.size() ) + " material(s), " + CORE::UInt32ToString( (UInt32) prefabs.size() ) + " prefab(s), " + CORE::UInt32ToString( colliders ) + " collider(s), " +
                      CORE::UInt32ToString( particleCount ) + " particle system(s)" );
    m_scene = GUCEF_NULL;
    return m_ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
