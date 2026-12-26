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

#include <math.h>
#include <algorithm>

#include "OgreMatrix3.h"
#include "OgreQuaternion.h"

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

#ifndef ASSETCONVERTERLIB_CCOLLISIONWRITER_H
#include "AssetConverterLib_CCollisionWriter.h"
#define ASSETCONVERTERLIB_CCOLLISIONWRITER_H
#endif /* ASSETCONVERTERLIB_CCOLLISIONWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H
#include "assetcookerOGRECOMMON_CAssetEffectBuilder.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#include "assetcookerOGRECOMMON_CAudioCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#include "assetcookerOGRECOMMON_CHiddenFaceNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#include "assetcookerOGRECOMMON_CParticleScriptWriter.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPREFABREADER_H
#include "assetcookerOGRECOMMON_CPrefabReader.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPREFABREADER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPREFABREADER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#include "assetcookerOGRENEXT_CHlmsMaterialWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CIMPOSTORCOOK_H
#include "assetcookerOGRENEXT_CImpostorCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CIMPOSTORCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CIMPOSTORCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPS_H
#include "assetcookerOGRECOMMON_CDataObjectCookSteps.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CWINDSOURCECOOK_H
#include "assetcookerOGRECOMMON_CWindSourceCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CWINDSOURCECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CWINDSOURCECOOK_H ? */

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#include "assetcookerOGRECOMMON_CSequenceCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H
#include "assetcookerOGRECOMMON_CSceneLookCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H
#include "assetcookerOGRECOMMON_CBakedLightingCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#include "assetcookerOGRECOMMON_CRuntimeVirtualTexturePlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H
#include "assetcookerOGRENEXT_CDecalArrayCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#include "assetcookerOGRENEXT_CLayerArrayCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLAYERARRAYCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H
#include "assetcookerOGRENEXT_CLinearLightmapCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H
#include "assetcookerOGRENEXT_CMaterialGraphChecker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHAIRCOOK_H
#include "assetcookerOGRECOMMON_CHairCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHAIRCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHAIRCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H
#include "assetcookerOGRE_CTerrainCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H ? */

#include "assetcookerOGRENEXT_CAssetCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

static const char* const SceneSuffix = ".scene.json";

/*-------------------------------------------------------------------------*/

/** The cook steps of the data object kinds of this plugin */
static OGRECOMMON::CDataObjectCookStepRegistry&
GetDataObjectCookStepRegistry( void )
{GUCEF_TRACE;

    static OGRECOMMON::CDataObjectCookSteps steps;
    return steps.GetRegistry();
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
    const Float32 angles[ 3 ] = { pitch.valueDegrees(), yaw.valueDegrees(), roll.valueDegrees() };
    degrees = MATH::TFloat32Vector3D( fabsf( angles[ 0 ] ) < 1.0e-4f ? 0.0f : angles[ 0 ], fabsf( angles[ 1 ] ) < 1.0e-4f ? 0.0f : angles[ 1 ], fabsf( angles[ 2 ] ) < 1.0e-4f ? 0.0f : angles[ 2 ] );
}

/*-------------------------------------------------------------------------*/

CAssetCook::CAssetCook( const COgreNextCookEnvironment& environment                 ,
                        const ASSETCONVERTER::CCookSettings& settings               ,
                        const ASSETCONVERTER::CCookSettings::SAsset& asset          ,
                        const CORE::CString& profileDir                             ,
                        ASSETCONVERTER::CTextureCooker& textures                    ,
                        OGRECOMMON::CMaterialNameRegistry* materialNames            ,
                        ASSETCONVERTER::CConversionReport& report                   )
    : m_environment( environment )
    , m_settings( settings )
    , m_asset( asset )
    , m_profileDir( ASSETCONVERTER::CVfsPaths::Normalize( profileDir ) )
    , m_textures( textures )
    , m_report( report )
    , m_names( settings.m_resourcePath, settings.m_variantFolder, asset.GetOutputPath(), materialNames )
    , m_lodPlan( settings, COgreNextCooker::TargetName, report )
    , m_scene( GUCEF_NULL )
    , m_plans( GUCEF_NULL )
    , m_graphs()
    , m_graphMaterialNames()
    , m_materialFactors()
    , m_graphCollectionNames()
    , m_impostor( GUCEF_NULL )
    , m_materialNames()
    , m_defaultMaterialName()
    , m_materialDocument()
    , m_skeletons()
    , m_skeletonNames()
    , m_meshes()
    , m_particleMeshes()
    , m_particleCount( 0 )
    , m_foliageFile()
    , m_grassTypes()
    , m_dataFiles()
    , m_cookedAudio()
    , m_environmentOfScene()
    , m_skyTextureCooked( false )
    , m_areBatchesWritten( false )
    , m_ok( true )
    , m_gupScene( GUCEF_NULL )
{GUCEF_TRACE;

    m_names.SetSceneExtension( "scene.json" );
}

/*-------------------------------------------------------------------------*/

