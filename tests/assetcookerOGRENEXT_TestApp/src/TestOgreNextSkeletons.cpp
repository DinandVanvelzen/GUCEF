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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "Animation/OgreSkeletonAnimManager.h"
#include "Animation/OgreSkeletonAnimation.h"
#include "Animation/OgreSkeletonAnimationDef.h"
#include "Animation/OgreSkeletonDef.h"
#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreSkeletonManager.h"
#include "Animation/OgreBone.h"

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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CIOAccessToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextSkeletons.h"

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

typedef PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr TSkeletonPtr;

/*-------------------------------------------------------------------------*/

/** Reads a skeleton file of the VFS into a new skeleton; the line lock is held by the caller. Null when there is no file */
TSkeletonPtr
ReadSkeleton( const CORE::CString& vfsPath, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return TSkeletonPtr();
    TSkeletonPtr skeleton = std::static_pointer_cast< PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Skeleton >(
        PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonManager::getSingleton().create( name.STL_String(), COgreNextCookEnvironment::ResourceGroupName.STL_String(), true ) );
    CORE::CDynamicBufferAccess access( bytes );
    access.Setpos( 0 );
    Ogre::DataStreamPtr stream( OGRE_NEW PLUGINGLUE::OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, name, true ) );
    PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonSerializer serializer;
    serializer.importSkeleton( stream, skeleton.get() );
    return skeleton;
}

/*-------------------------------------------------------------------------*/

/** The position and rotation of a bone relative to its parent at a time of a clip, as the animation of OgreNext gives them */
class CSampledPose
{
    public:

    CSampledPose( const Ogre::SkeletonDef* definition, const char* clip, Ogre::Real time )
        : m_manager()
        , m_instance( m_manager.createSkeletonInstance( definition, 1 ) )
    {GUCEF_TRACE;

        Ogre::SkeletonAnimation* animation = m_instance->getAnimation( clip );
        animation->setEnabled( true );
        animation->setLoop( false );
        animation->setTime( time );
        m_instance->update();
    }

    ~CSampledPose()
    {GUCEF_TRACE;

        m_manager.destroySkeletonInstance( m_instance );
    }

    Ogre::Bone* GetBone( const char* name )
    {GUCEF_TRACE;

        return m_instance->getBone( Ogre::IdString( name ) );
    }

    private:

    CSampledPose( const CSampledPose& src );              /**< not implemented */
    CSampledPose& operator=( const CSampledPose& src );   /**< not implemented */

    private:

