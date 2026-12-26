/*
 *  AssetStoreConverterHook: the render hook of the asset store service: contact sheets by the workbench as a child process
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#include "gucefASSETSTORE_CAssetServiceDocument.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H
#include "gucefASSETSTORE_CAssetContentExposureGate.h"
#define GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H
#endif /* GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H ? */

#include "AssetStoreConverterHook_CWorkbenchProcessRenderHook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const StageNames[] = { "source", "intermediate", "cooked" };
const UInt32 MaxResultBytes = 1024 * 1024;
const UInt32 MaxLogBytes = 16 * 1024 * 1024;
const UInt32 MaxLoggedLines = 12;
const UInt64 MinStaleWorkMs = 3600000;      /**< a work folder younger than this may be of a capture that runs */
const UInt64 SweepIntervalMs = 600000;

/** What the capture process gets of the environment of this process, when it is set */
const char* const PassedVariables[] =
{
    "PATH", "LANG", "LC_ALL", "LC_CTYPE", "TZ", "SystemRoot", "SystemDrive", "windir", "ComSpec", "PATHEXT",
    "NUMBER_OF_PROCESSORS", "PROCESSOR_ARCHITECTURE", "DYLD_LIBRARY_PATH", "DYLD_FALLBACK_LIBRARY_PATH",
    "LIBGL_ALWAYS_SOFTWARE", "GALLIUM_DRIVER", "MESA_LOADER_DRIVER_OVERRIDE", "MESA_GL_VERSION_OVERRIDE", "MESA_GLSL_VERSION_OVERRIDE",
    "LIBGL_DRIVERS_PATH", "EGL_PLATFORM", "__EGL_VENDOR_LIBRARY_FILENAMES", "__EGL_VENDOR_LIBRARY_DIRS", "__GLX_VENDOR_LIBRARY_NAME",
    "VK_ICD_FILENAMES", "VK_DRIVER_FILES", "NVIDIA_VISIBLE_DEVICES", "CUDA_VISIBLE_DEVICES"
};

CORE::CString
RandomHex( UInt32 bytes )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    UInt8 random[ 16 ] = { 0 };
    CORE::CRandom::GetRandomBytes( random, bytes > 16 ? 16 : bytes );
    CORE::CString text;
    for ( UInt32 i=0; i<bytes && i<16; ++i )
    {
        text += digits[ random[ i ] >> 4 ];
        text += digits[ random[ i ] & 15 ];
    }
    return text;
}

/** A text of the request: bounded and without control characters */
bool
IsPlainText( const CORE::CString& text, UInt32 maxLength )
{GUCEF_TRACE;

    if ( text.Length() > maxLength )
        return false;
    for ( UInt32 i=0; i+1<text.ByteSize(); ++i )
    {
        const unsigned char c = (unsigned char) text.C_String()[ i ];
        if ( c < 0x20 || 0x7F == c )
            return false;
    }
    return true;
}

/** The name of a cook profile: it becomes part of paths */
bool
IsProfileName( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.Length() > 64 || "." == text || ".." == text )
        return false;
    for ( UInt32 i=0; i+1<text.ByteSize(); ++i )
    {
        const char c = text.C_String()[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '_' == c || '-' == c || '.' == c || ' ' == c ) )
            return false;
    }
    return true;
}

/** A shared library, by its name: "x.so", "x.so.1.2", "x.dylib", "x.dll" */
bool
IsLibraryName( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString lower = name.Lowercase();
    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( lower );
    return "so" == extension || "dll" == extension || "dylib" == extension || lower.HasSubstr( ".so.", true ) >= 0;
}

/** A file name the capture wrote into its own folder: no folder part */
bool
IsPlainSheetName( const CORE::CString& name )
{GUCEF_TRACE;

    return name.Length() > 4 && name.Length() <= 255 && name.HasChar( '/' ) < 0 && name.HasChar( '\\' ) < 0 &&
           "." != name && ".." != name && ASSETCONVERTER::CVfsPaths::ExtensionOf( name ) == "png";
}

bool
ReadTextFile( const CORE::CString& vfsPath, UInt32 maxBytes, CORE::CString& text )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer content;
    if ( !vfs.FileExists( vfsPath ) || vfs.GetFileSize( vfsPath ) > maxBytes || !vfs.LoadFile( content, vfsPath ) )
        return false;
    text.Set( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
    return true;
}

bool
WriteTextFile( const CORE::CString& vfsPath, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    content.CopyFrom( text.ByteSize() - 1, text.C_String() );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, content, 0, true );
}

/** Removes a folder when it goes out of scope */
class CWorkFolderScope
{
    public:

    explicit CWorkFolderScope( const CORE::CString& vfsFolder ) : m_folder( vfsFolder ) {}

    ~CWorkFolderScope()
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        if ( vfs.DirExists( m_folder ) && !vfs.DeleteDir( m_folder, true ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchProcessRenderHook: A work folder cannot be removed now: " << m_folder );
        }
    }

    private:

    CWorkFolderScope( const CWorkFolderScope& );
    CWorkFolderScope& operator=( const CWorkFolderScope& );
    CORE::CString m_folder;
};

/** Counts a call that runs */
class CCallScope
{
    public:

