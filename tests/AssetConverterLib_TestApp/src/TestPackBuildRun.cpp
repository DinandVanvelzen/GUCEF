/*
 *  AssetConverterLib_TestApp: Tests of the run of a pack build from the sources to a verified pack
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

#include <string.h>

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <signal.h>
#include <sys/resource.h>
#endif

#include "TestPackBuildRun.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

static const char* const RigPluginGroup = "PackBuildRigTests";
static const char* const ExampleMount = "packexample";

const CORE::CString CPackBuildRig::LowVariant = "desktop/legacy";
const CORE::CString CPackBuildRig::HighVariant = "desktop/modern";

/*-------------------------------------------------------------------------*/

static VFS::CVFS&
GetVfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FindExampleFolder( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CORE::CString path = CORE::CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example" );
        if ( CORE::DirExists( path ) )
            return path;
        dir = CORE::RelativePath( CORE::CombinePath( dir, ".." ) );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CPackBuildRig::CPackBuildRig( void )
    : folder()
    , project()
    , profiles()
    , resolver()
    , cache()
    , plan()
    , records()
    , problems()
    , keys( GUCEF_NULL )
    , observer( GUCEF_NULL )
    , items()
    , locked( false )
    , release( false )
    , maxThreads( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildRig::~CPackBuildRig()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::LoadPlugins( void )
{GUCEF_TRACE;

    const CORE::CString example = FindExampleFolder();
    if ( example.IsNULLOrEmpty() || !GetVfs().MountArchive( ExampleMount, example, VFS::CVFS::FileSystemArchiveTypeName, ExampleMount, false, false, example ) )
        return false;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[] = { "codecspluginZSTD", "codecspluginMONOCYPHER", "vfspluginGUPPACK", "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "audiocodecpluginOGG", "audiocodecpluginFLAC", "fontpluginFREETYPE" };
    for ( size_t i=0; i<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        if ( !pluginControl.AddPluginFromDir( path + "_d", RigPluginGroup, true ) && !pluginControl.AddPluginFromDir( path, RigPluginGroup, true ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildRig::UnloadPlugins( void )
{GUCEF_TRACE;

    // what a failed case left mounted goes before the plugin that reads it
    Unmount( "runpack" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( RigPluginGroup );
    GetVfs().UnmountArchiveByName( ExampleMount );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::SetUp( const CORE::CString& name )
{GUCEF_TRACE;

    folder = "work/" + name;
    MakeWorkFolder( name );
    VFS::CVFS::TStringVector files;
    GetVfs().GetFileList( files, CORE::CString( ExampleMount ) + "/articles", true, true, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CString relative;
        CORE::CDynamicBuffer bytes( true );
        if ( !CVfsPaths::MakeRelative( ExampleMount, CVfsPaths::Normalize( files[ f ] ), relative ) || !GetVfs().LoadFile( bytes, files[ f ] ) )
            return false;
        GetVfs().CreateDir( CVfsPaths::FolderOf( folder + "/" + relative ) );
        if ( !GetVfs().StoreAsFile( folder + "/" + relative, bytes, 0, true ) )
            return false;
    }
    if ( !WriteWorkFile( name + "/articles/models/box.stub", MakeStubSource( "box", "box.png" ) ) || !WriteTestPng( folder + "/articles/models/box.png", 8, 8, 200, 100, 50, 255 ) )
        return false;

    CORE::CString revision;
    TPackProjectProblemVector found;
    if ( !CPackProjectStorage::Load( CORE::CString( ExampleMount ) + "/example.packproject.json", project, revision, found ) ||
         2 != profiles.LoadFolder( CORE::CString( ExampleMount ) + "/profiles", found ) )
        return false;
    const CPlatformProfile* low = profiles.Find( "example-desktop-low-2026" );
    if ( GUCEF_NULL == low )
        return false;
    CPlatformProfile withFlac( *low );
    CORE::CDataNode added;
    if ( !CCanonicalJson::Parse( "{\"runtimeCodecs\":[\"png\",\"dds\",\"ogg\",\"flac\",\"zstd\"]}", added ) )
        return false;
    withFlac.GetFacts().DelChild( "runtimeCodecs" );
    withFlac.GetFacts().AddChild( *added.FindChild( "runtimeCodecs" ) );
    profiles.Register( withFlac );
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        if ( "cube" != project.GetItems()[ i ].GetId() )
            continue;
        project.GetItems().erase( project.GetItems().begin() + i );
        break;
    }
    CORE::CDataNode music;
    for ( size_t v=0; v<project.GetTargets()[ 0 ].GetVariants().size(); ++v )
    {
        CPackProjectVariant& variant = project.GetTargets()[ 0 ].GetVariants()[ v ];
        const bool isLow = "legacy" == variant.GetId();
        if ( !CCanonicalJson::Parse( isLow ? "{\"engine\":\"stubcook\",\"audio\":{\"music\":{\"format\":\"flac\"}}}" : "{\"engine\":\"stubcook\"}", music ) )
            return false;
        variant.SetOverrides( music );
        music = CORE::CDataNode();
    }
    CPackProjectMount mount;
    mount.SetName( "articles" );
    mount.SetKind( PACKMOUNTKIND_FOLDER );
    resolver.AddRoot( mount, folder + "/articles" );
    return OpenEmptyCache() && GUCEF_NULL != AddItem( "box", "model", "models/box.stub", "models/box.mesh", CPackProjectPlacement::FormatAuto );
}

/*-------------------------------------------------------------------------*/

CPackProjectItem*
CPackBuildRig::FindItem( const CORE::CString& id )
{GUCEF_TRACE;

    for ( size_t i=0; i<project.GetItems().size(); ++i )
        if ( project.GetItems()[ i ].GetId() == id )
            return &project.GetItems()[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CPackProjectItem*
CPackBuildRig::AddItem( const CORE::CString& id, const CORE::CString& type, const CORE::CString& article, const CORE::CString& packPath, const CORE::CString& format )
{GUCEF_TRACE;

    CPackProjectItem item;
    item.SetId( id );
    item.SetType( type );
    CORE::CString reason;
    if ( !resolver.Trace( "articles", article, false, item.GetLink(), reason ) )
        return GUCEF_NULL;
    CPackProjectPlacement placement;
    placement.SetPackId( "base" );
    placement.SetPath( packPath );
    placement.SetFormat( format );
    item.GetPlacements().push_back( placement );
    project.GetItems().push_back( item );
    return &project.GetItems().back();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::OpenEmptyCache( void )
{GUCEF_TRACE;

    GetVfs().DeleteDir( folder + "/cache", true );
    return cache.Open( folder + "/cache", 0 );
}

/*-------------------------------------------------------------------------*/

static void
LogProblems( const char* what, const TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    for ( size_t p=0; p<problems.size(); ++p )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRig: " << what << " " << PackProblemSeverityToString( problems[ p ].GetSeverity() ) << " " << problems[ p ].GetCode() << " " << problems[ p ].GetItemId() << " " << problems[ p ].GetVariant() << ": " << problems[ p ].GetText() );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::Plan( const CORE::CString& variant )
{GUCEF_TRACE;

    CPackBuildPlanRequest request;
    request.SetProject( &project );
    request.SetProfiles( &profiles );
    request.SetResolver( &resolver );
    request.SetCache( &cache );
    request.SetItems( items );
    request.SetIsLocked( locked );
    request.SetIsRelease( release );
    if ( !variant.IsNULLOrEmpty() )
        request.GetVariants().push_back( variant );
    problems.clear();
    CPackBuildPlanner planner;
    const bool planned = planner.Plan( request, plan );
    LogProblems( "plan", plan.GetProblems() );
    return planned;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::Run( const CORE::CString& output )
{GUCEF_TRACE;

    records.clear();
    problems.clear();
    CPackBuildRunRequest request;
    request.SetProject( &project );
    request.SetPlan( &plan );
    request.SetProfiles( &profiles );
    request.SetResolver( &resolver );
    request.SetCache( &cache );
    request.SetKeySource( keys );
    request.SetObserver( observer );
    request.GetOptions().SetOutputVfsFolder( folder + "/" + output );
    request.GetOptions().SetWritesRecord( true );
    request.GetOptions().SetMaxThreads( maxThreads );
    CPackBuildRun build;
    const bool built = build.Run( request, records, problems );
    LogProblems( "run", problems );
    return built;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::Build( const CORE::CString& output, const CORE::CString& variant )
{GUCEF_TRACE;

    return Plan( variant ) && Run( output );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::Verify( const CORE::CString& recordPath )
{GUCEF_TRACE;

    problems.clear();
    CPackBuildRunRequest request;
    request.SetProject( &project );
    request.SetPlan( &plan );
    request.SetProfiles( &profiles );
    request.SetResolver( &resolver );
    request.SetCache( &cache );
    request.SetKeySource( keys );
    CPackBuildRun build;
    const bool verified = build.Verify( request, recordPath, problems );
    LogProblems( "verify", problems );
    return verified;
}

/*-------------------------------------------------------------------------*/

const CPackBuildStep*
CPackBuildRig::FindStep( const CORE::CString& itemId, const CORE::CString& operation, const CORE::CString& variant ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
    {
        const CPackBuildStep& step = plan.GetSteps()[ s ];
        if ( step.GetItemId() != itemId || step.GetOperation() != operation )
            continue;
        for ( size_t v=0; v<step.GetVariants().size(); ++v )
            if ( step.GetVariants()[ v ] == variant )
                return &step;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CPackBuildPlanEntry*
CPackBuildRig::FindEntry( const CORE::CString& packPath, const CORE::CString& variant ) const
{GUCEF_TRACE;

    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
        for ( size_t e=0; plan.GetOutputs()[ o ].GetVariant() == variant && e<plan.GetOutputs()[ o ].GetEntries().size(); ++e )
            if ( plan.GetOutputs()[ o ].GetEntries()[ e ].GetPackPath() == packPath )
                return &plan.GetOutputs()[ o ].GetEntries()[ e ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildRig::CountToRun( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        if ( PACKBUILDSTEPSTATE_EXISTS != plan.GetSteps()[ s ].GetState() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::HasProblem( const CORE::CString& code, const CORE::CString& words ) const
{GUCEF_TRACE;

    for ( UInt32 l=0; l<2; ++l )
    {
        const TPackProjectProblemVector& list = 0 == l ? plan.GetProblems() : problems;
        for ( size_t p=0; p<list.size(); ++p )
            if ( list[ p ].GetCode() == code && ( words.IsNULLOrEmpty() || list[ p ].GetText().HasSubstr( words, true ) >= 0 ) )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildRig::PackPath( const CORE::CString& output, const CORE::CString& variant ) const
{GUCEF_TRACE;

    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
        if ( plan.GetOutputs()[ o ].GetVariant() == variant )
            return folder + "/" + output + "/" + plan.GetOutputs()[ o ].GetFileName();
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRig::Mount( const CORE::CString& packPath, const CORE::CString& mountPath )
{GUCEF_TRACE;

    CPackBuildMountDescription description;
    if ( !description.Load( packPath + ".mount.json" ) )
        return false;
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( mountPath );
    settings.SetMountPath( mountPath );
    settings.SetArchivePath( CVfsPaths::Join( CVfsPaths::FolderOf( packPath ), description.GetFileName() ) );
    settings.SetWriteableRequested( false );
    settings.SetAutoMountSubArchives( false );
    if ( GetVfs().DirExists( settings.GetArchivePath() ) )
        settings.SetActualArchivePath( WorkDiskPath( settings.GetArchivePath().CutChars( 5, true ) ) );
    description.ApplyTo( settings );
    return GetVfs().MountArchive( settings );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildRig::Unmount( const CORE::CString& mountPath )
{GUCEF_TRACE;

    GetVfs().UnmountArchiveByName( mountPath );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildRig::ReadFolder( const CORE::CString& vfsFolder, CORE::CDataNode& files )
{GUCEF_TRACE;

    files = CORE::CDataNode( "files", GUCEF_DATATYPE_OBJECT );
    VFS::CVFS::TStringVector paths;
    GetVfs().GetFileList( paths, vfsFolder, true, true, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
    for ( size_t p=0; p<paths.size(); ++p )
        files.SetAttribute( paths[ p ], CContentHash::HashFile( paths[ p ] ) );
}

/*-------------------------------------------------------------------------*/

/** Follows a build and asks to stop when a step of an operation ran, or when the outputs are made */
class CRunObserver : public CIPackBuildObserver
{
    public:

    CORE::CString stopWord;                          /**< of an activity; empty never stops */
    CORE::CString::StringVector activities;
    CORE::CDataNode states;                          /**< the last state per step */
    UInt32 lastDone;
    UInt32 lastTotal;
    bool wentBack;

    CRunObserver( void );

    virtual ~CRunObserver() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool m_stops;
};

/*-------------------------------------------------------------------------*/

CRunObserver::CRunObserver( void )
    : CIPackBuildObserver()
    , stopWord()
    , activities()
    , states( "states", GUCEF_DATATYPE_OBJECT )
    , lastDone( 0 )
    , lastTotal( 0 )
    , wentBack( false )
    , m_stops( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRunObserver::~CRunObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRunObserver::IsCancelRequested( void )
{GUCEF_TRACE;

    return m_stops;
}

/*-------------------------------------------------------------------------*/

void
CRunObserver::OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& )
{GUCEF_TRACE;

    states.SetAttribute( stepId, PackBuildStepStateToString( state ) );
    if ( !stopWord.IsNULLOrEmpty() && stepId.HasSubstr( stopWord, true ) >= 0 && PACKBUILDSTEPSTATE_DONE == state )
        m_stops = true;
}

/*-------------------------------------------------------------------------*/

void
CRunObserver::OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity )
{GUCEF_TRACE;

    wentBack = wentBack || stepsDone < lastDone;
    lastDone = stepsDone;
    lastTotal = stepsTotal;
    activities.push_back( activity );
    if ( !stopWord.IsNULLOrEmpty() && activity.HasSubstr( stopWord, true ) >= 0 )
        m_stops = true;
}

/*-------------------------------------------------------------------------*/

/** The two keys of the tests, which nothing but the pack may tell of */
class CRigKeySource : public CIPackBuildKeySource
{
    public:

    UInt8 seed[ 32 ];
    UInt8 contentKey[ 32 ];

    CRigKeySource( void );

    virtual ~CRigKeySource() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

CRigKeySource::CRigKeySource( void )
    : CIPackBuildKeySource()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<32; ++i )
    {
        seed[ i ] = (UInt8) ( 17 + i * 73 );
        contentKey[ i ] = (UInt8) ( 211 + i * 91 );
    }
}

/*-------------------------------------------------------------------------*/

CRigKeySource::~CRigKeySource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigKeySource::GetName( void ) const
{GUCEF_TRACE;

    return "rig";
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CRigKeySource::GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& )
{GUCEF_TRACE;

    if ( "rig-signing" != request.GetName() && "rig-content" != request.GetName() )
        return PACKKEYANSWER_UNKNOWN;
    secret.SetCapacity( 32 );
    return secret.Assign( PACKKEYPURPOSE_SIGNING == request.GetPurpose() ? seed : contentKey, 32 ) ? PACKKEYANSWER_FOUND : PACKKEYANSWER_INVALID;
}

/*-------------------------------------------------------------------------*/

static bool
Holds( const CORE::CDynamicBuffer& bytes, const void* data, UInt32 size )
{GUCEF_TRACE;

    const UInt8* first = bytes.AsConstTypePtr< UInt8 >();
    for ( UInt32 i=0; i + size <= bytes.GetDataSize(); ++i )
        if ( 0 == memcmp( first + i, data, size ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether bytes tell a key: as it is, or as hexadecimal digits of either case. Half of it counts as well */
static bool
TellsKey( const CORE::CDynamicBuffer& bytes, const UInt8* key32 )
{GUCEF_TRACE;

    const CORE::CString digits = CORE::ConvertBytesToLowerHexString( key32, 16 );
    const CORE::CString upper = digits.Uppercase();
    return Holds( bytes, key32, 16 ) || Holds( bytes, digits.C_String(), 32 ) || Holds( bytes, upper.C_String(), 32 );
}

/*-------------------------------------------------------------------------*/

/** The log file of the test application, from an offset */
static bool
ReadLog( UInt32 offset, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    CORE::CLogStreamScope::FlushLogs();
    CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, "AssetConverterLib_TestApp_Log.txt" );
    CORE::CDynamicBuffer all( true );
    if ( !all.LoadContentFromFile( path ) || all.GetDataSize() <= offset )
        return false;
    bytes.Clear( true );
    return bytes.Append( all.AsConstTypePtr< UInt8 >() + offset, all.GetDataSize() - offset, true ) > 0;
}

/*-------------------------------------------------------------------------*/

static bool
StartsWith( const CORE::CString& vfsPath, const char* magic )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( true );
    return GetVfs().LoadFile( bytes, vfsPath ) && bytes.GetDataSize() > 4 && 0 == memcmp( bytes.GetConstBufferPtr(), magic, 4 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackBuildRunTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildRun" );

    GUCEF_TESTFW_TESTCASE( "Two variants with different sound formats: each index in its pack leads to files that open" )
        try
        {
            REQUIRE( CPackBuildRig::LoadPlugins() );
            CPackBuildRig rig;
            CRunObserver observer;
            REQUIRE( rig.SetUp( "runvariants" ) );
            rig.observer = &observer;
            REQUIRE( rig.Plan() );
            const UInt32 toRun = rig.CountToRun();
            REQUIRE( toRun > 5 && rig.Run( "out" ) );
            REQUIRE( 2 == rig.records.size() && !observer.wentBack && observer.lastDone > 0 && observer.lastDone == observer.lastTotal );
            const CORE::CString variants[] = { CPackBuildRig::LowVariant, CPackBuildRig::HighVariant };
            for ( UInt32 v=0; v<2; ++v )
            {
                const CORE::CString pack = rig.PackPath( "out", variants[ v ] );
                REQUIRE( GetVfs().FileExists( pack ) && CPackBuildRig::Mount( pack, "runpack" ) );
                CORE::CDataNode index;
                REQUIRE( CCanonicalJson::Load( "runpack/tables/resources.json", index ) );
                const char* const lists[] = { "pictures", "sounds" };
                UInt32 found = 0;
                for ( UInt32 l=0; l<2; ++l )
                {
                    const CORE::CDataNode* list = index.FindChild( lists[ l ] );
                    REQUIRE( GUCEF_NULL != list );
                    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
                    {
                        const CORE::CString file = CPackProject::ReadText( *(*i), "file" );
                        const CORE::CString path = "runpack/" + file.CutChars( 9, true );
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRunTests: the index of " << variants[ v ] << " names " << file );
                        REQUIRE( 0 == file.HasSubstr( "articles:", true ) && GetVfs().FileExists( path ) );
                        REQUIRE( StartsWith( path, 0 == l ? "\x89PNG" : ( path.EndsWith( ".flac" ) ? "fLaC" : "OggS" ) ) );
                        ++found;
                    }
                }
                REQUIRE( 3 == found && GetVfs().FileExists( 0 == v ? "runpack/sounds/tone.flac" : "runpack/sounds/tone.ogg" ) );
                REQUIRE( "kept as it is" == CPackProject::ReadText( index, "note" ) );
                REQUIRE( StartsWith( "runpack/pictures/checker.dds", "DDS " ) && GetVfs().FileExists( "runpack/models/box.mesh" ) && GetVfs().FileExists( "runpack/texts/readme.txt" ) );
                CPackBuildRig::Unmount( "runpack" );
                CPackBuildRecord record;
                REQUIRE( record.Load( CPackBuildRun::MakeRecordPath( pack ) ) && record.GetVariant() == variants[ v ] && record.GetOutput().IsSuccess() );
                REQUIRE( rig.Verify( CPackBuildRun::MakeRecordPath( pack ) ) );
            }

            // an optional item without a source is left out with a warning
            REQUIRE( rig.HasProblem( CPackProjectProblem::CodeItemOpen ) );

            // nothing is left to do, and the same pack comes from what is there
            const CORE::CString digest = CContentHash::HashFile( rig.PackPath( "out", variants[ 1 ] ) );
            const UInt32 cooks = GetStubCooker().cookCalls;
            REQUIRE( rig.Plan() && 0 == rig.CountToRun() );
            REQUIRE( rig.Run( "out" ) && digest == CContentHash::HashFile( rig.PackPath( "out", variants[ 1 ] ) ) && cooks == GetStubCooker().cookCalls );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Two builds with empty caches are equal, whatever the number of threads, and so are their records but for the timing" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "runtwice" ) );
            CORE::CString packs[ 2 ][ 2 ];
            CORE::CString documents[ 2 ][ 2 ];
            const CORE::CString variants[] = { CPackBuildRig::LowVariant, CPackBuildRig::HighVariant };
            for ( UInt32 b=0; b<2; ++b )
            {
                REQUIRE( rig.OpenEmptyCache() );
                rig.maxThreads = 0 == b ? 1 : 4;
                const CORE::CString output = "out" + CORE::UInt32ToString( b );
                REQUIRE( rig.Build( output ) );
                for ( UInt32 v=0; v<2; ++v )
                {
                    packs[ b ][ v ] = CContentHash::HashFile( rig.PackPath( output, variants[ v ] ) );
                    CPackBuildRecord record;
                    REQUIRE( record.Load( CPackBuildRun::MakeRecordPath( rig.PackPath( output, variants[ v ] ) ) ) );
                    record.SetTiming( CORE::CDataNode() );
                    CORE::CDataNode document;
                    REQUIRE( record.Serialize( document ) );
                    documents[ b ][ v ] = CCanonicalJson::ToJson( document );
                }
            }
            for ( UInt32 v=0; v<2; ++v )
            {
                REQUIRE( 64 == packs[ 0 ][ v ].Length() && packs[ 0 ][ v ] == packs[ 1 ][ v ] );
                REQUIRE( documents[ 0 ][ v ] == documents[ 1 ][ v ] );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A damaged entry of the cache is made again and never gets into a pack; a damaged pack does not verify" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "rundamage" ) && rig.Build( "out", CPackBuildRig::HighVariant ) );
            const CORE::CString pack = rig.PackPath( "out", CPackBuildRig::HighVariant );
            const CORE::CString digest = CContentHash::HashFile( pack );
            REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) );
            const char* const operations[] = { "audio", "cook", "texture" };
            const char* const items[] = { "tone", "box", "checker" };
            for ( UInt32 o=0; o<3; ++o )
            {
                const CPackBuildStep* step = rig.FindStep( items[ o ], operations[ o ], CPackBuildRig::HighVariant );
                REQUIRE( GUCEF_NULL != step && !step->GetResultFiles().empty() );
                const CORE::CString path = CVfsPaths::Join( step->GetResultVfsFolder(), step->GetResultFiles()[ 0 ] );
                CORE::CDynamicBuffer bytes( true );
                REQUIRE( GetVfs().LoadFile( bytes, path ) && bytes.GetDataSize() > 20 );
                bytes.AsTypePtr< UInt8 >()[ 20 ] ^= 0x11;
                REQUIRE( GetVfs().StoreAsFile( path, bytes, 0, true ) );
            }
            REQUIRE( GetVfs().DeleteFile( pack, true ) );
            REQUIRE( rig.Build( "out", CPackBuildRig::HighVariant ) && digest == CContentHash::HashFile( pack ) );

            CORE::CDynamicBuffer bytes( true );
            REQUIRE( rig.Verify( CPackBuildRun::MakeRecordPath( pack ) ) && GetVfs().LoadFile( bytes, pack ) );
            bytes.AsTypePtr< UInt8 >()[ bytes.GetDataSize() / 2 ] ^= 0x11;
            REQUIRE( GetVfs().StoreAsFile( pack, bytes, 0, true ) && !rig.Verify( CPackBuildRun::MakeRecordPath( pack ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A cancel during the steps or during the pack leaves no pack and nothing that is half done; what was made serves the next build" )
        try
        {
            const char* const stops[] = { "tone", "write sounds" };
            for ( UInt32 s=0; s<2; ++s )
            {
                CPackBuildRig rig;
                CRunObserver observer;
                REQUIRE( rig.SetUp( "runcancel" ) );
                observer.stopWord = stops[ s ];
                rig.observer = &observer;
                REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) );
                const UInt32 toRun = rig.CountToRun();
                REQUIRE( !rig.Run( "out" ) );
                for ( size_t a=0; a<observer.activities.size(); ++a )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRunTests: activity " << observer.activities[ a ] );
                VFS::CVFS::TStringVector files;
                GetVfs().GetFileList( files, rig.folder + "/out", true, true, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
                REQUIRE( files.empty() );
                files.clear();
                GetVfs().GetFileList( files, rig.folder + "/cache/tmp", true, true, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
                REQUIRE( files.empty() );
                rig.observer = GUCEF_NULL;
                REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) && rig.CountToRun() < toRun );
                REQUIRE( rig.Run( "out" ) && GetVfs().FileExists( rig.PackPath( "out", CPackBuildRig::HighVariant ) ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_TESTCASE( "A disk that takes no more ends the build with an error and leaves no pack; the one that was there stays" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "runfull" ) );

            // the limit is on the size of a file, so the pack has to be bigger than the log of this program can get
            CORE::CLogStreamScope::FlushLogs();
            CORE::CString logPath = CORE::RelativePath( "$CURWORKDIR$" );
            CORE::AppendToPath( logPath, "AssetConverterLib_TestApp_Log.txt" );
            const UInt32 limit = (UInt32) CORE::FileSize( logPath ) + 16 * 1024 * 1024;
            CORE::CDynamicBuffer noise( limit + 1024 * 1024, true );
            noise.SetDataSize( limit + 1024 * 1024 );
            UInt32 state = 12345;
            for ( UInt32 i=0; i<noise.GetDataSize(); ++i )
            {
                state = state * 1103515245u + 12345u;
                noise.AsTypePtr< UInt8 >()[ i ] = (UInt8) ( state >> 16 );
            }
            REQUIRE( GetVfs().StoreAsFile( rig.folder + "/articles/noise.bin", noise, 0, true ) );
            REQUIRE( GUCEF_NULL != rig.AddItem( "noise", "data", "noise.bin", "noise.bin", CPackProjectPlacement::FormatCopy ) );
            CORE::CDataNode configuration;
            REQUIRE( CCanonicalJson::Parse( "{\"extends\":\"open\",\"compression\":{\"codec\":\"store\"}}", configuration ) );
            rig.project.GetPacks()[ 0 ].SetConfiguration( configuration );
            REQUIRE( rig.Build( "ready", CPackBuildRig::HighVariant ) );
            REQUIRE( GetVfs().CreateDir( rig.folder + "/out" ) && WriteWorkFile( "runfull/out/other.txt", "stays" ) );
            const CORE::CString present = rig.PackPath( "ready", CPackBuildRig::HighVariant );
            const CORE::CString digest = CContentHash::HashFile( present );
            REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) && 0 == rig.CountToRun() );

            struct rlimit before;
            struct rlimit small;
            REQUIRE( 0 == getrlimit( RLIMIT_FSIZE, &before ) );
            small = before;
            small.rlim_cur = limit;
            void ( *handler )( int ) = signal( SIGXFSZ, SIG_IGN );
            setrlimit( RLIMIT_FSIZE, &small );
            const bool first = rig.Run( "out" );
            const bool isTold = rig.HasProblem( CPackProjectProblem::CodeOutput );
            const bool second = rig.Run( "ready" );
            setrlimit( RLIMIT_FSIZE, &before );
            signal( SIGXFSZ, handler );
            REQUIRE( !first && isTold && !second );
            VFS::CVFS::TStringVector files;
            GetVfs().GetFileList( files, rig.folder + "/out", true, true, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
            REQUIRE( 1 == files.size() && digest == CContentHash::HashFile( present ) );
            REQUIRE( rig.Run( "out" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
    #endif

    GUCEF_TESTFW_TESTCASE( "A signed and encrypted pack is built and verified; neither the log nor the plan, the record or the description tells a key" )
        try
        {
            CPackBuildRig rig;
            CRigKeySource keys;
            CORE::CDynamicBuffer log( true );
            REQUIRE( rig.SetUp( "runkeys" ) && ReadLog( 0, log ) );
            const UInt32 logStart = log.GetDataSize();
            UInt8 publicKey[ 32 ];
            REQUIRE( GUPPACK::CGupPackCrypto::SignaturePublicKey( keys.seed, publicKey ) );
            CORE::CDataNode configuration;
            REQUIRE( CCanonicalJson::Parse( "{\"extends\":\"signed\"}", configuration ) );
            CPackBuildSecurityConfiguration security;
            security.SetProtection( PACKPROTECTION_PROTECTED );
            security.SetSigningKey( "rig-signing" );
            security.SetSigningPublicKey( CORE::ConvertBytesToLowerHexString( publicKey, 32 ) );
            security.SetContentKey( "rig-content" );
            security.SetContentKeyId( "a00102030405060708090a0b0c0d0e0f" );
            security.SetContentDomain( "b00102030405060708090a0b0c0d0e0f" );
            security.SetContentKeyGeneration( 1 );
            REQUIRE( security.Serialize( *configuration.AddChild( "security", GUCEF_DATATYPE_OBJECT ) ) );
            rig.project.GetPacks()[ 0 ].SetConfiguration( configuration );

            // without a key no step runs
            REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) );
            const UInt32 toRun = rig.CountToRun();
            REQUIRE( !rig.Run( "out" ) && rig.HasProblem( CPackProjectProblem::CodeKey ) );
            REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) && toRun == rig.CountToRun() );
            rig.keys = &keys;
            keys.seed[ 3 ] ^= 1;
            REQUIRE( !rig.Run( "out" ) && rig.HasProblem( CPackProjectProblem::CodeKey ) );
            keys.seed[ 3 ] ^= 1;

            REQUIRE( rig.Run( "out" ) );
            const CORE::CString pack = rig.PackPath( "out", CPackBuildRig::HighVariant );
            REQUIRE( 1 == rig.records.size() && 64 == rig.records[ 0 ].GetOutput().GetRootDigest().Length() );
            REQUIRE( rig.Verify( CPackBuildRun::MakeRecordPath( pack ) ) );
            REQUIRE( !rig.records[ 0 ].IsDevelopment() );

            CORE::CDataNode document;
            REQUIRE( rig.plan.Serialize( document ) );
            const CORE::CString planText = CCanonicalJson::ToJson( document );
            CORE::CDynamicBuffer planBytes( true );
            planBytes.Append( planText.C_String(), planText.ByteSize() - 1, true );
            REQUIRE( ReadLog( logStart, log ) );
            const char* const known = "PackBuildRig: ";
            REQUIRE( Holds( log, known, (UInt32) strlen( known ) ) && Holds( log, "rig-signing", 11 ) );
            REQUIRE( !TellsKey( log, keys.seed ) && !TellsKey( log, keys.contentKey ) );
            REQUIRE( !TellsKey( planBytes, keys.seed ) && !TellsKey( planBytes, keys.contentKey ) );
            VFS::CVFS::TStringVector files;
            GetVfs().GetFileList( files, rig.folder, true, true, CORE::CString::EmptyStringSet, GUCEF_UINT32MAX );
            REQUIRE( files.size() > 10 );
            for ( size_t f=0; f<files.size(); ++f )
            {
                CORE::CDynamicBuffer bytes( true );
                if ( GetVfs().LoadFile( bytes, files[ f ] ) )
                    REQUIRE( !TellsKey( bytes, keys.seed ) && !TellsKey( bytes, keys.contentKey ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A step that fails: a required item stops its output, an optional one is left out, one that an index names is not" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "runfailure" ) && WriteWorkFile( "runfailure/articles/broken.png", "this is no picture" ) );
            CPackProjectItem* item = rig.AddItem( "broken", "image", "broken.png", "pictures/broken.dds", CPackProjectPlacement::FormatAuto );
            REQUIRE( GUCEF_NULL != item && rig.Plan( CPackBuildRig::HighVariant ) );
            REQUIRE( !rig.Run( "out" ) && rig.HasProblem( CPackProjectProblem::CodeStepFailed ) );
            REQUIRE( !GetVfs().FileExists( rig.PackPath( "out", CPackBuildRig::HighVariant ) ) );

            rig.FindItem( "broken" )->SetIsRequired( false );
            REQUIRE( rig.Build( "out", CPackBuildRig::HighVariant ) && rig.HasProblem( CPackProjectProblem::CodeStepFailed, "left out" ) );
            const CORE::CString pack = rig.PackPath( "out", CPackBuildRig::HighVariant );
            REQUIRE( CPackBuildRig::Mount( pack, "runpack" ) );
            const bool isThere = GetVfs().FileExists( "runpack/pictures/broken.dds" );
            CPackBuildRig::Unmount( "runpack" );
            REQUIRE( !isThere );

            CPackProjectItem* sound = rig.FindItem( "click" );
            REQUIRE( GUCEF_NULL != sound && WriteWorkFile( "runfailure/articles/sounds/click.wav", "this is no sound" ) );
            sound->GetLink().SetSha256( CContentHash::HashFile( rig.folder + "/articles/sounds/click.wav" ) );
            sound->SetIsRequired( false );
            REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) && !rig.Run( "out" ) && rig.HasProblem( CPackProjectProblem::CodeReference ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The folder output has the files of the pack, and the comparison of two records names what differs" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "runfolder" ) && rig.Build( "first", CPackBuildRig::HighVariant ) );
            const CPackBuildRecord first = rig.records[ 0 ];
            CORE::CDataNode configuration;
            REQUIRE( CCanonicalJson::Parse( "{\"extends\":\"open\",\"outputKind\":\"folder\"}", configuration ) );
            rig.project.GetPacks()[ 0 ].SetConfiguration( configuration );
            REQUIRE( rig.Build( "out", CPackBuildRig::HighVariant ) && "folder" == rig.records[ 0 ].GetOutput().GetKind() );
            const CORE::CString folder = rig.PackPath( "out", CPackBuildRig::HighVariant );
            REQUIRE( GetVfs().FileExists( folder + "/sounds/tone.ogg" ) && GetVfs().FileExists( folder + "/models/box.mesh" ) );
            REQUIRE( rig.Verify( CPackBuildRun::MakeRecordPath( folder ) ) );

            REQUIRE( WriteWorkFile( "runfolder/articles/texts/readme.txt", "another text" ) );
            rig.FindItem( "readme" )->GetLink().SetSha256( CContentHash::HashFile( rig.folder + "/articles/texts/readme.txt" ) );
            REQUIRE( rig.Build( "out", CPackBuildRig::HighVariant ) );
            CORE::CDataNode differences;
            REQUIRE( CPackBuildRecord::Compare( first, rig.records[ 0 ], differences ) );
            const CORE::CString text = CCanonicalJson::ToJson( differences );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRunTests: differences " << text );
            REQUIRE( text.HasSubstr( "readme", true ) >= 0 && text.HasSubstr( "\"tone\"", true ) < 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    CPackBuildRig::UnloadPlugins();
}

/*-------------------------------------------------------------------------*/
