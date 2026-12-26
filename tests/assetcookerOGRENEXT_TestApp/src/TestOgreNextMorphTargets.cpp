/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgrePose.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextMorphTargets.h"
#include "TestOgreNextReadMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const MorphPluginGroup = "assetcookerOGRENEXT_TestApp_Morph";
typedef GUCEF::vector< UInt32 > TNodes;

/*-------------------------------------------------------------------------*/

/** Builds a mesh of the scene without a skin and writes it to the path; the names of its morph targets in 'names' */
bool
CookMesh( const COgreNextCookEnvironment& environment, const CAssetScene& scene, UInt32 mesh, const TNodes& nodes, const CORE::CString& path, CConversionReport& report, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    CORE::CString::StringVector materials;
    for ( size_t m=0; m<scene.materials.size(); ++m )
        materials.push_back( "pack/" + scene.materials[ m ].name );
    const CMaterialPlanTable plans( scene, report );
    CMeshCooker cooker( environment, scene, plans, report );
    if ( !cooker.Build( mesh, "rig/Prop.mesh", materials, "pack/default", PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), nodes ) || cooker.GetMesh() || !cooker.GetV1Mesh() )
        return false;
    names = cooker.GetMorphTargetNames();
    return cooker.Save( path );
}

/*-------------------------------------------------------------------------*/

/** Imports the mesh as an application does it; the caller takes the result out of the mesh manager */
Ogre::MeshPtr
ImportMesh( const COgreNextCookEnvironment& environment, const Ogre::v1::MeshPtr& mesh )
{GUCEF_TRACE;

    Ogre::MeshPtr imported = Ogre::MeshManager::getSingleton().createManual( mesh->getName() + ".v2", COgreNextCookEnvironment::ResourceGroupName.STL_String() );
    imported->_setVaoManager( environment.GetVaoManager() );
    imported->importV1( mesh.get(), false, false, false );
    return imported;
}

/*-------------------------------------------------------------------------*/