    explicit CCallScope( MT::CTAtomic< UInt32 >& calls ) : m_calls( calls ) { ++m_calls; }
    ~CCallScope() { m_calls.FetchAdd( (UInt32) -1 ); }

    private:

    CCallScope( const CCallScope& );
    CCallScope& operator=( const CCallScope& );
    MT::CTAtomic< UInt32 >& m_calls;
};

/** The jobs of a call, deleted when it ends */
template < class T >
class CTJobsScope
{
    public:

    explicit CTJobsScope( GUCEF::vector< T* >& jobs ) : m_jobs( jobs ) {}
    ~CTJobsScope()
    {
        for ( size_t i=0; i<m_jobs.size(); ++i )
            GUCEF_DELETE m_jobs[ i ];
        m_jobs.clear();
    }

    private:

    CTJobsScope( const CTJobsScope& );
    CTJobsScope& operator=( const CTJobsScope& );
    GUCEF::vector< T* >& m_jobs;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchProcessRenderHook::HookName = "workbench-process";

/*-------------------------------------------------------------------------*/

CWorkbenchProcessRenderHook::CWorkbenchProcessRenderHook( void )
    : ASSETSTORE::CIAssetRenderHook()
    , m_lock()
    , m_settings()
    , m_executable()
    , m_directory()
    , m_vfsFolder()
    , m_mounts()
    , m_service( GUCEF_NULL )
    , m_roots()
    , m_cache()
    , m_stop( 0 )
    , m_calls( 0 )
    , m_captureRuns( 0 )
    , m_cacheHits( 0 )
    , m_running( 0 )
    , m_waiting( 0 )
    , m_lastSweepMs( 0 )
    , m_initialized( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchProcessRenderHook::~CWorkbenchProcessRenderHook()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchProcessRenderHook::GetName( void ) const
{GUCEF_TRACE;

    return HookName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchProcessRenderHook::Initialize( const CCaptureSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    Shutdown();
    m_stop.Store( 0 );
    if ( !settings.enabled )
    {
        problem = "the captures are switched off in the settings";
        return false;
    }
    const CORE::CString executable = settings.GetWorkbenchPath();
    if ( !CORE::FileExists( executable ) )
    {
        problem = "there is no workbench executable at " + executable;
        return false;
    }
    if ( settings.directory.IsNULLOrEmpty() )
    {
        problem = "no folder is given for the captures";
        return false;
    }
    const CORE::CString directory = CORE::RelativePath( settings.directory );
    if ( !CORE::DirExists( directory ) && !CORE::CreateDirs( directory ) )
    {
        problem = "the folder of the captures cannot be made: " + directory;
        return false;
    }
    if ( !CORE::SetOwnerOnlyAccess( directory ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchProcessRenderHook: The folder of the captures cannot be restricted to the owner: " << directory );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString instance = RandomHex( 8 );
    const CORE::CString vfsFolder = "assettools-capture/" + instance;
    const CORE::CString mountName = "assettools-capture-" + instance;
    if ( !vfs.AddRoot( directory, mountName, true, false, vfsFolder ) )
    {
        problem = "the folder of the captures cannot be mounted";
        return false;
    }

    MT::CScopeMutex lock( m_lock );
    m_settings = settings;
    m_executable = executable;
    m_directory = directory;
    m_vfsFolder = vfsFolder;
    m_mounts.push_back( mountName );

    // the folders of the program and of its libraries: their files say which build captures
    const CORE::CString programFolder = CORE::StripFilename( executable );
    if ( vfs.AddRoot( programFolder, mountName + "-bin", false, false, vfsFolder + "-bin" ) )
        m_mounts.push_back( mountName + "-bin" );
    const CORE::CString libraryFolder = CORE::CombinePath( CORE::StripFilename( programFolder ), "lib" );
    if ( CORE::DirExists( libraryFolder ) && vfs.AddRoot( libraryFolder, mountName + "-lib", false, false, vfsFolder + "-lib" ) )
        m_mounts.push_back( mountName + "-lib" );

    vfs.CreateDir( vfsFolder + "/work" );
    vfs.CreateDir( vfsFolder + "/home" );
    m_cache.Open( vfsFolder + "/cache", settings.maxCacheBytes, settings.maxCacheEntries );
    m_initialized = true;
    lock.EarlyUnlock();
    RemoveStaleWorkFolders( true );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchProcessRenderHook: Contact sheets are made by " << executable << ", captures in " << directory );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::SetService( ASSETSTORE::CIAssetStoreService* service )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_service = service;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::SetConverterRoots( const ASSETSTORE::TAssetToolRootVector& roots )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_roots = roots;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::RequestStop( void )
{GUCEF_TRACE;

    m_stop.Store( 1 );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::Shutdown( void )
{GUCEF_TRACE;

    RequestStop();
    // a running call ends its capture process at once and leaves
    while ( 0 != m_calls.Load() )
        MT::ThreadDelay( 10 );

    MT::CScopeMutex lock( m_lock );
    m_initialized = false;
    m_service = GUCEF_NULL;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t i=0; i<m_mounts.size(); ++i )
        vfs.UnmountArchiveByName( m_mounts[ i ] );
    m_mounts.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchProcessRenderHook::GetCaptureRunCount( void ) const
{GUCEF_TRACE;

    return m_captureRuns.Load();
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchProcessRenderHook::GetCacheHitCount( void ) const
{GUCEF_TRACE;

    return m_cacheHits.Load();
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchProcessRenderHook::GetActiveCallCount( void ) const
{GUCEF_TRACE;

    return m_calls.Load();
}

/*-------------------------------------------------------------------------*/

CCaptureCache&
CWorkbenchProcessRenderHook::GetCache( void )
{GUCEF_TRACE;

    return m_cache;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchProcessRenderHook::GetVfsFolder( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_vfsFolder;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchProcessRenderHook::IsCancelled( const ASSETSTORE::CIAssetConversionObserver* observer ) const
{GUCEF_TRACE;

    return 0 != m_stop.Load() || ( GUCEF_NULL != observer && observer->IsCancelRequested() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchProcessRenderHook::ReadRequest( const ASSETSTORE::CAssetPipelineRequest& request, TJobVector& jobs, UInt32& tile, bool& cacheOnly, CORE::CString& problem )
{GUCEF_TRACE;

    cacheOnly = request.arguments.GetAttributeValueOrChildValueByName( "cacheOnly" ).AsBool( false, true );
    tile = request.arguments.GetAttributeValueOrChildValueByName( "tile" ).AsUInt32( DefaultTile, true );
    if ( tile < MinTile || tile > MaxTile )
    {
        problem = "the tile size is between " + CORE::ToString( (UInt32) MinTile ) + " and " + CORE::ToString( (UInt32) MaxTile );
        return false;
    }
    const CORE::CString cookTarget = request.arguments.GetAttributeValueOrChildValueByName( "cookTarget" ).AsString( CORE::CString::Empty, true ).Lowercase();
    if ( !cookTarget.IsNULLOrEmpty() && !CCaptureSettings::IsCookTargetId( cookTarget ) )
    {
        problem = "cookTarget is the id of a cook target";
        return false;
    }
    const CORE::CDataNode* targets = request.arguments.FindChild( "targets" );
    if ( GUCEF_NULL == targets || 0 == targets->GetNrOfDirectChildNodes() || targets->GetNrOfDirectChildNodes() > MaxTargets )
    {
        problem = "a render takes 1 to " + CORE::ToString( (UInt32) MaxTargets ) + " targets";
        return false;
    }
    for ( CORE::CDataNode::const_iterator t=targets->ConstBegin(); t!=targets->ConstEnd(); ++t )
    {
        SJob* job = GUCEF_NEW SJob();
        jobs.push_back( job );
        CCaptureTargetResolver::SRequest& target = job->request;
        target.cookTarget = cookTarget;
        target.packId = (*t)->GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty, true );
        target.assetPath = (*t)->GetAttributeValueOrChildValueByName( "assetPath" ).AsString( CORE::CString::Empty, true );
        target.stage = (*t)->GetAttributeValueOrChildValueByName( "stage" ).AsString( CORE::CString::Empty, true );
        target.profile = (*t)->GetAttributeValueOrChildValueByName( "profile" ).AsString( CORE::CString::Empty, true );
        target.storeAssetId = (*t)->GetAttributeValueOrChildValueByName( "storeAssetId" ).AsString( CORE::CString::Empty, true );

        bool stageKnown = target.stage.IsNULLOrEmpty();
        for ( UInt32 s=0; s<sizeof( StageNames ) / sizeof( StageNames[ 0 ] ); ++s )
            stageKnown = stageKnown || target.stage == StageNames[ s ];
        CORE::CString why;
        if ( !stageKnown || !IsProfileName( target.profile ) || !IsPlainText( target.packId, 200 ) || !IsPlainText( target.storeAssetId, 200 ) )
        {
            problem = "a target has a stage, profile or id that is not accepted";
            return false;
        }
        if ( !target.assetPath.IsNULLOrEmpty() && !ASSETSTORE::CAssetRootedPath::IsSafeRelativePath( target.assetPath, false, true, why ) )
        {
            job->state = SJob::FAILED;
            job->reason = "the asset path is refused: " + why;
        }
        // a target that names no asset is kept: it fails on its own, after the gate had its say
        if ( target.storeAssetId.IsNULLOrEmpty() && target.packId.IsNULLOrEmpty() )
        {
            problem = "a target needs packId and assetPath, or storeAssetId";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchProcessRenderHook::GetWorkbenchIdentity( void ) const
{GUCEF_TRACE;

    CORE::CString folder;
    CORE::CString renderer;
    CORE::CString program;
    {
        MT::CScopeMutex lock( m_lock );
        folder = m_vfsFolder;
        renderer = m_settings.renderer;
        program = CORE::ExtractFilename( m_executable );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString text = "renderer=" + renderer + "\n";
    static const char* const parts[] = { "-bin", "-lib" };
    for ( UInt32 p=0; p<2; ++p )
    {
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, folder + parts[ p ], false, false, CORE::CString::Empty, 4096 );
        CORE::CString::StringSet names;
        for ( VFS::CVFS::TStringVector::const_iterator f=files.begin(); f!=files.end(); ++f )
            names.insert( (*f) );
        for ( CORE::CString::StringSet::const_iterator n=names.begin(); n!=names.end(); ++n )
        {
            // the program and its libraries: other files of the folders (logs, caches) say nothing of the build
            if ( (*n) != program && !IsLibraryName( (*n) ) )
                continue;
            const CORE::CString path = folder + parts[ p ] + "/" + (*n);
            CORE::CString diskPath;
            text += (*n) + "|" + CORE::ToString( (UInt64) vfs.GetFileSize( path ) );
            if ( vfs.GetNativePath( path, diskPath, false ) )
                text += "|" + CORE::ToString( (UInt64) CORE::GetFileModificationTime( diskPath ).ToUnixEpochBasedTicksInMillisecs() );
            text += "\n";
        }
    }
    return ASSETCONVERTER::CContentHash::HashText( text );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchProcessRenderHook::GetCaptureTarget( const SJob& job ) const
{GUCEF_TRACE;

    if ( !job.request.cookTarget.IsNULLOrEmpty() )
        return job.request.cookTarget;
    if ( "cooked" == job.target.stage )
        return CCaptureSettings::DefaultCookTarget;
    MT::CScopeMutex lock( m_lock );
    return m_settings.previewTarget;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchProcessRenderHook::MakeKey( const CCaptureTarget& target, const CORE::CString& captureTarget, const CORE::CString::StringVector& digests, UInt32 tile, const CORE::CString& identity ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, CORE::CString > files;
    for ( size_t i=0; i<target.files.size() && i<digests.size(); ++i )
        files[ target.files[ i ].relative ] = digests[ i ];
    CORE::CString text = "gucef.capture/1\nworkbench=" + identity + "\nstage=" + target.stage + "\ntile=" + CORE::ToString( tile ) +
                         "\nopen=" + target.mainRelative + "\n";
    // only a target other than the default is named: the keys of the sheets of the default target are the same as before targets
    if ( captureTarget != CCaptureSettings::DefaultCookTarget )
        text += "target=" + captureTarget + "\n";
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator i=files.begin(); i!=files.end(); ++i )
        text += (*i).first + "\t" + (*i).second + "\n";
    return ASSETCONVERTER::CContentHash::HashText( text );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchProcessRenderHook::HashFiles( const CORE::CString::StringVector& paths, const ASSETSTORE::CIAssetConversionObserver* observer, CORE::CString::StringVector& digests ) const
{GUCEF_TRACE;

    digests.clear();
    for ( size_t i=0; i<paths.size(); ++i )
    {
        if ( IsCancelled( observer ) )
            return false;
        const CORE::CString digest = ASSETCONVERTER::CContentHash::HashFile( paths[ i ] );
        if ( digest.IsNULLOrEmpty() )
            return false;
        digests.push_back( digest );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::Withhold( SJob& job, const CORE::CString& reason )
{GUCEF_TRACE;

    job.state = SJob::WITHHELD;
    job.reason = reason;
    job.sheet.Clear();
    // what was kept of the pack goes: it is not shown any more, also not from the cache
    for ( CORE::CString::StringSet::const_iterator o=job.target.owners.begin(); o!=job.target.owners.end(); ++o )
    {
        const UInt32 purged = m_cache.PurgeOwner( (*o) );
        if ( purged > 0 )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchProcessRenderHook: Dropped " << purged << " cached sheets of " << (*o) << ", whose content is withheld" );
    }
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CWorkbenchProcessRenderHook::AcquireSlot( const ASSETSTORE::CIAssetConversionObserver* observer, CORE::CString& problem )
{GUCEF_TRACE;

    UInt32 maxRunning = 1;
    UInt32 timeoutMs = 0;
    {
        MT::CScopeMutex lock( m_lock );
        maxRunning = m_settings.maxConcurrentCaptures;
        timeoutMs = m_settings.captureTimeoutMs;
        if ( m_running < maxRunning )
        {
            ++m_running;
            return ASSETSTORE::ASSETSTORE_STATUS_OK;
        }
        if ( m_waiting >= m_settings.maxQueuedCaptures )
        {
            problem = "the renderer is busy: too many captures wait for their turn, try again later";
            return ASSETSTORE::ASSETSTORE_STATUS_RATE_LIMITED;
        }
        ++m_waiting;
    }
    const UInt64 started = MT::PrecisionTickCount();
    const UInt64 resolution = MT::PrecisionTimerResolution();
    for ( ;; )
    {
        MT::ThreadDelay( 20 );
        const bool cancelled = IsCancelled( observer );
        const bool late = 0 != resolution && ( MT::PrecisionTickCount() - started ) * 1000 / resolution >= timeoutMs;
        MT::CScopeMutex lock( m_lock );
        if ( cancelled )
        {
            --m_waiting;
            problem = "cancelled";
            return ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
        }
        if ( m_running < maxRunning )
        {
            --m_waiting;
            ++m_running;
            return ASSETSTORE::ASSETSTORE_STATUS_OK;
        }
        if ( late )
        {
            --m_waiting;
            problem = "the renderer is busy: the turn did not come in time, try again later";
            return ASSETSTORE::ASSETSTORE_STATUS_RATE_LIMITED;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::ReleaseSlot( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_running > 0 )
        --m_running;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::RemoveStaleWorkFolders( bool force )
{GUCEF_TRACE;

    CORE::CString workFolder;
    UInt64 staleMs = MinStaleWorkMs;
    const UInt64 now = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    {
        MT::CScopeMutex lock( m_lock );
        if ( !force && now - m_lastSweepMs < SweepIntervalMs )
            return;
        m_lastSweepMs = now;
        workFolder = m_vfsFolder + "/work";
        if ( (UInt64) m_settings.captureTimeoutMs * 8 > staleMs )
            staleMs = (UInt64) m_settings.captureTimeoutMs * 8;
    }
    // a folder is named "w<milliseconds since the epoch>-<random>": those a process left behind are old
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector folders;
    vfs.GetDirList( folders, workFolder, false, false, CORE::CString::Empty );
    for ( VFS::CVFS::TStringVector::const_iterator f=folders.begin(); f!=folders.end(); ++f )
    {
        const CORE::CString name = ASSETCONVERTER::CVfsPaths::Normalize( (*f) );
        const Int32 dash = name.HasChar( '-' );
        if ( dash < 2 || 'w' != name[ 0 ] )
            continue;
        const UInt64 made = CORE::StringToUInt64( name.SubstrFromRange( 1, (UInt32) dash ), 0 );
        if ( 0 != made && now > made && now - made > staleMs )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchProcessRenderHook: Removing a work folder that was left behind: " << name );
            vfs.DeleteDir( workFolder + "/" + name, true );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::MakeEnvironment( const CORE::CString& workDiskFolder, CCaptureProcess::TEnvironment& environment ) const
{GUCEF_TRACE;

    environment.clear();
    CORE::CString::StringVector names;
    for ( UInt32 i=0; i<sizeof( PassedVariables ) / sizeof( PassedVariables[ 0 ] ); ++i )
        names.push_back( PassedVariables[ i ] );
    CORE::CString home;
    CORE::CString programFolder;
    {
        MT::CScopeMutex lock( m_lock );
        names.insert( names.end(), m_settings.passEnvironment.begin(), m_settings.passEnvironment.end() );
        home = CORE::CombinePath( m_directory, "home" );
        programFolder = CORE::StripFilename( m_executable );
    }
    for ( size_t i=0; i<names.size(); ++i )
    {
        const CORE::CString value = CORE::GetEnv( names[ i ] );
        if ( !value.IsNULLOrEmpty() )
            environment[ names[ i ] ] = value;
    }

    // its own libraries come first: those of this program may be of another build
    const CORE::CString libraryFolder = CORE::CombinePath( CORE::StripFilename( programFolder ), "lib" );
    CORE::CString libraries = libraryFolder + ":" + programFolder;
    const CORE::CString inherited = CORE::GetEnv( "LD_LIBRARY_PATH" );
    if ( !inherited.IsNULLOrEmpty() )
        libraries += ":" + inherited;
    environment[ "LD_LIBRARY_PATH" ] = libraries;

    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
    // a home of the captures: no settings of a user are read or written, caches of drivers stay bounded in it
    environment[ "HOME" ] = home;
    environment[ "USERPROFILE" ] = home;
    environment[ "APPDATA" ] = CORE::CombinePath( home, "appdata" );
    environment[ "LOCALAPPDATA" ] = CORE::CombinePath( home, "localappdata" );
    environment[ "XDG_CONFIG_HOME" ] = CORE::CombinePath( home, "config" );
    environment[ "XDG_CACHE_HOME" ] = CORE::CombinePath( home, "cache" );
    environment[ "XDG_DATA_HOME" ] = CORE::CombinePath( home, "data" );
    environment[ "MESA_SHADER_CACHE_MAX_SIZE" ] = "128M";
    environment[ "__GL_SHADER_DISK_CACHE_SIZE" ] = "134217728";
    const CORE::CString temp = CORE::CombinePath( workDiskFolder, "tmp" );
    environment[ "TMPDIR" ] = temp;
    environment[ "TMP" ] = temp;
    environment[ "TEMP" ] = temp;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::LogCaptureProblems( const CORE::CString& logVfsPath ) const
{GUCEF_TRACE;

    CORE::CString text;
    if ( !ReadTextFile( logVfsPath, MaxLogBytes, text ) )
        return;
    const CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    CORE::CString::StringVector problems;
    for ( size_t i=0; i<lines.size(); ++i )
        if ( lines[ i ].HasSubstr( "|ERROR|", true ) >= 0 )
            problems.push_back( lines[ i ].Length() > 500 ? lines[ i ].SubstrToIndex( 500, true ) : lines[ i ] );
    for ( size_t i = problems.size() > MaxLoggedLines ? problems.size() - MaxLoggedLines : 0; i<problems.size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchProcessRenderHook: capture log: " << problems[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchProcessRenderHook::TakeResults( TJobVector& jobs, const GUCEF::vector< size_t >& captured, const CORE::CString& workFolder, const CORE::CString& runProblem )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDataNode document;
    CORE::CString text;
    const CORE::CDataNode* entries = GUCEF_NULL;
    if ( ReadTextFile( workFolder + "/result.json", MaxResultBytes, text ) && COM::CJsonRpcEndpoint::ParseJsonText( text, document ) &&
         "gucef.capture-result" == document.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) )
        entries = document.FindChild( "entries" );

    for ( size_t c=0; c<captured.size(); ++c )
    {
        SJob& job = *jobs[ captured[ c ] ];
        const CORE::CString path = "t" + CORE::ToString( (UInt32) c ) + "/" + job.target.mainRelative;
        const CORE::CDataNode* entry = GUCEF_NULL;
        if ( GUCEF_NULL != entries )
            for ( CORE::CDataNode::const_iterator e=entries->ConstBegin(); e!=entries->ConstEnd() && GUCEF_NULL == entry; ++e )
                if ( path == (*e)->GetAttributeValueOrChildValueByName( "path" ).AsString( CORE::CString::Empty, true ) )
                    entry = (*e);
        job.state = SJob::FAILED;
        if ( GUCEF_NULL == entry )
        {
            job.reason = runProblem.IsNULLOrEmpty() ? CORE::CString( "the renderer gave no result for the target" ) : runProblem;
            continue;
        }
        if ( !entry->GetAttributeValueOrChildValueByName( "ok" ).AsBool( false, true ) )
        {
            job.reason = "the renderer cannot show the asset";
            continue;
        }
        const CORE::CString name = entry->GetAttributeValueOrChildValueByName( "file" ).AsString( CORE::CString::Empty, true );
        const CORE::CString sheetPath = workFolder + "/out/" + name;
        if ( !IsPlainSheetName( name ) || !vfs.FileExists( sheetPath ) || vfs.GetFileSize( sheetPath ) > CCaptureCache::MaxSheetBytes ||
             !vfs.LoadFile( job.sheet.png, sheetPath ) || !CCaptureSheet::IsPng( job.sheet.png ) )
        {
            job.sheet.Clear();
            job.reason = "the renderer gave no usable picture";
            continue;
        }
        job.sheet.info.SetAttribute( "stage", job.target.stage );
        job.sheet.info.SetAttribute( "kind", entry->GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ).Lowercase() );
        static const char* const members[] = { "views", "bounds", "statistics" };
        for ( UInt32 m=0; m<3; ++m )
        {
            const CORE::CDataNode* member = entry->FindChild( members[ m ] );
            if ( GUCEF_NULL != member )
                job.sheet.info.AddChild( *member );
        }
        job.sheet.owners = job.target.owners;
        job.state = SJob::DONE;
        job.reason.Clear();
    }
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CWorkbenchProcessRenderHook::Capture( TJobVector& jobs, const CORE::CString& captureTarget, UInt32 tile, const CORE::CString& identity, const ASSETSTORE::CIAssetConversionObserver* observer )
{GUCEF_TRACE;

    CCaptureSettings settings;
    CORE::CString vfsFolder;
    CCaptureProcess process;
    CORE::CString directory;
    {
        MT::CScopeMutex lock( m_lock );
        settings = m_settings;
        vfsFolder = m_vfsFolder;
        directory = m_directory;
        process.executable = m_executable;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString workName = "w" + CORE::ToString( CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() ) + "-" + RandomHex( 8 );
    const CORE::CString workFolder = vfsFolder + "/work/" + workName;
    const CORE::CString workDisk = CORE::CombinePath( CORE::CombinePath( directory, "work" ), workName );
    CWorkFolderScope removeWork( workFolder );
    if ( !vfs.CreateDir( workFolder ) || !vfs.CreateDir( workFolder + "/out" ) || !vfs.CreateDir( workFolder + "/tmp" ) ||
         !WriteTextFile( workFolder + "/settings.json", "{}" ) )
    {
        for ( size_t j=0; j<jobs.size(); ++j )
            if ( SJob::PENDING == jobs[ j ]->state && jobs[ j ]->captureTarget == captureTarget )
            {
                jobs[ j ]->state = SJob::FAILED;
                jobs[ j ]->reason = "a work folder for the capture cannot be made";
            }
        return ASSETSTORE::ASSETSTORE_STATUS_OK;
    }

    // the copies of the files: all the child sees of the packs
    GUCEF::vector< size_t > captured;
    CORE::CString::StringVector mounts;
    CORE::CString::StringVector assets;
    CORE::CString stage;
    bool oneStage = true;
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        SJob& job = *jobs[ j ];
        if ( SJob::PENDING != job.state || job.captureTarget != captureTarget )
            continue;
        const CORE::CString mount = "t" + CORE::ToString( (UInt32) captured.size() );
        const CORE::CString folder = workFolder + "/" + mount;
        CORE::CString::StringVector copies;
        bool copied = vfs.CreateDir( folder );
        for ( size_t f=0; f<job.target.files.size() && copied; ++f )
        {
            if ( IsCancelled( observer ) )
                return ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
            const CORE::CString copy = folder + "/" + job.target.files[ f ].relative;
            copied = vfs.CopyFile( job.target.files[ f ].vfsPath, copy, true );
            copies.push_back( copy );
        }
        // the key of what is captured is that of the copies: the sources may have changed since they were looked up
        CORE::CString::StringVector digests;
        if ( !copied || !HashFiles( copies, observer, digests ) )
        {
            if ( IsCancelled( observer ) )
                return ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
            job.state = SJob::FAILED;
            job.reason = "the files of the asset cannot be copied for the capture";
            continue;
        }
        job.key = MakeKey( job.target, job.captureTarget, digests, tile, identity );
        mounts.push_back( mount + "=" + CORE::CombinePath( workDisk, mount ) );
        assets.push_back( mount + "/" + job.target.mainRelative );
        oneStage = oneStage && ( stage.IsNULLOrEmpty() || stage == job.target.stage );
        stage = job.target.stage;
        captured.push_back( j );
    }
    if ( captured.empty() )
        return ASSETSTORE::ASSETSTORE_STATUS_OK;

    CORE::CString::StringVector& args = process.arguments;
    args.push_back( "--capture" );
    args.push_back( CORE::CombinePath( workDisk, "out" ) );
    args.insert( args.end(), assets.begin(), assets.end() );
    args.push_back( "--capture-result" );
    args.push_back( CORE::CombinePath( workDisk, "result.json" ) );
    if ( oneStage )
    {
        args.push_back( "--capture-stage" );
        args.push_back( stage );
    }
    args.push_back( "--capture-deadline" );
    args.push_back( CORE::ToString( settings.captureTimeoutMs + 5000 ) );
    args.push_back( "--offscreen" );
    args.push_back( "--cook-target" );
    args.push_back( captureTarget );
    args.push_back( "--tile" );
    args.push_back( CORE::ToString( tile ) );
    for ( size_t m=0; m<mounts.size(); ++m )
    {
        args.push_back( "--mount" );
        args.push_back( mounts[ m ] );
    }
    args.push_back( "--config" );
    args.push_back( CORE::CombinePath( workDisk, "settings.json" ) );
    args.push_back( "--thumbnail-cache" );
    args.push_back( CORE::CombinePath( workDisk, "thumbnails" ) );
    args.push_back( "--log" );
    args.push_back( CORE::CombinePath( workDisk, "capture.log" ) );
    if ( !settings.renderer.IsNULLOrEmpty() )
    {
        args.push_back( "--renderer" );
        args.push_back( settings.renderer );
    }
    if ( !settings.bootstrap.IsNULLOrEmpty() )
    {
        args.push_back( "--bootstrap" );
        args.push_back( CORE::RelativePath( settings.bootstrap ) );
    }
    process.workingDirectory = workDisk;
    process.timeoutInMs = settings.captureTimeoutMs;
    MakeEnvironment( workDisk, process.environment );

    ++m_captureRuns;
    Int32 exitCode = 0;
    const CCaptureProcess::EOutcome outcome = process.Run( observer, &m_stop, exitCode );
    if ( CCaptureProcess::OUTCOME_CANCELLED == outcome )
        return ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;

    CORE::CString runProblem;
    if ( CCaptureProcess::OUTCOME_NOT_STARTED == outcome )
        runProblem = "the renderer cannot be started";
    else
    if ( CCaptureProcess::OUTCOME_TIMED_OUT == outcome )
        runProblem = "the renderer took longer than " + CORE::ToString( settings.captureTimeoutMs ) + " ms and was ended";
    else
    if ( 0 != exitCode && 3 != exitCode )
        runProblem = "the renderer ended abnormally (exit code " + CORE::ToString( exitCode ) + ")";
    if ( !runProblem.IsNULLOrEmpty() || 3 == exitCode )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchProcessRenderHook: A capture had problems: " <<
                           ( runProblem.IsNULLOrEmpty() ? CORE::CString( "a target could not be shown" ) : runProblem ) );
        LogCaptureProblems( workFolder + "/capture.log" );
    }
    TakeResults( jobs, captured, workFolder, runProblem );

    for ( size_t c=0; c<captured.size(); ++c )
    {
        const SJob& job = *jobs[ captured[ c ] ];
        if ( SJob::DONE == job.state )
            m_cache.Store( job.key, job.sheet );
    }
    return ASSETSTORE::ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CWorkbenchProcessRenderHook::Render( const ASSETSTORE::CAssetPipelineRequest& request, ASSETSTORE::CAssetServiceDocument& result )
{GUCEF_TRACE;

    result.Clear();
    CCallScope call( m_calls );

    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL;
    ASSETSTORE::TAssetToolRootVector roots;
    UInt32 maxFiles = 0;
    UInt64 maxBytes = 0;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_initialized || GUCEF_NULL == m_service )
        {
            result.status = ASSETSTORE::ASSETSTORE_STATUS_UNSUPPORTED;
            result.message = "the renderer is not set up";
            return result.status;
        }
        service = m_service;
        roots = m_roots;
        maxFiles = m_settings.maxStagedFiles;
        maxBytes = m_settings.maxStagedBytes;
    }
    const ASSETSTORE::CIAssetConversionObserver* observer = request.observer;
    if ( 0 != m_stop.Load() )
    {
        result.status = ASSETSTORE::ASSETSTORE_STATUS_UNAVAILABLE;
        result.message = "the renderer is stopping";
        return result.status;
    }

    TJobVector jobs;
    CTJobsScope< SJob > deleteJobs( jobs );
    UInt32 tile = DefaultTile;
    CORE::CString problem;
    bool cacheOnly = false;
    if ( !ReadRequest( request, jobs, tile, cacheOnly, problem ) )
    {
        result.status = ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT;
        result.message = problem;
        return result.status;
    }
    RemoveStaleWorkFolders( false );

    // the gate and the files of every target, and what the cache has of them
    const CORE::CString::StringSet withheld = request.arguments.GetAttributeValueOrChildValueByName( ASSETSTORE::CAssetContentExposureGate::WithheldRestrictionsArgument ).AsString( CORE::CString::Empty, true ).ParseUniqueElements( ',', false );
    const CCaptureTargetResolver resolver( *service, roots, maxFiles, maxBytes, withheld );
    const CORE::CString identity = GetWorkbenchIdentity();
    bool pending = false;
    for ( size_t j=0; j<jobs.size() && !IsCancelled( observer ); ++j )
    {
        SJob& job = *jobs[ j ];
        if ( SJob::PENDING != job.state )
            continue;
        const CCaptureTargetResolver::EResult resolved = resolver.Resolve( job.request, job.target, job.reason );
        if ( CCaptureTargetResolver::WITHHELD == resolved )
        {
            Withhold( job, job.reason );
            continue;
        }
        if ( CCaptureTargetResolver::FAILED == resolved )
        {
            job.state = SJob::FAILED;
            continue;
        }
        CORE::CString::StringVector paths;
        for ( size_t f=0; f<job.target.files.size(); ++f )
            paths.push_back( job.target.files[ f ].vfsPath );
        CORE::CString::StringVector digests;
        if ( !HashFiles( paths, observer, digests ) )
        {
            job.state = SJob::FAILED;
            job.reason = "the files of the asset cannot be read";
            continue;
        }
        job.captureTarget = GetCaptureTarget( job );
        job.key = MakeKey( job.target, job.captureTarget, digests, tile, identity );
        if ( m_cache.Find( job.key, job.target.owners, job.sheet ) )
        {
            job.state = SJob::DONE;
            job.cached = true;
            ++m_cacheHits;
            continue;
        }
        if ( cacheOnly )
        {
            job.state = SJob::FAILED;
            job.reason = "the sheet is not in the cache";
            continue;
        }
        pending = true;
    }

    if ( pending && !IsCancelled( observer ) )
    {
        const ASSETSTORE::TAssetStoreStatus turn = AcquireSlot( observer, problem );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != turn )
        {
            result.status = turn;
            result.message = problem;
            return result.status;
        }
        // another call may have made the sheet while this one waited
        pending = false;
        for ( size_t j=0; j<jobs.size(); ++j )
        {
            SJob& job = *jobs[ j ];
            if ( SJob::PENDING != job.state )
                continue;
            if ( m_cache.Find( job.key, job.target.owners, job.sheet ) )
            {
                job.state = SJob::DONE;
                job.cached = true;
                ++m_cacheHits;
                continue;
            }
            pending = true;
        }
        ASSETSTORE::TAssetStoreStatus status = ASSETSTORE::ASSETSTORE_STATUS_OK;
        // one child per cook target: it makes the window of that target alone
        CORE::CString::StringVector captureTargets;
        for ( size_t j=0; j<jobs.size() && pending; ++j )
        {
            bool known = SJob::PENDING != jobs[ j ]->state;
            for ( size_t t=0; t<captureTargets.size() && !known; ++t )
                known = captureTargets[ t ] == jobs[ j ]->captureTarget;
            if ( !known )
                captureTargets.push_back( jobs[ j ]->captureTarget );
        }
        for ( size_t t=0; t<captureTargets.size() && ASSETSTORE::ASSETSTORE_STATUS_OK == status; ++t )
            status = Capture( jobs, captureTargets[ t ], tile, identity, observer );
        ReleaseSlot();
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
        {
            result.status = status;
            result.message = "cancelled";
            return result.status;
        }
    }
    if ( IsCancelled( observer ) )
    {
        result.status = ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
        result.message = "cancelled";
        return result.status;
    }

    // the licences once more: nothing is given out that may not be shown now
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        SJob& job = *jobs[ j ];
        CORE::CString why;
        if ( SJob::DONE == job.state && !resolver.MayBeShown( job.target, why ) )
            Withhold( job, why );
    }

    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.document.SetName( "render" );
    result.document.SetAttribute( "tile", tile );
    CORE::CDataNode* list = result.document.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        SJob& job = *jobs[ j ];
        ASSETSTORE::CAssetThumbnail image;
        image.kind = "sheet";
        image.size = tile;
        image.assetId = job.request.storeAssetId;
        CORE::CDataNode* entry = GUCEF_NULL != list ? list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) : GUCEF_NULL;
        if ( GUCEF_NULL == entry )
            continue;
        if ( SJob::DONE == job.state )
        {
            entry->SetAttribute( "captureId", job.key );
            entry->SetAttribute( "cached", job.cached );
            entry->SetAttribute( "stage", job.target.stage );
            entry->SetAttribute( "kind", job.sheet.info.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ) );
            static const char* const members[] = { "views", "bounds", "statistics" };
            for ( UInt32 m=0; m<3; ++m )
            {
                const CORE::CDataNode* member = job.sheet.info.FindChild( members[ m ] );
                if ( GUCEF_NULL != member )
                    entry->AddChild( *member );
            }
            image.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
            image.encoded.CopyFrom( 0, job.sheet.png.GetDataSize(), job.sheet.png.GetConstBufferPtr() );
        }
        else
        {
            const bool withheld = SJob::WITHHELD == job.state;
            entry->SetAttribute( withheld ? "withheld" : "failed", true );
            entry->SetAttribute( "reason", job.reason );
            image.status = withheld ? ASSETSTORE::ASSETSTORE_STATUS_REFUSED : ASSETSTORE::ASSETSTORE_STATUS_FAILED;
            image.message = job.reason;
        }
        result.images.push_back( image );
    }
    result.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
