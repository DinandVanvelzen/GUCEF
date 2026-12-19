/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreRoot.h"
#include "OgreLogManager.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreSceneManager.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H
#include "pluginglueOGRENEXT_COgreNextThreadRegistrar.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTHREADREGISTRAR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#include "pluginglueOGRECOMMON_COgreVfsArchive.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H ? */

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H
#include "OgreNextCodec_GucefIMAGE_CGucefImageOgreNextCodec.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextThreads.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextRootSetup TRootSetup;
typedef PLUGINGLUE::OGRENEXT::COgreNextThreadRegistrar TRegistrar;

const CORE::CString ConcurrencyCodecName = "ogtconc";
const UInt32 ConcurrencyFileCount = 4;
const UInt32 ConcurrencyReaderCount = 3;
const UInt32 ConcurrencyReaderIterations = 150;
const UInt32 ConcurrencyMainIterations = 60;

/** The test codec expects this in front of its data */
const char TestMagic[ 4 ] = { 'O', 'G', 'T', 'C' };

/*-------------------------------------------------------------------------*/

/** The number of external threads of the task manager whose name says they are threads of OgreNext */
UInt32
CountOgreNextThreads( void )
{GUCEF_TRACE;

    CORE::CTaskManager::TThreadInfoMap infos;
    // false when a pool could not tell about one of its threads, the external threads are in the map in any case
    CORE::CCoreGlobal::Instance()->GetTaskManager().GetAllThreadInfo( infos );

    UInt32 count = 0;
    CORE::CTaskManager::TThreadInfoMap::const_iterator i = infos.begin();
    while ( i != infos.end() )
    {
        if ( (*i).second.GetIsExternal() && 0 == (*i).second.GetThreadName().HasSubstr( TRegistrar::ThreadNamePrefix ) )
            ++count;
        ++i;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** Waits until the number of threads of OgreNext in the task manager is what is wanted, false when it is not reached */
bool
WaitForOgreNextThreads( UInt32 wanted )
{GUCEF_TRACE;

    for ( UInt32 waited=0; waited<10000; waited+=5 )
    {
        if ( wanted == CountOgreNextThreads() )
            return true;
        MT::ThreadDelay( 5 );
    }
    return wanted == CountOgreNextThreads();
}

/*-------------------------------------------------------------------------*/

/** A codec in the image codec registry of gucefIMAGE that decodes every stream that starts with the magic into the same image */
class CConcurrencyImageCodec : public IMAGE::CIImageCodec
{
    public:

    CConcurrencyImageCodec( void ) : IMAGE::CIImageCodec() {}
    virtual ~CConcurrencyImageCodec() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Encode( const IMAGE::CImage& inputImage, CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput, CORE::CValueList& metaData ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Encode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Decode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_CODEC_CAPABILITY_DECODE; }
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return ConcurrencyCodecName; }
    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ImageCodec"; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CConcurrencyImageCodec(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRENEXT::TEST::CConcurrencyImageCodec";
        return classTypeName;
    }

    virtual bool Decode( CORE::CIOAccess& encodedInput, IMAGE::CImage& outputImage ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        char magic[ 4 ];
        if ( 4 != encodedInput.Read( magic, 1, 4 ) || 0 != memcmp( magic, TestMagic, 4 ) )
            return false;

        const UInt32 width = 8;
        const UInt32 height = 4;
        GUCEF::vector< UInt8 > data( (size_t) width * height * 4 );
        for ( size_t i=0; i<data.size(); ++i )
            data[ i ] = (UInt8) ( i * 7 + 1 );
        outputImage.Assign( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &data[ 0 ], width, height, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) ) );
        return true;
    }

    private:

    CConcurrencyImageCodec( const CConcurrencyImageCodec& src );
    CConcurrencyImageCodec& operator=( const CConcurrencyImageCodec& src );
};

typedef CORE::CTSharedPtr< CConcurrencyImageCodec, MT::CMutex > TConcurrencyImageCodecPtr;

/*-------------------------------------------------------------------------*/