CAssetCook::~CAssetCook()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_skeletons.size(); ++i )
        GUCEF_DELETE m_skeletons[ i ];
    m_skeletons.clear();
    GUCEF_DELETE m_plans;
    m_plans = GUCEF_NULL;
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
CAssetCook::CookSkyTexture( const ASSETCONVERTER::CAssetEnvironment& environment, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    if ( environment.skyTexture < 0 || (size_t) environment.skyTexture >= m_scene->m_textures.size() )
        return;
    const ASSETCONVERTER::CAssetTexture& sky = m_scene->m_textures[ environment.skyTexture ];
    CORE::CString skyName;
    if ( !m_textures.Cook( sky, skyName, m_report ) )
        return;

    CORE::CString::StringVector files;
    if ( sky.IsCube() )
        ASSETCONVERTER::CTextureCooker::GetCubeFaceNames( skyName, files );
    else
        files.push_back( skyName );
    for ( size_t f=0; f<files.size(); ++f )
        AddFile( files[ f ], CORE::CString::StringVector() );
    extras.SetSkyTextureFiles( files );
    m_skyTextureCooked = true;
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
CAssetCook::WriteBytes( const CORE::CString& name, const CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = ToVfsPath( name );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, bytes, 0, true ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, path, "the file cannot be written" );
        m_ok = false;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteText( const CORE::CString& name, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    bytes.CopyFrom( ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ), text.C_String() );
    return WriteBytes( name, bytes );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookSkeletons( void )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    for ( size_t s=0; s<scene.m_skins.size(); ++s )
    {
        CSkeletonCooker* cooker = GUCEF_NEW CSkeletonCooker( scene, m_report );
        cooker->SetKeyTolerance( m_settings.m_profile.m_animationTolerance );
        const CORE::CString skinName = scene.m_skins[ s ].name.IsNULLOrEmpty() ? m_names.GetAssetStem() : scene.m_skins[ s ].name;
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
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookGraphs( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CMaterialGraphChecker checker;
    OGRECOMMON::CMaterialGraphCook cook( scene, m_names, m_textures, m_report, COgreNextCooker::TargetName, checker );
    cook.SetCodec( GetDataCodec() );
    cook.SetFileSink( &CAssetCook::WriteDataFile, this );
    if ( scene.m_parameterCollections.empty() )
    {
        GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > collections;
        if ( ASSETCONVERTER::CConversionSidecar::ReadParameterCollections( sidecar, collections ) )
            cook.SetParameterCollections( collections );
    }
    if ( scene.m_subsurfaceProfiles.empty() )
    {
        GUCEF::vector< ASSETCONVERTER::CAssetSubsurfaceProfile > profiles;
        if ( ASSETCONVERTER::CConversionSidecar::ReadSubsurfaceProfiles( sidecar, profiles ) )
            cook.SetSubsurfaceProfiles( profiles );
    }
    ASSETCONVERTER::CAssetDecal::TDecalVector decals( scene.m_decals );
    if ( decals.empty() )
        ASSETCONVERTER::CConversionSidecar::ReadDecals( sidecar, decals );
    m_graphs.Cook( scene, decals, m_materialNames, cook, m_report );
    m_graphCollectionNames = cook.GetCollectionNames();
    for ( size_t m=0; m<scene.m_materials.size() && m<m_materialNames.size(); ++m )
        if ( m_graphs.HasOwnGraph( (Int32) m ) )
            m_graphMaterialNames[ (Int32) m ].push_back( m_materialNames[ m ] );
}

/*-------------------------------------------------------------------------*/

Int32
CAssetCook::GetSkin( UInt32 node ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode& source = m_scene->m_nodes[ node ];
    if ( source.mesh < 0 || (size_t) source.mesh >= m_scene->m_meshes.size() || source.skin < 0 || (size_t) source.skin >= m_scene->m_skins.size() )
        return -1;
    const ASSETCONVERTER::CAssetMesh& mesh = m_scene->m_meshes[ source.mesh ];
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( mesh.subMeshes[ s ].IsSkinned() )
            return source.skin;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::HasSameBones( Int32 skin, Int32 otherSkin ) const
{GUCEF_TRACE;

    if ( skin == otherSkin )
        return true;
    if ( skin < 0 || otherSkin < 0 )
        return false;
    const ASSETCONVERTER::CAssetSkin& a = m_scene->m_skins[ skin ];
    const ASSETCONVERTER::CAssetSkin& b = m_scene->m_skins[ otherSkin ];
    if ( a.joints != b.joints || a.inverseBindMatrices.size() != b.inverseBindMatrices.size() )
        return false;
    for ( size_t m=0; m<a.inverseBindMatrices.size(); ++m )
        if ( !( a.inverseBindMatrices[ m ] == b.inverseBindMatrices[ m ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCook::MakeMeshFileName( UInt32 mesh )
{GUCEF_TRACE;

    return m_names.MakeFileName( m_scene->m_meshes[ mesh ].name, "mesh", "mesh" + CORE::UInt32ToString( mesh ) );
}

/*-------------------------------------------------------------------------*/

size_t
CAssetCook::CookMesh( UInt32 node, Int32 skin )
{GUCEF_TRACE;

    return CookMesh( (UInt32) m_scene->m_nodes[ node ].mesh, skin, m_lodPlan.GetLevelNodes( node ), m_lodPlan.GetLevels( node ) );
}

/*-------------------------------------------------------------------------*/

size_t
CAssetCook::CookMesh( UInt32 mesh, Int32 skin, const TUInt32Vector& levelNodes, const OGRECOMMON::CLodTable::TLevelVector& levels )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString& meshName = scene.m_meshes[ mesh ].name;
    for ( size_t i=0; i<m_meshes.size(); ++i )
        if ( m_meshes[ i ].mesh == mesh && m_meshes[ i ].skin == skin )
            return i;

    SCookedMesh cooked;
    cooked.mesh = mesh;
    cooked.skin = skin;
    cooked.restWeightsBaked = false;
    cooked.shadowLevel = 0;
    const size_t cookedIndex = m_meshes.size();
    m_meshes.push_back( cooked );       // a mesh that fails keeps an empty name: it is not tried again

    PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr skeleton;
    if ( skin >= 0 && (size_t) skin < m_skeletons.size() && GUCEF_NULL != m_skeletons[ skin ] )
        skeleton = m_skeletons[ skin ]->GetSkeleton();
    if ( skin >= 0 && !skeleton )
    {
        // the skeleton was refused or failed (its own error says why): the mesh is not written as a mesh without a skin
        m_report.AddError( sourceName, meshName, "the mesh is skinned and its skeleton was not cooked: it is not cooked without its skin" );
        m_ok = false;
        return cookedIndex;
    }

    // the nodes that show the mesh, whose weight channels animate its morph targets
    TUInt32Vector users;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        if ( scene.m_nodes[ n ].mesh == (Int32) mesh )
            users.push_back( (UInt32) n );

    // the authored levels: the nodes that show another mesh
    TUInt32Vector shownNodes, levelMeshes;
    OGRECOMMON::CLodTable::TLevelVector shownLevels;
    CORE::CString levelProblem;
    UInt32 hystereses = 0;
    for ( size_t l=0; l<levelNodes.size(); ++l )
    {
        const ASSETCONVERTER::CAssetNode& levelNode = scene.m_nodes[ levelNodes[ l ] ];
        if ( levelNode.mesh < 0 || (size_t) levelNode.mesh >= scene.m_meshes.size() || (UInt32) levelNode.mesh == mesh )
        {
            m_report.AddInfo( sourceName, levelNode.name, "the LOD level shows no other mesh than the first level: left out" );
            continue;
        }
        if ( !HasSameBones( GetSkin( levelNodes[ l ] ), skin ) )
            levelProblem = "level " + CORE::UInt32ToString( (UInt32) l + 1 ) + " has a skin with other bones than that of the first level";
        shownNodes.push_back( levelNodes[ l ] );
        levelMeshes.push_back( (UInt32) levelNode.mesh );
        shownLevels.push_back( levels[ l ] );
        if ( levels[ l ].GetHysteresis() > 0.0f )
            ++hystereses;
    }
    if ( hystereses > 0 )
        m_report.AddSkipped( sourceName, meshName, "the hysteresis of " + CORE::UInt32ToString( hystereses ) + " level(s) of detail is not cooked: OgreNext switches the levels in its culling, without a place for it" );

    // the levels of a tree have other materials and fade into each other, which the levels in a mesh cannot
    const bool isTree = skin < 0 && !levelMeshes.empty() && GUCEF_NULL != m_impostor && m_impostor->IsTree( mesh );

    const TMeshNameMap::const_iterator reserved = skin < 0 ? m_particleMeshes.find( mesh ) : m_particleMeshes.end();
    const CORE::CString name = reserved != m_particleMeshes.end() ? (*reserved).second : MakeMeshFileName( mesh );
    CMeshCooker cooker( m_environment, scene, *m_plans, m_report );
    cooker.SetProfile( m_settings.m_profile );
    const Float32 lodBias = m_settings.m_profile.m_lodBias;
    if ( !levelMeshes.empty() && levelProblem.IsNULLOrEmpty() && !isTree )
    {
        cooker.SetAuthoredLevels( levelMeshes, shownLevels, lodBias );
    }
    else
    {
        OGRECOMMON::CLodTable::TLevelVector table;
        CORE::CString method;
        ASSETCONVERTER::CAssetLodGroup::TGeneratedVector generated;
        const OGRECOMMON::CAssetLodPlan::TGeneration generation = m_lodPlan.GetGeneration( mesh, meshName, !levelNodes.empty(), scene.m_meshes[ mesh ].GetVertexCount(), scene.m_meshes[ mesh ].GetTriangleCount(),
                                                                                           table, method, generated );
        cooker.SetGeneratorSettings( OGRECOMMON::CLodGeneratorSettings( m_settings.m_lodSettings, scene, scene.m_meshes[ mesh ] ) );
        if ( OGRECOMMON::CAssetLodPlan::GENERATION_TABLE == generation )
            cooker.SetReductionTable( table, method, lodBias );
        else
        if ( OGRECOMMON::CAssetLodPlan::GENERATION_SETTINGS == generation )
            cooker.SetGeneratedLevels( generated, lodBias );
        cooker.SetStartLevel( m_lodPlan.GetGeneratedStartLevel() );
    }
    if ( !cooker.Build( mesh, name, m_materialNames, m_defaultMaterialName, skeleton, users ) || !cooker.Save( ToVfsPath( name ) ) )
    {
        m_ok = false;
        return cookedIndex;
    }
    if ( cooker.GetDroppedLevelCount() > 0 )
        m_report.AddInfo( sourceName, meshName, "MinLod " + CORE::UInt32ToString( m_lodPlan.GetGeneratedStartLevel() ) + " of the LOD settings or the profile: the first " + CORE::UInt32ToString( cooker.GetDroppedLevelCount() ) + " level(s) are left out" );
    if ( cooker.GetLevelCount() > 0 )
        m_report.AddInfo( sourceName, meshName, CORE::UInt32ToString( cooker.GetLevelCount() ) + ( levelMeshes.empty() ? " generated" : " authored" ) + " level(s) of detail" );
    CORE::CString::StringVector references;
    references.push_back( m_materialDocument );
    if ( skin >= 0 && (size_t) skin < m_skeletonNames.size() )
        references.push_back( m_skeletonNames[ skin ] );
    m_meshes[ cookedIndex ].name = name;
    m_meshes[ cookedIndex ].morphTargets = cooker.GetMorphTargetNames();
    m_meshes[ cookedIndex ].restWeightsBaked = cooker.HasBakedRestWeights();

    // levels that cannot be in the mesh are meshes of their own, for an application that switches them
    if ( levelProblem.IsNULLOrEmpty() )
        levelProblem = cooker.GetLevelProblem();
    if ( !levelMeshes.empty() && ( isTree || !levelProblem.IsNULLOrEmpty() ) )
    {
        for ( size_t l=0; l<levelMeshes.size(); ++l )
        {
            const size_t level = CookMesh( levelMeshes[ l ], GetSkin( shownNodes[ l ] ), TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector() );
            if ( m_meshes[ level ].name.IsNULLOrEmpty() )
                continue;
            shownLevels[ l ].SetManualMeshName( m_meshes[ level ].name );
            m_meshes[ cookedIndex ].levelMeshes.push_back( shownLevels[ l ] );
            references.push_back( m_meshes[ level ].name );
        }
        if ( isTree )
        {
            m_meshes[ cookedIndex ].shadowLevel = m_meshes[ cookedIndex ].levelMeshes.empty() ? 0 : 1;
            m_report.AddInfo( sourceName, meshName, CORE::UInt32ToString( (UInt32) levelMeshes.size() ) + " level(s) of the tree are meshes of their own, which COgreNextSceneExtras of pluginglueOGRENEXT fades into each other" );
        }
        else
            m_report.AddApproximation( sourceName, meshName, "the authored levels of detail are not in the mesh: " + levelProblem + ". They are meshes of their own that the .scene.gucef.json lists for the node; OgreNext does not switch them by itself" );
    }
    // no level for the meshes that are a level of another mesh or that only instances show, nor for skinned meshes
    if ( skin < 0 && !users.empty() && !m_lodPlan.IsSecondaryMesh( mesh ) )
        CookImpostor( cooker, m_meshes[ cookedIndex ], references );
    AddFile( name, references );
    return cookedIndex;
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::PrepareImpostors( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_impostor;
    m_impostor = GUCEF_NEW CImpostorCook( m_environment, *m_scene, m_names, m_textures, m_profileDir, m_settings.m_resourcePath, m_report );
    CImpostorCook::SSettings settings;
    CORE::CString problem;
    if ( !settings.Read( m_settings.m_lodSettings, problem ) )
    {
        m_report.AddWarning( COgreNextCooker::TargetName, m_names.GetAssetStem(), "the impostor settings of the LOD rules are refused: " + problem + ": no impostors are made" );
        settings.enabled = false;
    }
    if ( settings.enabled && !settings.isForTreesOnly && m_lodPlan.IsDisabled() )
    {
        m_report.AddSkipped( COgreNextCooker::TargetName, m_names.GetAssetStem(), "LOD policy none: no impostors are made" );
        settings.enabled = false;
    }
    settings.enabled = settings.enabled && !m_lodPlan.IsDisabled();
    m_impostor->SetSettings( settings );
    m_impostor->SetCodec( GetDataCodec() );
    m_impostor->SetFileSink( &CAssetCook::WriteDataFile, this );
    m_impostor->SetReferenceSink( &CAssetCook::ReportFile, this );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookImpostor( const CMeshCooker& cooker, SCookedMesh& cooked, CORE::CString::StringVector& references )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_impostor || !m_impostor->IsWanted( cooked.mesh ) )
        return;
    CORE::CString impostorMesh;
    const CImpostorCook::EOutcome outcome = m_impostor->Cook( cooked.mesh, cooked.name, impostorMesh );
    if ( CImpostorCook::OUTCOME_FAILED == outcome )
        m_ok = false;
    if ( CImpostorCook::OUTCOME_MADE != outcome )
        return;

    // below the levels in the mesh and those that are meshes of their own
    const Float32 lodBias = m_settings.m_profile.m_lodBias;
    Float32 lastValue = cooker.GetLastLevelValue();
    for ( size_t l=0; l<cooked.levelMeshes.size(); ++l )
    {
        const Float32 value = OGRECOMMON::CLodTable::ToStrategyValue( cooked.levelMeshes[ l ].GetScreenRelativeHeight(), lodBias );
        if ( lastValue <= 0.0f || value < lastValue )
            lastValue = value;
    }
    OGRECOMMON::CLodLevel level;
    level.SetScreenRelativeHeight( m_impostor->GetSettings().screenRelativeHeight );
    const Float32 value = OGRECOMMON::CLodTable::ToStrategyValue( level.GetScreenRelativeHeight(), lodBias );
    if ( lastValue > 0.0f && value >= lastValue )
    {
        // the value goes with the square of the height
        level.SetScreenRelativeHeight( 0.5f * level.GetScreenRelativeHeight() * sqrtf( lastValue / value ) );
        m_report.AddInfo( COgreNextCooker::TargetName, m_scene->m_meshes[ cooked.mesh ].name, "the impostor takes over below the last level of detail, at the screen relative height " + CORE::FloatToString( level.GetScreenRelativeHeight() ) + " (the setting is not below that level)" );
    }
    level.SetManualMeshName( impostorMesh );
    cooked.levelMeshes.push_back( level );
    references.push_back( impostorMesh );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::PlanParticleMeshes( const ASSETCONVERTER::CAssetParticleSystem& system, GUCEF::vector< OGRECOMMON::CParticleMeshEntryOutput >& outputs )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const ASSETCONVERTER::CAssetParticleSystem::SMeshParticles& settings = system.meshParticles;
    outputs.clear();
    outputs.resize( settings.meshes.size() );
    for ( size_t e=0; e<settings.meshes.size(); ++e )
    {
        const Int32 meshIndex = settings.meshes[ e ].mesh;
        if ( meshIndex < 0 || (size_t) meshIndex >= scene.m_meshes.size() )
        {
            m_report.AddWarning( COgreNextCooker::TargetName, system.name, "entry " + CORE::UInt32ToString( (UInt32) e ) + " of the mesh particles has no mesh: it is not written" );
            continue;
        }
        bool hasMorphTargets = false;
        for ( size_t s=0; s<scene.m_meshes[ (size_t) meshIndex ].subMeshes.size(); ++s )
            hasMorphTargets = hasMorphTargets || !scene.m_meshes[ (size_t) meshIndex ].subMeshes[ s ].m_morphTargets.empty();
        if ( hasMorphTargets )
        {
            m_report.AddSkipped( COgreNextCooker::TargetName, system.name, "the mesh " + scene.m_meshes[ (size_t) meshIndex ].name + " of the mesh particles has morph targets, whose meshes are of a format that particles cannot show: its entry is not written" );
            continue;
        }
        CORE::CString& meshFile = m_particleMeshes[ (UInt32) meshIndex ];
        if ( meshFile.IsNULLOrEmpty() )
            meshFile = MakeMeshFileName( (UInt32) meshIndex );
        outputs[ e ].SetMeshFile( meshFile );

        // the submeshes of the cooked mesh: those of the source merged by material
        ASSETCONVERTER::CAssetMesh merged;
        ASSETCONVERTER::CMeshPreparation::MergeSubMeshesByMaterial( scene.m_meshes[ (size_t) meshIndex ], merged );
        for ( size_t s=0; s<merged.subMeshes.size(); ++s )
        {
            Int32 material = merged.subMeshes[ s ].m_materialIndex;
            if ( !settings.overrideMaterials.empty() )
            {
                const Int32 over = settings.overrideMaterials.size() == 1 ? settings.overrideMaterials[ 0 ] : ( s < settings.overrideMaterials.size() ? settings.overrideMaterials[ s ] : -1 );
                if ( over >= 0 && (size_t) over < scene.m_materials.size() )
                    material = over;
            }
            else
            if ( system.renderer.material >= 0 && (size_t) system.renderer.material < scene.m_materials.size() )
                material = system.renderer.material;
            outputs[ e ].AddMaterial( material >= 0 && (size_t) material < m_materialNames.size() ? m_materialNames[ (size_t) material ] : m_defaultMaterialName );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookParticlesAndSounds( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString stem = m_names.GetAssetStem();

    GUCEF::vector< ASSETCONVERTER::CAssetParticleSystem > particleSystems;
    CORE::CString::StringVector particleTemplates;
    CORE::CString::StringVector particleMaterials;
    GUCEF::vector< bool > soundOnly;
    ASSETCONVERTER::CAssetGasSimulation::TGasSimulationVector gasSimulations;
    GUCEF::vector< Int32 > gasNodes;
    OGRECOMMON::CAssetEffectBuilder::ReadEffectSources( sidecar, m_names, stem, sourceName, m_report, particleSystems, particleTemplates, particleMaterials, soundOnly, gasSimulations, gasNodes );

    // the materials and particle systems, all in one document
    bool needsDefault = false;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            needsDefault = needsDefault || scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex < 0 || (size_t) scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex >= scene.m_materials.size();
    if ( !scene.m_materials.empty() || needsDefault || !particleSystems.empty() )
    {
        m_materialDocument = m_names.MakeFileName( stem, "material.json", "asset" );
        CHlmsMaterialWriter document( scene, *m_plans, m_textures, m_settings.m_profile, m_names.MakeMaterialName( "blocks", "blocks", "blocks" ), m_report );
        document.SetGraphs( &m_graphs );
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            document.AddMaterial( m_materialNames[ m ], (Int32) m );
        if ( needsDefault )
            document.AddMaterial( m_defaultMaterialName, -1 );

        // the outfits that are worn: the intermediate says which, the pack setting "hiddenFaceSets" (a list of names, or "none")
        // chooses others. The hidden triangles keep their place in the mesh with a material variant per material and sets
        ASSETCONVERTER::CAssetHiddenFaceSet::THiddenFaceSetVector hiddenFaceSets( scene.m_hiddenFaceSets );
        const UInt32 activeSets = OGRECOMMON::CHiddenFaceNames::GetWornSets( hiddenFaceSets, m_settings.m_settings, sourceName, stem, m_report );
        CORE::CString::StringSet variants;
        for ( size_t m=0; m<scene.m_meshes.size(); ++m )
            for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            {
                const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
                if ( 0 == subMesh.m_hiddenBy )
                    continue;
                const Int32 material = subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < scene.m_materials.size() ? subMesh.m_materialIndex : -1;
                const CORE::CString baseName = material >= 0 ? m_materialNames[ (size_t) material ] : m_defaultMaterialName;
                const CORE::CString variantName = OGRECOMMON::CHiddenFaceNames::MaterialNameOf( baseName, scene, subMesh.m_hiddenBy );
                if ( !variants.insert( variantName ).second )
                    continue;
                if ( 0 != ( subMesh.m_hiddenBy & activeSets ) )
                    document.AddHiddenMaterial( variantName );
                else
                {
                    document.AddMaterial( variantName, material );
                    if ( m_graphs.HasOwnGraph( material ) )
                        m_graphMaterialNames[ material ].push_back( variantName );
                }
            }

        for ( size_t p=0; p<particleSystems.size(); ++p )
        {
            if ( soundOnly[ p ] )
                document.AddHiddenParticleMaterial( particleMaterials[ p ] );
            else
            if ( ASSETCONVERTER::PARTICLERENDER_NONE != particleSystems[ p ].renderer.mode && ASSETCONVERTER::PARTICLERENDER_LIGHT != particleSystems[ p ].renderer.mode &&
                 ASSETCONVERTER::PARTICLERENDER_MESH != particleSystems[ p ].renderer.mode )
                document.AddParticleMaterial( particleMaterials[ p ], particleSystems[ p ] );
        }

        CORE::CString::StringVector textureNames;
        for ( size_t r=0; r<document.GetReferences().size(); ++r )
        {
            CORE::CString relative;
            if ( m_textures.ToResourceName( document.GetReferences()[ r ], relative ) )
            {
                textureNames.push_back( relative );
                AddFile( relative, CORE::CString::StringVector() );
            }
        }
        const CORE::CString::StringVector& graphTextures = m_graphs.GetTextureFiles();
        for ( size_t t=0; t<graphTextures.size(); ++t )
        {
            if ( std::find( textureNames.begin(), textureNames.end(), graphTextures[ t ] ) != textureNames.end() )
                continue;
            textureNames.push_back( graphTextures[ t ] );
            AddFile( graphTextures[ t ], CORE::CString::StringVector() );
        }
        textureNames.insert( textureNames.end(), m_graphs.GetFiles().begin(), m_graphs.GetFiles().end() );
        m_materialFactors = document.GetFactors();
        if ( WriteText( m_materialDocument, document.GetText() ) )
            AddFile( m_materialDocument, textureNames );
    }

    // the particle script: every system as a template; the systems that only a sub-emitter starts are not attached
    CORE::CString visualEffectId;
    CORE::CString visualEffectFile;
    Float32 visualEffectDuration = 0.0f;
    OGRECOMMON::CAssetEffectBuilder effect( scene, m_report, sourceName, &NodeRotationDegrees, (UInt32) particleSystems.size() );
    if ( !particleSystems.empty() || !gasSimulations.empty() )
    {
        OGRECOMMON::CParticleScriptWriter particles( scene, m_report, sourceName, OGRECOMMON::PARTICLESCRIPTDIALECT_OGRENEXT );
        particles.SetParticleScale( m_settings.m_profile.m_particleScale );
        GUCEF::vector< OGRECOMMON::CParticleScriptWriter::TMeshOutputVector > meshOutputs( particleSystems.size() );
        for ( size_t p=0; p<particleSystems.size(); ++p )
            if ( ASSETCONVERTER::PARTICLERENDER_MESH == particleSystems[ p ].renderer.mode && !soundOnly[ p ] )
                PlanParticleMeshes( particleSystems[ p ], meshOutputs[ p ] );
        GUCEF::vector< bool > written( particleSystems.size(), false );
        bool lightsOrDecals = false;
        for ( size_t p=0; p<particleSystems.size(); ++p )
        {
            if ( OGRECOMMON::CAssetEffectBuilder::DrawsParticles( particleSystems[ p ] ) )
                written[ p ] = particles.AddSystem( particleTemplates[ p ], particleMaterials[ p ], particleSystems[ p ], &meshOutputs[ p ] );
            else
                written[ p ] = lightsOrDecals = true;
        }
        m_particleCount = particles.GetSystemCount();
        CORE::CString particleName;
        if ( m_particleCount > 0 )
        {
            particleName = m_names.MakeFileName( stem, "particle", "asset" );
            CORE::CString::StringVector references;
            references.push_back( m_materialDocument );
            for ( size_t p=0; p<meshOutputs.size(); ++p )
                for ( size_t e=0; e<meshOutputs[ p ].size(); ++e )
                    if ( meshOutputs[ p ][ e ].HasMeshFile() )
                        references.push_back( meshOutputs[ p ][ e ].GetMeshFile() );
            if ( WriteText( particleName, particles.GetText() ) )
                AddFile( particleName, references );
        }

        // the effect of the asset: a particle layer per attached system that plays on its own
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
        {
            const Int32 system = scene.m_nodes[ n ].particleSystem;
            if ( system < 0 || (size_t) system >= particleSystems.size() || !written[ system ] )
                continue;
            const ASSETCONVERTER::CAssetParticleSystem& source = particleSystems[ system ];
            if ( ASSETCONVERTER::CAssetParticleSystem::IsSubEmitter( particleSystems, (UInt32) system ) )
            {
                m_report.AddSkipped( sourceName, source.name, "the system is a sub-emitter: its template is written but it is not attached to its node" );
                continue;
            }
            if ( OGRECOMMON::CAssetEffectBuilder::DrawsParticles( source ) )
            {
                const Float32 prewarmSec = OGRECOMMON::CAssetEffectBuilder::PlaySeconds( source, source.prewarm );
                const Float32 delaySec = OGRECOMMON::CAssetEffectBuilder::PlaySeconds( source, source.startDelay.GetAverage() );
                extras.SetParticleSystem( (UInt32) n, particleTemplates[ system ], prewarmSec, delaySec, source.playOnAwake );
                if ( GUCEF_NULL != m_gupScene )
                    m_gupScene->SetParticleSystem( (UInt32) n, particleTemplates[ system ], prewarmSec, delaySec, source.playOnAwake );
            }
            CORE::CString::StringVector meshes;
            for ( size_t e=0; e<meshOutputs[ system ].size(); ++e )
                meshes.push_back( meshOutputs[ system ][ e ].GetMeshFile() );
            effect.AddParticleSystem( (UInt32) n, (UInt32) system, source, particleTemplates[ system ], particleMaterials[ system ], meshes );
        }
        // the gas of the nodes, after the layers of the particle systems it takes its sources from
        for ( size_t g=0; g<gasSimulations.size() && g<gasNodes.size(); ++g )
        {
            const Int32 node = gasNodes[ g ];
            if ( node >= 0 && (size_t) node < scene.m_nodes.size() )
                effect.AddGasSimulation( (UInt32) node, gasSimulations[ g ] );
        }
        if ( ( m_particleCount > 0 || lightsOrDecals || effect.HasGas() ) && effect.HasLayers() )
        {
            const CORE::CString effectId = m_names.MakeMaterialName( "effect", "effect", "effect" );
            const CORE::CString effectName = m_names.MakeFileName( stem, "gupvfx", "asset.effect" );
            CORE::CString problem;
            CORE::CDataNode document;
            if ( !effect.Serialize( effectId, document, problem ) )
            {
                m_report.AddError( sourceName, effectName, "the effect cannot be made: " + problem );
                m_ok = false;
            }
            else
            if ( ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( effectName ), document ) )
            {
                CORE::CString::StringVector references;
                references.push_back( particleName );
                if ( lightsOrDecals )
                    references.push_back( m_materialDocument );
                AddFile( effectName, references );
                visualEffectId = effectId;
                visualEffectFile = effectName;
                visualEffectDuration = effect.GetDuration();
            }
            else
            {
                m_report.AddError( sourceName, effectName, "the effect cannot be written" );
                m_ok = false;
            }
        }
    }

    // the sounds of the asset: the cooked audio files with an audio effect each, and a special effect that plays them with the visual effect
    ASSETCONVERTER::CAssetAudioEffect::TAudioEffectVector audioEffects;
    ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector soundEmitters;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadAudioEffects( sidecar, audioEffects, ASSETCONVERTER::CConversionSidecar::GetIntermediateDir( m_asset.sidecarFile, m_asset.assetPath ) ) ||
         !ASSETCONVERTER::CConversionSidecar::ReadSoundEmitters( sidecar, soundEmitters ) )
        m_report.AddWarning( sourceName, stem, "an audio effect or sound emitter of the sidecar cannot be read" );
    if ( !audioEffects.empty() )
    {
        OGRECOMMON::CAudioCook audio( m_settings, sourceName, m_profileDir, m_names, m_report );
        if ( !audio.CookEffects( audioEffects, m_cookedAudio ) )
            m_ok = false;
        if ( !soundEmitters.empty() )
        {
            CORE::CString specialEffectFile;
            audio.CookSpecialEffect( stem, soundEmitters, m_cookedAudio, visualEffectId, visualEffectFile, visualEffectDuration,
                                     visualEffectId.IsNULLOrEmpty() ? CORE::CString::StringVector() : effect.GetSystemLayers(), specialEffectFile );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteExtras( const CORE::CString& sceneName, const CSceneFormatWriter& format, const ASSETCONVERTER::CAssetPrefab* prefab, bool isScene, CSceneExtrasWriter& extras, CORE::CString& extrasName )
{GUCEF_TRACE;

    extrasName.Clear();
    CORE::CDataNode document;
    if ( !extras.Write( format, prefab, isScene, document ) )
        return false;

    const CORE::CString name = ( sceneName.EndsWith( SceneSuffix ) ? sceneName.SubstrFromRange( 0, sceneName.Length() - CORE::CString( SceneSuffix ).Length() ) : sceneName ) + ".scene.gucef.json";
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( ToVfsPath( name ) ) );
    if ( !ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( name ), document ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, name, "the file cannot be written" );
        m_ok = false;
        return false;
    }
    extrasName = name;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookScenes( const CORE::CDataNode& sidecar, CSceneFormatWriter& format, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString stem = m_names.GetAssetStem();

    GUCEF::vector< ASSETCONVERTER::CAssetPrefab > prefabs;
    OGRECOMMON::CPrefabReader::Read( sidecar, scene, sourceName, m_report, prefabs );
    const ASSETCONVERTER::CAssetPrefab* wholeAsset = OGRECOMMON::CPrefabReader::FindWholeAsset( scene, prefabs );

    GUCEF::vector< ASSETCONVERTER::CAssetLight > sidecarLights;
    if ( ASSETCONVERTER::CConversionSidecar::ReadLights( sidecar, sidecarLights ) && sidecarLights.size() == scene.m_lights.size() )
    {
        format.SetLights( sidecarLights );
        if ( GUCEF_NULL != m_gupScene )
            m_gupScene->SetLights( sidecarLights );
    }

    ASSETCONVERTER::CAssetDecal::TDecalVector decals( scene.m_decals );
    if ( decals.empty() && !ASSETCONVERTER::CConversionSidecar::ReadDecals( sidecar, decals ) )
        m_report.AddWarning( sourceName, stem, "a decal of the sidecar cannot be read" );
    CDecalArrayCook decalArrays( scene, m_names, m_settings.m_profile, m_report );
    if ( !decalArrays.Cook( decals, stem, &CAssetCook::WriteDataFile, this ) )
        m_ok = false;
    format.SetDecals( decals, decalArrays );
    extras.SetDecals( decals, decalArrays );
    if ( GUCEF_NULL != m_gupScene )
        m_gupScene->SetDecals( decals );
    CORE::CString::StringVector decalFiles;
    decalArrays.GetFiles( decalFiles );
    CLayerArrayCook layerArrays( scene, m_names, m_settings.m_profile, m_report );
    if ( !layerArrays.Cook( m_settings.m_settings, stem, &CAssetCook::WriteDataFile, this ) )
        m_ok = false;

    ASSETCONVERTER::CAssetSocket::TSocketVector sockets( scene.m_sockets );
    if ( sockets.empty() && !ASSETCONVERTER::CConversionSidecar::ReadSockets( sidecar, scene, sockets ) )
        m_report.AddWarning( sourceName, stem, "a socket hangs on a node that the scene does not have: it is left out" );
    extras.SetSockets( sockets );

    GUCEF::vector< ASSETCONVERTER::CAssetCamera > sidecarCameras;
    if ( ASSETCONVERTER::CConversionSidecar::ReadCameras( sidecar, sidecarCameras ) && sidecarCameras.size() == scene.m_cameras.size() )
    {
        extras.SetCameras( sidecarCameras );
        if ( GUCEF_NULL != m_gupScene )
            m_gupScene->SetCameras( sidecarCameras );
    }

    ASSETCONVERTER::CAssetEnvironment environment;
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
        format.SetEnvironment( environment );
        extras.SetEnvironment( environment );
        CookSkyTexture( environment, extras );
        if ( GUCEF_NULL != m_gupScene )
            m_gupScene->SetEnvironment( environment, CORE::CString::Empty );
        m_environmentOfScene = environment;
    }

    // an instance of an asset that is a nested prefab is no mesh
    CORE::CString::StringVector notMeshAssets;
    ASSETCONVERTER::CAssetReference::TReferenceVector relations;
    if ( ASSETCONVERTER::CConversionSidecar::ReadRelations( sidecar, relations ) )
        for ( size_t r=0; r<relations.size(); ++r )
            if ( relations[ r ].kind == ASSETCONVERTER::CAssetReference::KindInstancesPrefab )
                notMeshAssets.push_back( relations[ r ].target );
    format.SetReferencedMeshes( m_settings.m_resourcePath, notMeshAssets );
    format.SetMaterialNames( m_materialNames );
    extras.SetMaterialNames( m_materialNames );
    extras.SetResourcePath( m_settings.m_resourcePath );
    if ( GUCEF_NULL != m_gupScene )
    {
        m_gupScene->SetReferencedMeshes( m_settings.m_resourcePath, notMeshAssets );
        m_gupScene->SetMaterialNames( m_materialNames );
    }

    for ( size_t r=0; r<scene.m_rootNodes.size(); ++r )
        if ( scene.m_nodes[ scene.m_rootNodes[ r ] ].extras.IsAttribute( "gucefTemplates" ) )
        {
            format.ExcludeFromScene( scene.m_rootNodes[ r ] );
            if ( GUCEF_NULL != m_gupScene )
                m_gupScene->ExcludeFromScene( scene.m_rootNodes[ r ] );
        }

    const CORE::CString sceneName = m_names.MakeFileName( stem, "scene.json", "asset" );
    const CORE::CString sceneText = format.Write( scene.m_rootNodes, wholeAsset, -1 );
    const CSceneFormatWriter::TNameMap nodeNames = format.GetNodeNames();
    CORE::CString extrasName;
    CORE::CString::StringVector sceneReferences( format.GetReferences() );
    sceneReferences.insert( sceneReferences.end(), decalFiles.begin(), decalFiles.end() );
    CookSceneData( sidecar, nodeNames, extras );
    sceneReferences.insert( sceneReferences.end(), m_dataFiles.begin(), m_dataFiles.end() );
    WriteExtras( sceneName, format, wholeAsset, true, extras, extrasName );
    if ( WriteText( sceneName, sceneText ) )
    {
        sceneReferences.push_back( extrasName );
        AddFile( sceneName, sceneReferences );
    }
    if ( !extrasName.IsNULLOrEmpty() )
        AddFile( extrasName, CORE::CString::StringVector() );

    // Also emit canonical gucefSCENE (.gupscene.json) alongside OgreNext SceneFormat (.scene.json)
    if ( GUCEF_NULL != m_gupScene )
    {
        m_gupScene->SetNodeNameMap( nodeNames );
        const CORE::CString gupSceneName = m_names.MakeFileName( stem, "gupscene.json", "asset.gupscene" );
        CORE::CDynamicBuffer gupBytes( 4096, true );
        CORE::CString::StringVector gupRefs;
        CORE::CString gupProblem;
        if ( m_gupScene->WriteJson( scene.m_rootNodes, wholeAsset, -1, stem, gupBytes, gupRefs, gupProblem ) )
        {
            gupRefs.insert( gupRefs.end(), decalFiles.begin(), decalFiles.end() );
            gupRefs.insert( gupRefs.end(), m_dataFiles.begin(), m_dataFiles.end() );
            if ( !extrasName.IsNULLOrEmpty() )
                gupRefs.push_back( extrasName );
            if ( WriteBytes( gupSceneName, gupBytes ) )
                AddFile( gupSceneName, gupRefs );
        }
        else
        {
            m_report.AddError( sourceName, gupSceneName, "the .gupscene.json document cannot be built: " + gupProblem );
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
        const CORE::CString prefabName = m_names.MakeFileName( prefabStem, "scene.json", "prefab" + CORE::UInt32ToString( (UInt32) p ) );
        const CORE::CString text = format.Write( roots, &prefabs[ p ], (Int32) prefabs[ p ].rootNode );
        CORE::CString::StringVector references( format.GetReferences() );
        references.insert( references.end(), decalFiles.begin(), decalFiles.end() );
        WriteExtras( prefabName, format, &prefabs[ p ], false, extras, extrasName );
        if ( WriteText( prefabName, text ) )
        {
            references.push_back( extrasName );
            AddFile( prefabName, references );
        }
        if ( !extrasName.IsNULLOrEmpty() )
            AddFile( extrasName, CORE::CString::StringVector() );

        if ( GUCEF_NULL != m_gupScene )
        {
            const CORE::CString gupPrefabName = m_names.MakeFileName( prefabStem, "gupscene.json", "prefab.gupscene" + CORE::UInt32ToString( (UInt32) p ) );
            CORE::CDynamicBuffer gupBytes( 4096, true );
            CORE::CString::StringVector gupRefs;
            CORE::CString gupProblem;
            if ( m_gupScene->WriteJson( roots, &prefabs[ p ], (Int32) prefabs[ p ].rootNode, prefabStem, gupBytes, gupRefs, gupProblem ) )
            {
                gupRefs.insert( gupRefs.end(), decalFiles.begin(), decalFiles.end() );
                if ( !extrasName.IsNULLOrEmpty() )
                    gupRefs.push_back( extrasName );
                if ( WriteBytes( gupPrefabName, gupBytes ) )
                    AddFile( gupPrefabName, gupRefs );
            }
        }
    }

    CookColliders( sceneName, nodeNames );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::WriteDataFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    CAssetCook* cook = static_cast< CAssetCook* >( context );
    if ( !cook->WriteBytes( name, bytes ) )
        return false;
    cook->AddFile( name, references );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::ReportFile( void* context, const CORE::CString& name, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    static_cast< CAssetCook* >( context )->AddFile( name, references );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCook::GetDataCodec( void ) const
{GUCEF_TRACE;

    return m_settings.m_settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::CookFoliage( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString output = m_settings.m_settings.GetAttributeValueOrChildValueByName( "instanceBatchOutput" ).AsString( "expanded" );
    const bool isBatchesOnly = output.Equals( "batches", false );
    const bool isBoth = output.Equals( "both", false );
    if ( !isBatchesOnly && !isBoth && !output.Equals( "expanded", false ) )
        m_report.AddWarning( sourceName, m_names.GetAssetStem(), "the setting instanceBatchOutput is " + output + ", which is none of batches, expanded and both: expanded is used" );

    OGRECOMMON::CFoliageCook foliage( *m_scene, m_names, m_settings.m_resourcePath, m_report, sourceName );
    foliage.SetSidecar( sidecar );
    foliage.SetCodec( GetDataCodec() );
    m_areBatchesWritten = isBatchesOnly || isBoth;
    foliage.SetBatchFileWanted( m_areBatchesWritten );
    if ( ( isBatchesOnly || isBoth ) && !m_scene->m_instanceBatches.empty() )
    {
        // the mesh of a batch is part of its sidecar data: the transforms of the glTF file carry none
        OGRECOMMON::CIScenePropertySink::TNameMap meshFiles;
        ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector batches;
        ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, batches );
        for ( size_t b=0; b<m_scene->m_instanceBatches.size(); ++b )
        {
            const Int32 mesh = b < batches.size() ? batches[ b ].mesh : m_scene->m_instanceBatches[ b ].mesh;
            if ( mesh < 0 || (size_t) mesh >= m_scene->m_meshes.size() )
                continue;
            const CORE::CString& file = m_meshes[ CookMesh( (UInt32) mesh, -1, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector() ) ].name;
            if ( !file.IsNULLOrEmpty() )
                meshFiles[ (UInt32) mesh ] = file;
        }
        foliage.SetMeshFiles( meshFiles );
    }
    OGRECOMMON::CMultiScenePropertySink multiSink( extras, m_gupScene );
    OGRECOMMON::CIScenePropertySink* activeSink = &multiSink;
    if ( !foliage.Cook( m_materialNames, *activeSink, &CAssetCook::WriteDataFile, this ) )
        m_ok = false;
    m_dataFiles.insert( m_dataFiles.end(), foliage.GetFiles().begin(), foliage.GetFiles().end() );
    m_foliageFile = foliage.GetFoliageFile();
    m_grassTypes = foliage.GetGrassTypes();
    return !isBatchesOnly;
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookSceneData( const CORE::CDataNode& sidecar, const CSceneFormatWriter::TNameMap& nodeNames, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString stem = m_names.GetAssetStem();

    OGRECOMMON::CMultiScenePropertySink multiSink( extras, m_gupScene );
    OGRECOMMON::CIScenePropertySink* activeSink = &multiSink;

    if ( !scene.m_sequences.empty() || GUCEF_NULL != sidecar.FindChild( "sequences" ) )
    {
        OGRECOMMON::CSequenceCook sequences( scene, m_names, m_settings.m_resourcePath, m_report, sourceName );
        sequences.SetSidecar( sidecar );
        sequences.SetCodec( GetDataCodec() );
        sequences.SetNodeNames( nodeNames );
        CORE::CString::StringVector effectFiles;
        for ( size_t e=0; e<m_cookedAudio.size(); ++e )
            effectFiles.push_back( m_cookedAudio[ e ].fileName );
        sequences.SetAudioEffectFiles( effectFiles );
        sequences.SetMaterials( m_graphMaterialNames, m_graphCollectionNames );
        sequences.SetMaterialFactors( m_materialFactors );
        if ( !sequences.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, this ) )
            m_ok = false;
        m_dataFiles.insert( m_dataFiles.end(), sequences.GetFiles().begin(), sequences.GetFiles().end() );
    }
    if ( !m_environmentOfScene.IsEmpty() || !scene.m_lookVolumes.empty() || GUCEF_NULL != sidecar.FindChild( "lookVolumes" ) )
    {
        OGRECOMMON::CSceneLookCook look( scene, m_names, m_textures, m_report, sourceName );
        look.SetSidecar( sidecar );
        look.SetCodec( GetDataCodec() );
        look.SetEnvironment( m_environmentOfScene );
        look.SetNodeNames( nodeNames );
        look.SetSkyTextureRegistered( m_skyTextureCooked );
        if ( !look.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, &CAssetCook::ReportFile, this ) )
            m_ok = false;
        if ( !look.GetFile().IsNULLOrEmpty() )
            m_dataFiles.push_back( look.GetFile() );
    }
    if ( GUCEF_NULL != sidecar.FindChild( "bakedLighting" ) )
    {
        OGRECOMMON::CBakedLightingCook bakedLighting( scene, m_names, m_textures, m_report, sourceName );
        bakedLighting.SetSidecar( sidecar );
        bakedLighting.SetCodec( GetDataCodec() );
        bakedLighting.SetNodeNames( nodeNames );
        bakedLighting.SetIntermediateFiles( m_asset.files );
        CLinearLightmapCook pages( m_names, m_settings.m_profile, m_report );
        bakedLighting.SetPageCook( &pages );
        if ( !bakedLighting.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, &CAssetCook::ReportFile, this ) )
            m_ok = false;
        if ( bakedLighting.HasBatchBindings() && !m_areBatchesWritten )
            m_report.AddApproximation( sourceName, stem, "the instances of the instance batches are nodes of the scene, which have no baked light: with the setting instanceBatchOutput batches or both the light goes with the .gupinst files" );
        if ( !bakedLighting.GetFile().IsNULLOrEmpty() )
            m_dataFiles.push_back( bakedLighting.GetFile() );
    }
    OGRECOMMON::CRuntimeVirtualTexturePlan volumes( scene, m_report, sourceName );
    volumes.SetSidecar( sidecar );
    volumes.SetNodeNames( nodeNames );
    OGRECOMMON::CRuntimeVirtualTexturePlan::TVolumeVector volumeList;
    volumes.GetVolumes( volumeList );
    extras.SetRuntimeVirtualTextureVolumes( volumeList );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookRuntimeData( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString stem = m_names.GetAssetStem();
    const CORE::CString codec = GetDataCodec();

    OGRECOMMON::CDataObjectCook dataObjects( scene, m_names, m_settings, m_asset.assetPath, m_report, GetDataObjectCookStepRegistry(), sourceName );
    dataObjects.SetSidecar( sidecar );
    if ( !dataObjects.Cook( &CAssetCook::WriteDataFile, this ) )
        m_ok = false;

    OGRECOMMON::CMultiScenePropertySink multiSink( extras, m_gupScene );
    OGRECOMMON::CIScenePropertySink* activeSink = &multiSink;

    OGRECOMMON::CWindSourceCook::Apply( scene, *activeSink, m_report, sourceName );

    if ( !scene.m_lightProfiles.empty() || GUCEF_NULL != sidecar.FindChild( "lightProfiles" ) )
    {
        OGRECOMMON::CLightProfileCook profiles( scene, m_names, m_report, sourceName );
        profiles.SetSidecar( sidecar );
        profiles.SetCodec( codec );
        if ( !profiles.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, this ) )
            m_ok = false;
        m_dataFiles.insert( m_dataFiles.end(), profiles.GetFiles().begin(), profiles.GetFiles().end() );
    }
    if ( !scene.m_rigLogics.empty() )
    {
        OGRECOMMON::CRigLogicCook rigLogic( scene, m_names, m_report, sourceName );
        rigLogic.SetSidecar( sidecar );
        rigLogic.SetCodec( codec );
        if ( !rigLogic.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, this ) )
            m_ok = false;
        m_dataFiles.insert( m_dataFiles.end(), rigLogic.GetFiles().begin(), rigLogic.GetFiles().end() );
    }
    if ( !scene.m_cloths.empty() )
    {
        OGRECOMMON::CClothCook cloth( scene, m_names, m_report, sourceName );
        cloth.SetSidecar( sidecar );
        cloth.SetCodec( codec );
        if ( !cloth.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, this ) )
            m_ok = false;
        m_dataFiles.insert( m_dataFiles.end(), cloth.GetFiles().begin(), cloth.GetFiles().end() );
    }
    if ( !scene.m_grooms.empty() )
    {
        OGRECOMMON::CHairCook hair( scene, m_names, m_report, sourceName );
        hair.SetSidecar( sidecar );
        hair.SetCodec( codec );
        if ( !hair.Cook( stem, *activeSink, &CAssetCook::WriteDataFile, this ) )
            m_ok = false;
        m_dataFiles.insert( m_dataFiles.end(), hair.GetFiles().begin(), hair.GetFiles().end() );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookInstances( const CORE::CDataNode& sidecar, CSceneFormatWriter& format )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetScene& scene = *m_scene;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    if ( scene.m_instanceBatches.empty() )
        return;

    // the metadata of the batches and foliage types are in the sidecar; a scene read back from glTF has the transforms
    ASSETCONVERTER::CAssetInstanceBatch::TInstanceBatchVector metadata;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadInstanceBatches( sidecar, metadata ) )
        m_report.AddWarning( sourceName, m_names.GetAssetStem(), "the instance batches of the sidecar cannot be read" );
    ASSETCONVERTER::CAssetFoliageType::TFoliageTypeVector foliageTypes( scene.m_foliageTypes );
    ASSETCONVERTER::CAssetGrassType::TGrassTypeVector grassTypes;
    ASSETCONVERTER::CAssetFoliageType::TFoliageTypeVector sidecarTypes;
    if ( ASSETCONVERTER::CConversionSidecar::ReadFoliageTypes( sidecar, sidecarTypes, grassTypes ) && !sidecarTypes.empty() )
        foliageTypes = sidecarTypes;

    CORE::CString::StringVector notMeshAssets;
    ASSETCONVERTER::CAssetReference::TReferenceVector relations;
    if ( ASSETCONVERTER::CConversionSidecar::ReadRelations( sidecar, relations ) )
        for ( size_t r=0; r<relations.size(); ++r )
            if ( relations[ r ].kind == ASSETCONVERTER::CAssetReference::KindInstancesPrefab )
                notMeshAssets.push_back( relations[ r ].target );

    UInt32 expanded = 0;
    for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
    {
        const ASSETCONVERTER::CAssetInstanceBatch& own = scene.m_instanceBatches[ b ];
        if ( 0 == own.GetInstanceCount() )
            continue;
        const ASSETCONVERTER::CAssetInstanceBatch& batch = b < metadata.size() ? metadata[ b ] : own;
        const CORE::CString subject = batch.name.IsNULLOrEmpty() ? CORE::CString( "instance batch " + CORE::UInt32ToString( (UInt32) b ) ) : batch.name;

        CSceneFormatWriter::CInstances instances;
        instances.node = own.node;
        instances.namePrefix = m_names.GetAssetStem() + "/" + CORE::UInt32ToString( (UInt32) b ) + "/";
        instances.castShadows = batch.castShadows;
        instances.renderingDistance = batch.cullEnd;
        instances.transforms = own.transforms;

        // what the instances show: a mesh of another asset, a prefab asset, or a mesh of this scene
        CORE::CString source = batch.source;
        if ( source.IsNULLOrEmpty() && batch.foliageType >= 0 && (size_t) batch.foliageType < foliageTypes.size() )
            source = foliageTypes[ batch.foliageType ].mesh;
        size_t submeshes = 1;
        bool ofThisScene = false;
        const CORE::CString prefabStem = OGRECOMMON::COutputNames::PrefabSceneStem( batch.prefab );
        if ( !prefabStem.IsNULLOrEmpty() )
        {
            instances.prefabAsset = batch.prefab;
            instances.prefabScene = ASSETCONVERTER::CVfsPaths::Join( m_names.GetAssetFolder(), prefabStem + SceneSuffix );
        }
        else
        if ( !source.IsNULLOrEmpty() )
        {
            bool isMesh = true;
            for ( size_t a=0; a<notMeshAssets.size() && isMesh; ++a )
                isMesh = !( notMeshAssets[ a ] == source );
            if ( isMesh )
            {
                instances.meshName = OGRECOMMON::CCookedAssetNames::MeshOf( m_settings.m_resourcePath, source, CORE::CString::Empty );
            }
            else
            {
                instances.prefabAsset = source;
                instances.prefabScene = OGRECOMMON::CCookedAssetNames::SceneOf( m_settings.m_resourcePath, source, "scene.json" );
            }
        }
        else
        if ( batch.mesh >= 0 && (size_t) batch.mesh < scene.m_meshes.size() )
        {
            const size_t cooked = CookMesh( (UInt32) batch.mesh, -1, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector() );
            instances.meshName = m_meshes[ cooked ].name;
            submeshes = scene.m_meshes[ batch.mesh ].subMeshes.size();
            ofThisScene = true;
        }
        if ( instances.meshName.IsNULLOrEmpty() && instances.prefabScene.IsNULLOrEmpty() )
        {
            m_report.AddWarning( sourceName, subject, "the mesh of the instances cannot be named: the instances are not written" );
            continue;
        }

        // the cooked materials that replace those of the mesh, per slot
        if ( !instances.meshName.IsNULLOrEmpty() && !batch.overrideMaterials.empty() )
        {
            bool same = true;
            for ( size_t o=0; o<batch.overrideMaterials.size(); ++o )
            {
                CORE::CString cooked;
                for ( size_t m=0; m<scene.m_materials.size() && m<m_materialNames.size() && cooked.IsNULLOrEmpty(); ++m )
                    if ( !batch.overrideMaterials[ o ].IsNULLOrEmpty() && scene.m_materials[ m ].m_name == batch.overrideMaterials[ o ] )
                        cooked = m_materialNames[ m ];
                if ( cooked.IsNULLOrEmpty() && !batch.overrideMaterials[ o ].IsNULLOrEmpty() )
                    m_report.AddApproximation( sourceName, subject, "the material " + batch.overrideMaterials[ o ] + " of the instances is not a material of this asset: the instances keep the material of their mesh" );
                instances.datablocks.push_back( cooked );
                same = same && cooked == instances.datablocks[ 0 ];
            }
            if ( same && instances.datablocks[ 0 ].IsNULLOrEmpty() )
                instances.datablocks.clear();
            else
            if ( same )
            {
                instances.datablocks.resize( submeshes, instances.datablocks[ 0 ] );
                if ( !ofThisScene )
                    m_report.AddApproximation( sourceName, subject, "the submeshes of the mesh asset " + source + " are not known to this cook: the material override is that of its first submesh" );
            }
        }
        if ( batch.cullStart > 0.0f )
            m_report.AddApproximation( sourceName, subject, "the distance from which the instances are drawn is not cooked: they are drawn from the camera on" );

        expanded += own.GetInstanceCount();
        format.AddInstances( instances );
    }
    if ( expanded > 0 )
        m_report.AddInfo( sourceName, m_names.GetAssetStem(), CORE::UInt32ToString( expanded ) + " instance(s) written as nodes of the scene" );
}

/*-------------------------------------------------------------------------*/

void
CAssetCook::CookColliders( const CORE::CString& sceneName, const CSceneFormatWriter::TNameMap& nodeNames )
{GUCEF_TRACE;

    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    const CORE::CString stem = m_names.GetAssetStem();
    const UInt32 colliders = ASSETCONVERTER::CCollisionWriter::CountColliders( *m_scene );
    if ( 0 == colliders )
        return;
    if ( m_settings.m_colliderPolicy.Equals( "none", false ) )
    {
        m_report.AddSkipped( sourceName, stem, "collider policy none: " + CORE::UInt32ToString( colliders ) + " collider(s) not written" );
        return;
    }

    const CORE::CString collisionName = m_names.MakeFileName( stem + ".collision", "json", "asset.collision" );
    const CORE::CString meshFileName = m_names.MakeFileName( stem + ".collision", "bin", "asset.collision" );
    CORE::CDataNode document;
    CORE::CDynamicBuffer meshData;
    ASSETCONVERTER::CCollisionWriter::Build( *m_scene, m_asset.assetPath, sceneName, meshFileName, nodeNames, document, meshData );
    CORE::CString::StringVector references;
    references.push_back( sceneName );
    if ( meshData.GetDataSize() > 0 && WriteBytes( meshFileName, meshData ) )
    {
        AddFile( meshFileName, CORE::CString::StringVector() );
        references.push_back( meshFileName );
    }
    if ( ASSETCONVERTER::CCanonicalJson::Store( ToVfsPath( collisionName ), document ) )
    {
        AddFile( collisionName, references );
    }
    else
    {
        m_report.AddError( sourceName, collisionName, "the colliders cannot be written" );
        m_ok = false;
    }
}

/*-------------------------------------------------------------------------*/

/** The layers that a page of a terrain can have in OgreNextPlugin_GucefTerrain */
static const UInt32 MaxTerrainLayers = 8;

void
CAssetCook::CookTerrains( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras )
{GUCEF_TRACE;

    CTerrainCooker terrains( m_names, m_textures, m_settings.m_resourcePath, m_report );
    terrains.SetSettings( m_settings.m_settings );
    // the shader blends this many: the layers with the least weight are left out here, where the report names them
    const UInt32 wanted = m_settings.m_settings.GetAttributeValueOrChildValueByName( "terrainMaxLayers" ).AsUInt32( MaxTerrainLayers );
    terrains.SetMaxLayers( 0 == wanted || wanted > MaxTerrainLayers ? MaxTerrainLayers : wanted );
    OGRECOMMON::CMultiScenePropertySink multiSink( extras, m_gupScene );
    OGRECOMMON::CIScenePropertySink* activeSink = &multiSink;
    if ( !terrains.CookScene( *m_scene, sidecar, m_foliageFile, m_grassTypes, *activeSink, m_dataFiles, &CAssetCook::WriteDataFile, &CAssetCook::ReportFile, this ) )
        m_ok = false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCook::Cook( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_scene = &scene;
    m_ok = true;
    CSceneFormatWriter format( scene, m_report );
    CSceneExtrasWriter extras( scene, m_report );
    OGRECOMMON::CGupSceneWriter gupScene( scene, "ogrenext" );
    m_gupScene = &gupScene;

    for ( size_t m=0; m<scene.m_materials.size(); ++m )
        m_materialNames.push_back( m_names.MakeMaterialName( scene.m_materials[ m ].m_name, "material" + CORE::UInt32ToString( (UInt32) m ), "material:" + CORE::UInt32ToString( (UInt32) m ) ) );
    m_defaultMaterialName = m_names.MakeMaterialName( "Default", "Default", "default" );

    CookGraphs( sidecar );
    GUCEF_DELETE m_plans;
    m_plans = GUCEF_NEW CMaterialPlanTable( scene, m_report, &m_graphs );
    CookParticlesAndSounds( sidecar, extras );
    CookSkeletons();

    m_lodPlan.SetCanDropGeneratedLevels( true );
    m_lodPlan.Build( scene, sidecar );
    PrepareImpostors();

    // the meshes the nodes show
    ASSETCONVERTER::CAssetHiddenFaceSet::THiddenFaceSetVector hiddenFaceSets( scene.m_hiddenFaceSets );
    const UInt32 activeSets = OGRECOMMON::CHiddenFaceNames::GetWornSets( hiddenFaceSets, m_settings.m_settings, COgreNextCooker::TargetName, m_names.GetAssetStem(), m_report );
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
        if ( m_lodPlan.IsSecondaryNode( (UInt32) n ) )
        {
            // the node shows a level of detail of another node
            format.Exclude( (UInt32) n );
            gupScene.Exclude( (UInt32) n );
            continue;
        }
        if ( node.mesh < 0 || (size_t) node.mesh >= scene.m_meshes.size() )
            continue;
        UInt32 meshSets = 0;
        for ( size_t s=0; s<scene.m_meshes[ node.mesh ].subMeshes.size(); ++s )
            meshSets |= scene.m_meshes[ node.mesh ].subMeshes[ s ].m_hiddenBy;
        const Int32 skin = GetSkin( (UInt32) n );
        const SCookedMesh& cooked = m_meshes[ CookMesh( (UInt32) n, skin ) ];
        if ( cooked.name.IsNULLOrEmpty() )
            continue;
        format.SetItem( (UInt32) n, cooked.name, skin >= 0 );
        gupScene.SetRenderable( (UInt32) n, cooked.name, skin >= 0, false );
        if ( !cooked.levelMeshes.empty() )
            extras.SetLevelMeshes( (UInt32) n, cooked.levelMeshes, m_settings.m_profile.m_lodBias, cooked.shadowLevel );
        if ( !cooked.morphTargets.empty() )
        {
            GUCEF::vector< Float32 > restWeights( cooked.morphTargets.size(), 0.0f );
            for ( size_t s=0; s<scene.m_meshes[ node.mesh ].subMeshes.size() && !cooked.restWeightsBaked; ++s )
            {
                const ASSETCONVERTER::CAssetSubMesh::TMorphTargetVector& targets = scene.m_meshes[ node.mesh ].subMeshes[ s ].m_morphTargets;
                for ( size_t t=0; t<targets.size() && t<restWeights.size(); ++t )
                    restWeights[ t ] = ASSETCONVERTER::CMeshPreparation::GetRestWeight( &node, targets[ t ], t );
            }
            extras.SetMorphTargets( (UInt32) n, cooked.name, cooked.morphTargets, restWeights );
        }
        if ( 0 != meshSets )
        {
            const CORE::CString allSetsStr = ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, meshSets, "+" );
            const CORE::CString activeSetsStr = ASSETCONVERTER::CAssetHiddenFaceSet::NamesOf( hiddenFaceSets, meshSets & activeSets, "+" );
            extras.SetNodeProperty( (UInt32) n, "gucefHiddenFaceSets", allSetsStr );
            extras.SetNodeProperty( (UInt32) n, "gucefActiveHiddenFaceSets", activeSetsStr );
            gupScene.SetRenderableProperty( (UInt32) n, "gucefHiddenFaceSets", allSetsStr );
            gupScene.SetRenderableProperty( (UInt32) n, "gucefActiveHiddenFaceSets", activeSetsStr );
        }
    }

    // the meshes that particles show and no node does, or only one with a skin
    for ( TMeshNameMap::const_iterator m=m_particleMeshes.begin(); m!=m_particleMeshes.end(); ++m )
        if ( m_meshes[ CookMesh( (*m).first, -1, TUInt32Vector(), OGRECOMMON::CLodTable::TLevelVector() ) ].name.IsNULLOrEmpty() )
            m_report.AddWarning( COgreNextCooker::TargetName, scene.m_meshes[ (*m).first ].name, "the mesh is not cooked: the particles that show it draw nothing" );

    if ( CookFoliage( sidecar, extras ) )
        CookInstances( sidecar, format );
    CookTerrains( sidecar, extras );
    CookRuntimeData( sidecar, extras );
    CookScenes( sidecar, format, extras );

    UInt32 meshCount = 0;
    for ( size_t i=0; i<m_meshes.size(); ++i )
        if ( !m_meshes[ i ].name.IsNULLOrEmpty() )
            ++meshCount;
    m_report.AddInfo( COgreNextCooker::TargetName, m_names.GetAssetStem(), "cooked for OgreNext: " + CORE::UInt32ToString( meshCount ) + " mesh(es), " + CORE::UInt32ToString( (UInt32) scene.m_skins.size() ) + " skeleton(s), " +
                      CORE::UInt32ToString( (UInt32) scene.m_materials.size() ) + " material(s), " + CORE::UInt32ToString( m_particleCount ) + " particle system(s)" );
    m_gupScene = GUCEF_NULL;
    m_scene = GUCEF_NULL;
    return m_ok;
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