    Ogre::SkeletonAnimManager m_manager;
    Ogre::SkeletonInstance* m_instance;
};

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestSkeletonFile( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skeleton: the file has the bones, the binding pose and the clips of the skin, and OgreNext plays them" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/skeleton" );
        CConversionReport report;
        report.SelectAsset( "rig" );
        {
            CSkeletonCooker cooker( scene, report );
            ASSERT_TRUE( cooker.Build( 0, "rig/Rig.skeleton" ) );
            ASSERT_TRUE( cooker.Save( "work/skeleton/Rig.skeleton" ) );
            ASSERT_FALSE( cooker.Build( 1, "rig/None.skeleton" ) );
            ASSERT_TRUE( !cooker.GetSkeleton() && !cooker.Save( "work/skeleton/None.skeleton" ) );
        }
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        TSkeletonPtr read = ReadSkeleton( "work/skeleton/Rig.skeleton", "rig/read" );
        ASSERT_TRUE( (bool) read );
        if ( read )
        {
            Ogre::SkeletonDefPtr definition = Ogre::SkeletonManager::getSingleton().getSkeletonDef( read.get() );
            ASSERT_TRUE( 6 == definition->getBones().size() );
            ASSERT_TRUE( "Hip" == definition->getBones()[ 0 ].name && "Tail" == definition->getBones()[ 5 ].name && 1 == definition->getBones()[ 3 ].parent );
            ASSERT_TRUE( 2 == definition->getAnimationDefs().size() );
            {
                CSampledPose pose( definition.get(), "Walk", 0.5f );
                ASSERT_TRUE( pose.GetBone( "Hip" )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 1.2f, 0.3f ), 1.0e-3f ) );
                const Ogre::Vector3 scale = pose.GetBone( "Head" )->getScale();
                ASSERT_TRUE( scale.positionEquals( Ogre::Vector3( 1.25f, 1.25f, 1.25f ), 1.0e-2f ) );
            }
            {
                CSampledPose pose( definition.get(), "Walk", 1.0f );
                ASSERT_TRUE( pose.GetBone( "Spine" )->getOrientation().equals( Ogre::Quaternion( 0.92387953f, 0.0f, 0.38268343f, 0.0f ), Ogre::Radian( 1.0e-2f ) ) );
                ASSERT_TRUE( pose.GetBone( "ArmL" )->getPosition().positionEquals( Ogre::Vector3( 0.5f, 0.0f, 0.0f ), 1.0e-4f ) );
            }
            {
                CSampledPose pose( definition.get(), "Wave", 0.75f );
                ASSERT_TRUE( pose.GetBone( "ArmL" )->getOrientation().equals( Ogre::Quaternion( Ogre::Degree( 45.0f ), Ogre::Vector3::UNIT_Z ), Ogre::Radian( 1.0e-2f ) ) );
            }
            CSkeletonCooker::ForgetDefinition( read );
        }
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDefinitionCache( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skeleton: the definition of a skeleton is not used for another of the same name, and who holds it keeps it" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CConversionReport report;
        report.SelectAsset( "rig" );
        CAssetScene six;
        BuildCharacterScene( six, "work/skeleton" );
        CAssetScene ten;
        BuildManyBonesScene( ten, 10 );

        Ogre::SkeletonDefPtr held;
        {
            CSkeletonCooker cooker( six, report );
            ASSERT_TRUE( cooker.Build( 0, "same.skeleton" ) );
            held = Ogre::SkeletonManager::getSingleton().getSkeletonDef( cooker.GetSkeleton().get() );
            CSkeletonCooker::ForgetDefinition( cooker.GetSkeleton() );
        }
        {
            CSkeletonCooker cooker( ten, report );
            ASSERT_TRUE( cooker.Build( 0, "same.skeleton" ) );
            Ogre::SkeletonDefPtr definition = Ogre::SkeletonManager::getSingleton().getSkeletonDef( cooker.GetSkeleton().get() );
            ASSERT_TRUE( 10 == definition->getBones().size() );
            CSkeletonCooker::ForgetDefinition( cooker.GetSkeleton() );
        }
        ASSERT_TRUE( 6 == held->getBones().size() );
        CSkeletonCooker::ForgetDefinition( TSkeletonPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkeletonOfBothLines( void )
{GUCEF_TRACE;

    static const char* const CookerGroup = "assetcookerOGRENEXT_TestApp_OtherLine";
    GUCEF_TESTFW_TESTCASE( "Skeleton: the file is that of the cooker of Ogre 1.x for the same intermediate" )
    try
    {
        // the intermediate, cooked by the other cooker
        CAssetScene source;
        BuildCharacterScene( source, "work/lines/inter" );
        ASSERT_TRUE( WriteTestPicture( "work/lines/inter/skin.png", 200, 150, 100, 255 ) && WriteTestPicture( "work/lines/inter/normal.png", 128, 128, 255, 255 ) );
        source.name = "rig";
        CConversionReport report;
        report.SelectAsset( "rig" );
        TAssetExporterPtr exporter;
        ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) );
        ASSERT_TRUE( !exporter.IsNULL() && exporter->Export( source, "work/lines/inter", report ) );
        exporter.Unlink();
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRE", CookerGroup ) );
        TAssetCookerPtr otherCooker;
        ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetCooker( "ogre", otherCooker ) );
        if ( !otherCooker.IsNULL() )
        {
            CCookSettings settings;
            settings.target = "ogre";
            settings.packId = "pack";
            settings.sourceRoot = "work/lines/src";
            CCookSettings::SAsset asset;
            asset.assetPath = "rig";
            asset.files.push_back( "work/lines/inter/rig.gltf" );
            settings.assets.push_back( asset );
            ASSERT_TRUE( otherCooker->Cook( "work/lines/inter", "work/lines/out", settings, report ) );
        }
        otherCooker.Unlink();

        // the same intermediate as this cooker reads it
        CAssetPackManifest manifest;
        manifest.id = "pack";
        manifest.source = "/work/lines/inter";
        manifest.intermediate = manifest.source;
        CAssetPackContext context;
        ASSERT_TRUE( context.Open( manifest ) );
        TAssetImporterPtr importer;
        ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "gltf", importer ) );
        CAssetScene scene;
        ASSERT_TRUE( !importer.IsNULL() && importer->Import( "work/lines/inter/rig.gltf", context, scene, report ) );
        importer.Unlink();

        CORE::CString otherFile;
        const CConversionReportEntry* entry = report.FindEntry( "rig" );
        ASSERT_TRUE( GUCEF_NULL != entry );
        for ( size_t f=0; GUCEF_NULL != entry && f<entry->files.size(); ++f )
            if ( "skeleton" == CVfsPaths::ExtensionOf( entry->files[ f ].path ) )
                otherFile = entry->files[ f ].path;
        ASSERT_FALSE( otherFile.IsNULLOrEmpty() );

        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CSkeletonCooker cooker( scene, report );
        ASSERT_TRUE( cooker.Build( 0, "rig.skeleton" ) && cooker.Save( "work/lines/next.skeleton" ) );
        CORE::CDynamicBuffer own;
        CORE::CDynamicBuffer other;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.LoadFile( own, "work/lines/next.skeleton", "rb" ) && vfs.LoadFile( other, otherFile, "rb" ) );
        ASSERT_TRUE( own.GetDataSize() > 100 && own.GetDataSize() == other.GetDataSize() );
        ASSERT_TRUE( own.GetDataSize() == other.GetDataSize() && 0 == memcmp( own.GetConstBufferPtr(), other.GetConstBufferPtr(), own.GetDataSize() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( CookerGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( CookerGroup );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextSkeletonTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Skeletons" );
    TestSkeletonFile();
    TestDefinitionCache();
    TestSkeletonOfBothLines();
}

/*-------------------------------------------------------------------------*/