/** The work of a streaming thread: open a file of the archive and decode it, as the texture streaming of OgreNext does. True when it worked */
bool
OpenAndDecode( PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive& archive, UInt32 index )
{GUCEF_TRACE;

    const Ogre::String name = Ogre::String( "tex" ) + CORE::UInt32ToString( index % ConcurrencyFileCount ).C_String() + ".ogt";
    if ( !archive.exists( name ) )
        return false;

    Ogre::DataStreamPtr stream = archive.open( name );
    if ( !stream )
        return false;

    PLUGINGLUE::OGRENEXT::CGucefImageOgreNextCodec codec( ConcurrencyCodecName.C_String() );
    Ogre::Codec::DecodeResult result = codec.decode( stream );
    return (bool) result.second;
}

/*-------------------------------------------------------------------------*/

/** A task of the task manager that opens and decodes files of the archive in a loop, on a thread of its own */
class CConcurrencyReaderTask : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    explicit CConcurrencyReaderTask( PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive& archive, UInt32 firstIndex )
        : CORE::CTaskConsumer()
        , m_archive( archive )
        , m_firstIndex( firstIndex )
        , m_iterations( 0 )
        , m_succeeded( 0 )
        , m_failed( 0 )
        , m_ended( false )
    {
    }

    virtual ~CConcurrencyReaderTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        try
        {
            if ( OpenAndDecode( m_archive, m_firstIndex + m_iterations ) )
                ++m_succeeded;
            else
                ++m_failed;
        }
        catch ( ... )
        {
            ++m_failed;
        }
        return ++m_iterations >= ConcurrencyReaderIterations;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
        m_ended.Store( true );
    }

    bool HasEnded( void ) const { return m_ended.Load(); }
    UInt32 GetSucceededCount( void ) const { return m_succeeded.Load(); }
    UInt32 GetFailedCount( void ) const { return m_failed.Load(); }

    private:

    PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive& m_archive;
    UInt32 m_firstIndex;
    MT::CTAtomic< UInt32 > m_iterations;
    MT::CTAtomic< UInt32 > m_succeeded;
    MT::CTAtomic< UInt32 > m_failed;
    MT::CTAtomic< bool > m_ended;
};

const CORE::CString CConcurrencyReaderTask::TaskType = "OgreNextTestConcurrencyReader";

typedef CORE::CTSharedPtr< CConcurrencyReaderTask, MT::CMutex > TConcurrencyReaderTaskPtr;

}

/*-------------------------------------------------------------------------*/