/** Whether the submesh has the pose (OgreNext throws for one it does not have) */
bool
HasPose( Ogre::SubMesh& subMesh, const char* name )
{GUCEF_TRACE;

    try
    {
        return subMesh.getPoseIndex( name ) < subMesh.getNumPoses();
    }
    catch ( const Ogre::Exception& )
    {
        return false;
    }
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestMorphMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Morph targets: a mesh with morph targets is a mesh file of the version that OgreNext imports, with a pose per target and submesh" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/mesh" );
        // a second submesh whose smile goes the other way and that does not blink
        CAssetSubMesh second( scene.meshes[ 1 ].subMeshes[ 0 ] );
        second.materialIndex = -1;
        for ( size_t i=0; i<second.morphTargets[ 0 ].positionDeltas.size(); ++i )
            second.morphTargets[ 0 ].positionDeltas[ i ] *= -1.0f;
        second.morphTargets[ 1 ].positionDeltas.assign( 12, 0.0f );
        scene.meshes[ 1 ].subMeshes.push_back( second );
        CConversionReport report;
        report.SelectAsset( "rig" );
        CORE::CString::StringVector names;
        ASSERT_TRUE( CookMesh( environment, scene, 1, TNodes( 1, 8 ), "work/mesh/Prop.mesh", report, names ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        ASSERT_TRUE( 2 == names.size() && "Smile" == names[ 0 ] && "Blink" == names[ 1 ] );

        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, "work/mesh/Prop.mesh", "rb" ) && bytes.GetDataSize() > 24 );
        // the newest of the v1 formats: OgreNext logs a problem for every mesh in an older one
        static const char version[] = "[MeshSerializer_v2.1 R0 LEGACYV1]";
        ASSERT_TRUE( 0 == memcmp( bytes.GetConstBufferPtr( 2 ), version, sizeof( version ) - 1 ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        Ogre::v1::MeshPtr read = ReadTestV1Mesh( environment, "work/mesh/Prop.mesh" );
        ASSERT_TRUE( read && 2 == read->getNumSubMeshes() && 3 == read->getPoseCount() );
        if ( read && 2 == read->getNumSubMeshes() && 3 == read->getPoseCount() )
        {
            // vertex 3 of the smile goes up by 0.3; what does not move is not in a pose
            const Ogre::v1::Pose* smile = read->getPose( (Ogre::ushort) 0 );
            ASSERT_TRUE( "Smile" == smile->getName() && 1 == smile->getTarget() && 3 == smile->getVertexOffsets().size() );
            ASSERT_TRUE( 1 == smile->getVertexOffsets().count( 3 ) && smile->getVertexOffsets().find( 3 )->second.positionEquals( Ogre::Vector3( 0.0f, 0.3f, 0.0f ), 1.0e-4f ) );
            // the bounds are those of the shape with its targets
            ASSERT_TRUE( read->getBounds().getMaximum().y >= 0.799f );

            Ogre::MeshPtr imported = ImportMesh( environment, read );
            ASSERT_TRUE( 2 == imported->getNumSubMeshes() );
            Ogre::SubMesh& first = *imported->getSubMesh( 0 );
            Ogre::SubMesh& other = *imported->getSubMesh( 1 );
            ASSERT_TRUE( 2 == first.getNumPoses() && HasPose( first, "Smile" ) && HasPose( first, "Blink" ) );
            ASSERT_TRUE( 1 == other.getNumPoses() && HasPose( other, "Smile" ) && !HasPose( other, "Blink" ) );
            ASSERT_TRUE( GUCEF_NULL != first.getPoseTexBuffer() && GUCEF_NULL != other.getPoseTexBuffer() );
            Ogre::MeshManager::getSingleton().remove( imported->getHandle() );
        }
        if ( read )
            Ogre::v1::MeshManager::getSingleton().remove( read->getHandle() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestManyTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Morph targets: a submesh with more targets than OgreNext blends keeps those that a clip moves, and the report names the others" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/mesh" );
        CAssetSubMesh& subMesh = scene.meshes[ 1 ].subMeshes[ 0 ];
        const CAssetMorphTarget smile( subMesh.morphTargets[ 0 ] );
        subMesh.morphTargets.clear();
        for ( UInt32 t=0; t<20; ++t )
        {
            subMesh.morphTargets.push_back( smile );
            subMesh.morphTargets.back().name = "Target" + CORE::UInt32ToString( t );
        }
        // the clip moves the last target only
        CAssetAnimationChannel& weights = scene.animations[ 2 ].channels[ 0 ];
        weights.values.assign( weights.times.size() * 20, 0.0f );
        weights.values[ 39 ] = 1.0f;
        CConversionReport report;
        report.SelectAsset( "rig" );
        CORE::CString::StringVector names;
        ASSERT_TRUE( CookMesh( environment, scene, 1, TNodes( 1, 8 ), "work/mesh/Many.mesh", report, names ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "left out are Target15, Target16, Target17, Target18" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        Ogre::v1::MeshPtr read = ReadTestV1Mesh( environment, "work/mesh/Many.mesh" );
        ASSERT_TRUE( read && 16 == read->getPoseCount() );
        if ( read && 16 == read->getPoseCount() )
            ASSERT_TRUE( "Target14" == read->getPose( (Ogre::ushort) 14 )->getName() && "Target19" == read->getPose( (Ogre::ushort) 15 )->getName() );
        if ( read )
            Ogre::v1::MeshManager::getSingleton().remove( read->getHandle() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMorphScene( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Morph targets: a cook writes the names, the weights at rest and the weight curves of the targets with the node, and lists the mesh as one to import" )
    try
    {
        WriteTestPicture( "work/morph/src/skin.png", 200, 150, 100, 255 );
        WriteTestPicture( "work/morph/src/normal.png", 128, 128, 255, 255 );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/morph/src" );
        CCookSettings settings;
        ASSERT_TRUE( WriteCookTestAsset( scene, "morph", "models/rig.fbx", settings ) );
        CConversionReport report;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "morph", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        const CORE::CString extrasPath = "work/morph/out/" + FindCookedFile( report, "work/morph/out", ".scene.gucef.json" );
        const CORE::CString meshName = FindCookedFile( report, "work/morph/out", "/PropMesh.mesh" );
        CORE::CDataNode document;
        ASSERT_TRUE( !meshName.IsNULLOrEmpty() && CCanonicalJson::Load( extrasPath, document ) );
        CORE::CString::StringVector meshes;
        document.GetValuesOfChildByName( "v1Meshes", meshes );
        ASSERT_TRUE( 1 == meshes.size() && meshName == meshes[ 0 ] );
        const CORE::CDataNode* morph = document.Find( "morph" );
        ASSERT_TRUE( GUCEF_NULL != morph );
        if ( GUCEF_NULL != morph )
        {
            CORE::CString::StringVector targets;
            morph->GetValuesOfChildByName( "targets", targets );
            ASSERT_TRUE( 2 == targets.size() && "Smile" == targets[ 0 ] && "Blink" == targets[ 1 ] );
            const CORE::CDataNode* animations = morph->FindChild( "animations" );
            ASSERT_TRUE( GUCEF_NULL != animations && 1 == animations->GetNrOfDirectChildNodes() );
            const CORE::CDataNode* clip = GUCEF_NULL != animations ? animations->GetFirstChild() : GUCEF_NULL;
            const CORE::CDataNode* keys = GUCEF_NULL != clip ? clip->FindChild( "keys" ) : GUCEF_NULL;
            ASSERT_TRUE( GUCEF_NULL != keys && 3 == keys->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != keys && 3 == keys->GetNrOfDirectChildNodes() )
            {
                ASSERT_TRUE( "Blink/Prop" == clip->GetAttributeValueOrChildValueByName( "name" ).AsString() );
                const CORE::CDataNode* middle = keys->GetFirstChild()->GetNext();
                ASSERT_TRUE( IsNearValue( middle->GetAttributeValueOrChildValueByName( "time" ).AsFloat32(), 0.5f ) );
                CORE::CString::StringVector values;
                middle->GetValuesOfChildByName( "weights", values );
                ASSERT_TRUE( 2 == values.size() && IsNearValue( CORE::StringToFloat( values[ 0 ] ), 1.0f ) && IsNearValue( CORE::StringToFloat( values[ 1 ] ), 0.25f ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextMorphTargetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.MorphTargets" );
    LoadCookTestPlugin( "assetcookerOGRENEXT", MorphPluginGroup );
    TestMorphMesh();
    TestManyTargets();
    TestMorphScene();
    UnloadCookTestPlugins( MorphPluginGroup );
}

/*-------------------------------------------------------------------------*/