static void
TestRegistrarConfiguration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Thread registrar: registration is on by default and is switched by the section OgreNext of the configuration" )
        try
        {
            TRootSetup setup;
            ASSERT_TRUE( setup.GetRegisterThreads() );
            ASSERT_FALSE( setup.GetThreadRegistrar().IsInstalled() );
            ASSERT_TRUE( CORE::CString( "OgreNext:thread#2" ) == TRegistrar::GetThreadName( 2 ) );

            CORE::CDataNode off;
            CORE::CDataNode* section = off.AddChild( "OgreNext" );
            section->SetAttribute( "registerThreads", false );
            ASSERT_TRUE( setup.LoadConfig( off ) );
            ASSERT_FALSE( setup.GetRegisterThreads() );

            CORE::CDataNode saved;
            ASSERT_TRUE( setup.SaveConfig( saved ) );
            TRootSetup reloaded;
            ASSERT_TRUE( reloaded.LoadConfig( saved ) );
            ASSERT_FALSE( reloaded.GetRegisterThreads() );

            CORE::CDataNode empty;
            empty.AddChild( "OgreNext" );
            ASSERT_TRUE( reloaded.LoadConfig( empty ) );
            ASSERT_TRUE( reloaded.GetRegisterThreads() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestListenerOfAnotherOwner( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Thread registrar: a listener that someone else set is left in place, and a Root made by the setup takes the listener and gives it back" )
        try
        {
            {
                TRegistrar other;
                ASSERT_TRUE( other.Install() );

                TRootSetup setup;
                ASSERT_TRUE( setup.CreateRoot() );
                ASSERT_FALSE( setup.GetThreadRegistrar().IsInstalled() );
                ASSERT_TRUE( &other == Ogre::Threads::GetThreadListener() );
                setup.DestroyRoot();
                ASSERT_TRUE( &other == Ogre::Threads::GetThreadListener() );

                other.Uninstall();
                ASSERT_TRUE( GUCEF_NULL == Ogre::Threads::GetThreadListener() );
            }

            TRootSetup setup;
            ASSERT_TRUE( setup.CreateRoot() );
            ASSERT_TRUE( setup.IsRootOwned() );
            ASSERT_TRUE( setup.GetThreadRegistrar().IsInstalled() );
            ASSERT_TRUE( &setup.GetThreadRegistrar() == Ogre::Threads::GetThreadListener() );
            setup.DestroyRoot();
            ASSERT_FALSE( setup.GetThreadRegistrar().IsInstalled() );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Threads::GetThreadListener() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const CORE::CString ThreadPluginGroup = "ogrenextthreadtests";

/** Loads the support library with the NULL render system, as the bootstrap configuration of an application does */
bool
LoadSystems( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", ThreadPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

void
UnloadSystems( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ThreadPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( ThreadPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

}

/*-------------------------------------------------------------------------*/

static void
TestSceneManagerWorkers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Thread registrar: the workers of a scene manager are OgreNext: threads of the task manager until it is destroyed, and the switch keeps later threads out" )
        try
        {
            ASSERT_TRUE( 0 == CountOgreNextThreads() );
            ASSERT_TRUE( LoadSystems() );
            TRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
            ASSERT_TRUE( setup.IsRootOwned() );
            ASSERT_TRUE( setup.GetRegisterThreads() );
            ASSERT_TRUE( setup.GetThreadRegistrar().IsInstalled() );
            ASSERT_TRUE( setup.InitialiseRoot( "Null" ) );
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root );
            if ( GUCEF_NULL == root )
                throw std::exception();

            // a scene manager draws on the internal resource group and the HLMS, which exist with the first window
            ASSERT_TRUE( GUCEF_NULL != root->createRenderWindow( "ThreadTestWindow", 64, 64, false ) );
            ASSERT_TRUE( setup.RegisterHlms() );

            // the texture streaming thread of the Root exists since the first window: it is registered too
            ASSERT_TRUE( WaitForOgreNextThreads( 1 ) );
            const UInt32 streaming = CountOgreNextThreads();

            // two workers: two more threads that are registered while the scene manager lives
            const UInt32 totalBefore = setup.GetThreadRegistrar().GetTotalThreadCount();
            Ogre::SceneManager* manager = root->createSceneManager( Ogre::ST_GENERIC, 2, "ThreadRegistrarTest" );
            ASSERT_TRUE( GUCEF_NULL != manager );
            ASSERT_TRUE( WaitForOgreNextThreads( streaming + 2 ) );
            ASSERT_TRUE( streaming + 2 == setup.GetThreadRegistrar().GetActiveThreadCount() );
            if ( GUCEF_NULL != manager )
                root->destroySceneManager( manager );
            ASSERT_TRUE( WaitForOgreNextThreads( streaming ) );
            ASSERT_TRUE( streaming == setup.GetThreadRegistrar().GetActiveThreadCount() );
            ASSERT_TRUE( totalBefore + 2 == setup.GetThreadRegistrar().GetTotalThreadCount() );

            // switched off, the threads that start afterwards are not registered
            setup.SetRegisterThreads( false );
            ASSERT_FALSE( setup.GetThreadRegistrar().IsInstalled() );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Threads::GetThreadListener() );
            manager = root->createSceneManager( Ogre::ST_GENERIC, 1, "ThreadRegistrarOffTest" );
            ASSERT_TRUE( GUCEF_NULL != manager );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( streaming == CountOgreNextThreads() );
            if ( GUCEF_NULL != manager )
                root->destroySceneManager( manager );

            // and on again
            setup.SetRegisterThreads( true );
            ASSERT_TRUE( setup.GetThreadRegistrar().IsInstalled() );
            manager = root->createSceneManager( Ogre::ST_GENERIC, 1, "ThreadRegistrarOnAgainTest" );
            ASSERT_TRUE( GUCEF_NULL != manager );
            ASSERT_TRUE( WaitForOgreNextThreads( streaming + 1 ) );
            if ( GUCEF_NULL != manager )
                root->destroySceneManager( manager );
            ASSERT_TRUE( WaitForOgreNextThreads( streaming ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        UnloadSystems();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Threads::GetThreadListener() );
        ASSERT_TRUE( 0 == CountOgreNextThreads() );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestConcurrentArchiveAndCodec( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Streaming threads: opening archive files and decoding them while the main thread mounts, unmounts and decodes" )
        try
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CORE::CString assetsDir = MakeCleanTestDir( "threads_assets" );
            const CORE::CString otherDir = MakeCleanTestDir( "threads_other" );
            bool filesOk = true;
            for ( UInt32 i=0; i<ConcurrencyFileCount; ++i )
            {
                CORE::CString content( TestMagic, 4 );
                content += "padding of the test file";
                filesOk = WriteTestFile( assetsDir + "/tex" + CORE::UInt32ToString( i ) + ".ogt", content ) && filesOk;
            }
            filesOk = WriteTestFile( otherDir + "/marker.txt", "marker" ) && filesOk;
            ASSERT_TRUE( filesOk );
            ASSERT_TRUE( vfs.AddRoot( assetsDir, "ogn_thread_assets", false, false, "/ogn_thread_assets" ) );

            IMAGE::CImageCodecRegistry& registry = IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry();
            TConcurrencyImageCodecPtr codec( GUCEF_NEW CConcurrencyImageCodec() );
            ASSERT_TRUE( registry.TryRegister( ConcurrencyCodecName, codec ) );

            {
                PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive archive( "/ogn_thread_assets", "GucefVFS", vfs );
                archive.load();
                ASSERT_TRUE( OpenAndDecode( archive, 0 ) );

                CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "OgreNextTestConcurrency" );
                ASSERT_FALSE( pool.IsNULL() );

                TConcurrencyReaderTaskPtr readers[ ConcurrencyReaderCount ];
                for ( UInt32 r=0; r<ConcurrencyReaderCount && !pool.IsNULL(); ++r )
                {
                    readers[ r ] = TConcurrencyReaderTaskPtr( GUCEF_NEW CConcurrencyReaderTask( archive, r ) );
                    ASSERT_FALSE( pool->StartTaskWithConsumer( readers[ r ] ).HasNoFuture() );
                }

                // the main thread changes the mounts, which invalidate the listing of the archive, and works on the archive itself
                UInt32 mainFailed = 0;
                for ( UInt32 i=0; i<ConcurrencyMainIterations; ++i )
                {
                    if ( !vfs.AddRoot( otherDir, "ogn_thread_other", true, false, "/ogn_thread_other" ) )
                        ++mainFailed;
                    if ( !OpenAndDecode( archive, i ) )
                        ++mainFailed;
                    Ogre::StringVectorPtr found = archive.find( "*.ogt" );
                    if ( !found || ConcurrencyFileCount != found->size() )
                        ++mainFailed;
                    vfs.UnmountArchiveByName( "ogn_thread_other" );
                    archive.InvalidateListing();
                    if ( !OpenAndDecode( archive, i + 1 ) )
                        ++mainFailed;
                }
                ASSERT_TRUE( 0 == mainFailed );

                for ( UInt32 r=0; r<ConcurrencyReaderCount; ++r )
                {
                    if ( readers[ r ].IsNULL() )
                        continue;
                    for ( UInt32 waited=0; waited<60000 && !readers[ r ]->HasEnded(); waited+=5 )
                        MT::ThreadDelay( 5 );
                    ASSERT_TRUE( readers[ r ]->HasEnded() );
                    ASSERT_TRUE( 0 == readers[ r ]->GetFailedCount() );
                    ASSERT_TRUE( ConcurrencyReaderIterations == readers[ r ]->GetSucceededCount() );
                }

                archive.unload();
            }

            registry.Unregister( ConcurrencyCodecName );
            vfs.UnmountArchiveByName( "ogn_thread_other" );
            vfs.UnmountArchiveByName( "ogn_thread_assets" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** Counts the messages about pictures that cannot be loaded, which the streaming thread logs */
class CFailedLoadCounter : public Ogre::LogListener
{
    public:

    CFailedLoadCounter( void )
        : Ogre::LogListener()
        , m_count( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CFailedLoadCounter()
    {GUCEF_TRACE;
    }

    virtual void messageLogged( const Ogre::String& message, Ogre::LogMessageLevel lml, bool maskDebug, const Ogre::String& logName, bool& skipThisMessage ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( Ogre::String::npos != message.find( "OGRE EXCEPTION" ) )
            ++m_count;
    }

    UInt32 GetCount( void ) const { return m_count.Load(); }

    private:

    MT::CTAtomic< UInt32 > m_count;
};

/** Keeps the exceptions that the listeners of a texture get */
class CFailedLoadListener : public Ogre::TextureGpuListener
{
    public:

    CFailedLoadListener( void )
        : Ogre::TextureGpuListener()
        , m_count( 0 )
        , m_message()
    {GUCEF_TRACE;
    }

    virtual ~CFailedLoadListener()
    {GUCEF_TRACE;
    }

    virtual void notifyTextureChanged( Ogre::TextureGpu* texture, Reason reason, void* extraData ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( Ogre::TextureGpuListener::ExceptionThrown != reason || GUCEF_NULL == extraData )
            return;
        ++m_count;
        m_message = static_cast< Ogre::Exception* >( extraData )->getDescription();
    }

    UInt32 GetCount( void ) const { return m_count; }

    const Ogre::String& GetMessage( void ) const { return m_message; }

    private:

    UInt32 m_count;
    Ogre::String m_message;
};

const UInt32 FailingTextureCount = 32;
const UInt32 QueuedFailureCount = 4;
const CORE::CString FailingTextureGroup = "OgreNextFailingTextures";
const char* const FailingTextureMount = "/ogn_failing_textures";

}

/*-------------------------------------------------------------------------*/

static void
TestFailedTextureLoads( bool handled )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( handled ? "Streaming threads: the listener of every texture whose picture cannot be loaded gets its exception, and the Root ends" :
                                     "Streaming threads: a Root ends with the messages about pictures that cannot be loaded still queued for the main thread" )
        CFailedLoadCounter counter;
        CFailedLoadListener listener;
        try
        {
            const CORE::CString dir = MakeCleanTestDir( "failingtextures" );
            for ( UInt32 i=0; i<FailingTextureCount; ++i )
                ASSERT_TRUE( WriteTestFile( CORE::CombinePath( dir, "broken" + CORE::UInt32ToString( i ) + ".png" ), "this is no picture" ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( dir, "ogn_failing_textures", false, false, FailingTextureMount ) );

            ASSERT_TRUE( LoadSystems() );
            TRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
            ASSERT_TRUE( setup.InitialiseRoot( "Null" ) );
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root );
            if ( GUCEF_NULL == root )
                throw std::exception();
            ASSERT_TRUE( GUCEF_NULL != root->createRenderWindow( "FailingTexturesWindow", 64, 64, false ) );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( FailingTextureMount, "GucefVFS", FailingTextureGroup.STL_String() );
            Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup( FailingTextureGroup.STL_String(), false );

            Ogre::LogManager::getSingleton().getDefaultLog()->addListener( &counter );
            Ogre::TextureGpuManager* textures = root->getRenderSystem()->getTextureGpuManager();
            for ( UInt32 i=0; i<FailingTextureCount; ++i )
            {
                Ogre::TextureGpu* texture = textures->createTexture( ( "broken" + CORE::UInt32ToString( i ) + ".png" ).STL_String()  ,
                                                                     Ogre::GpuPageOutStrategy::Discard                             ,
                                                                     0                                                             ,
                                                                     Ogre::TextureTypes::Type2D                                    ,
                                                                     FailingTextureGroup.STL_String()                              );
                if ( handled )
                    texture->addListener( &listener );
                texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
            }

            if ( handled )
            {
                textures->waitForStreamingCompletion();
                ASSERT_TRUE( FailingTextureCount == listener.GetCount() );
                ASSERT_FALSE( listener.GetMessage().empty() );
                for ( UInt32 i=0; i<FailingTextureCount; ++i )
                    textures->findTextureNoThrow( ( "broken" + CORE::UInt32ToString( i ) + ".png" ).STL_String() )->removeListener( &listener );
            }
            else
            {
                // hands requests to the streaming thread; without another update what it queues stays queued, and it stops when it has queued enough
                textures->_update( true );
                for ( UInt32 waited=0; waited<10000 && counter.GetCount() < QueuedFailureCount; waited+=5 )
                    MT::ThreadDelay( 5 );
                ASSERT_TRUE( counter.GetCount() >= QueuedFailureCount );
            }
            Ogre::LogManager::getSingleton().getDefaultLog()->removeListener( &counter );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        UnloadSystems();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( "ogn_failing_textures" );
        RemoveTestWorkDir();
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformThreadTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Threads" );

    TestRegistrarConfiguration();
    TestListenerOfAnotherOwner();
    TestSceneManagerWorkers();
    TestConcurrentArchiveAndCodec();
    TestFailedTextureLoads( false );
    TestFailedTextureLoads( true );
}

/*-------------------------------------------------------------------------*/
