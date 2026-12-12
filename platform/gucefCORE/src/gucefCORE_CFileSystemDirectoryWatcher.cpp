/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_ESSENTIALS_H
#endif /* GUCEF_CORE_ESSENTIALS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#include "gucefCORE_CFileSystemDirectoryWatcher.h"

#ifndef GUCEF_CORE_CDIRECTORYWATCHERUTILS_H
#include "gucefCORE_CDirectoryWatcherUtils.h"
#define GUCEF_CORE_CDIRECTORYWATCHERUTILS_H
#endif /* GUCEF_CORE_CDIRECTORYWATCHERUTILS_H ? */

/*
 *  inotify is there on Linux and Android. GUCEF_PLATFORM_LINUX is also the platform of the other Unixes (the BSDs, ...):
 *  those have no inotify and use the polling watcher.
 */
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) && defined( __linux__ ) ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    #define GUCEF_CORE_DIRWATCHER_USE_INOTIFY
#endif

#if GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN

    #include <windows.h>
    #include <shlwapi.h>
    #include <stddef.h>

    #pragma comment(lib, "shlwapi.lib")

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ? */

#if defined( GUCEF_CORE_DIRWATCHER_USE_INOTIFY )

    #include <errno.h>
    #include <sys/types.h>
    #include <sys/inotify.h>
    #include <sys/stat.h>
    #include <linux/limits.h>
    #include <dirent.h>
    #include <string.h>
    #include <string>

#endif /* GUCEF_CORE_DIRWATCHER_USE_INOTIFY ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    #include <CoreServices/CoreServices.h>      /* FSEvents */
    #include <dispatch/dispatch.h>
    #include <sys/stat.h>
    #include <limits.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <string>
    #include <vector>
    #include <set>

    #ifndef GUCEF_MT_CSCOPEMUTEX_H
    #include "gucefMT_CScopeMutex.h"
    #define GUCEF_MT_CSCOPEMUTEX_H
    #endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#if GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN

/*-------------------------------------------------------------------------*/

/*
 *  ReadDirectoryChangesExW() and FILE_NOTIFY_EXTENDED_INFORMATION are there from Windows 10 version 1709 onwards. They
 *  are looked up at run time and declared here, so that neither the SDK of the build nor the Windows version it runs
 *  on has to have them. The layout is that of FILE_NOTIFY_EXTENDED_INFORMATION in winnt.h.
 */
typedef BOOL ( WINAPI *TReadDirectoryChangesExWFunc )( HANDLE hDirectory                                       ,
                                                       LPVOID lpBuffer                                         ,
                                                       DWORD nBufferLength                                     ,
                                                       BOOL bWatchSubtree                                      ,
                                                       DWORD dwNotifyFilter                                    ,
                                                       LPDWORD lpBytesReturned                                 ,
                                                       LPOVERLAPPED lpOverlapped                               ,
                                                       LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine     ,
                                                       int readDirectoryNotifyInformationClass                 );

#define GUCEF_READ_DIRECTORY_NOTIFY_EXTENDED_INFORMATION    2       /* ReadDirectoryNotifyExtendedInformation */
#define GUCEF_DIRWATCH_DEFAULT_BUFFER_SIZE                  ( 64 * 1024 )
#define GUCEF_DIRWATCH_MAX_BUFFER_SIZE                      ( 1024 * 1024 )
#define GUCEF_DIRWATCH_POLLING_INTERVAL_IN_MS               25

struct SFileNotifyExtendedInformation
{
    DWORD NextEntryOffset;
    DWORD Action;
    LARGE_INTEGER CreationTime;
    LARGE_INTEGER LastModificationTime;
    LARGE_INTEGER LastChangeTime;
    LARGE_INTEGER LastAccessTime;
    LARGE_INTEGER AllocatedLength;
    LARGE_INTEGER FileSize;
    DWORD FileAttributes;
    DWORD ReparsePointTagOrEaSize;
    LARGE_INTEGER FileId;
    LARGE_INTEGER ParentFileId;
    DWORD FileNameLength;
    WCHAR FileName[ 1 ];
};

/*-------------------------------------------------------------------------*/

/**
 *  MS Windows watches a dir, or with watchSubTree the whole tree below it, with one ReadDirectoryChangesW() request
 *  per watched dir. The names it reports are relative to the watched dir; they are given in the events with '/' as
 *  separator, as on the other platforms.
 *  Whether a name is a dir is told by the extended information of ReadDirectoryChangesExW() where Windows has it. Without
 *  it (before Windows 10 version 1709, or on file systems that do not give it) a name that exists is looked up, and a name
 *  that is gone is a dir when this watcher saw it appear as a dir: a dir that was there before the watch started is then
 *  reported as a file when it is deleted or renamed.
 *  The events of the dirs of CDirWatchOptions::ignoredDirs are dropped here: Windows reports them, the receiver does not get them.
 *  A rename is reported when both halves of it are seen. A name that moves out of the tree is reported as deleted, a
 *  name that moves in from outside the tree as created (Windows itself reports these so).
 *  When Windows could not keep all changes (a zero length result or ERROR_NOTIFY_ENUM_DIR) a RescanNeededEvent is
 *  given for the watched dir, and the watch is opened again with a larger buffer, up to GUCEF_DIRWATCH_MAX_BUFFER_SIZE:
 *  the buffer of Windows has the size of the first request on a handle.
 */
class GUCEF_HIDDEN OSSpecificDirectoryWatcher : public CObserver
{
    public:

    typedef CTEventHandlerFunctor< OSSpecificDirectoryWatcher > TEventCallback;
    typedef CIDirectoryWatcher::CDirWatchOptions CDirWatchOptions;
    typedef CDirectoryWatcherUtils::SChange SChange;

    class GUCEF_HIDDEN OverlappedIOCallbackObj
    {
        public:

        OVERLAPPED overlappedIO;
        GUCEF::vector< BYTE > notifyBuffer;
        HANDLE dirHandle;
        std::wstring dirPathW;
        CString dirPath;
        DWORD notifyFilter;
        CDirWatchOptions watchOptions;
        bool requestPending;                    // a request is with Windows: the buffer and overlappedIO are in use
        bool useExtendedInfo;
        bool hasPendingRenameOldName;           // the first half of a rename, waiting for the second
        CString pendingRenameOldName;
        bool pendingRenameOldNameIsDir;
        UInt32 pendingRenameCycle;
        GUCEF::set< CString > knownDirs;        // without the extended information: the relative names seen appearing as dirs

        OverlappedIOCallbackObj( void )
            : overlappedIO()
            , notifyBuffer()
            , dirHandle( INVALID_HANDLE_VALUE )
            , dirPathW()
            , dirPath()
            , notifyFilter( 0 )
            , watchOptions()
            , requestPending( false )
            , useExtendedInfo( true )
            , hasPendingRenameOldName( false )
            , pendingRenameOldName()
            , pendingRenameOldNameIsDir( false )
            , pendingRenameCycle( 0 )
            , knownDirs()
        {GUCEF_TRACE;

            notifyBuffer.resize( GUCEF_DIRWATCH_DEFAULT_BUFFER_SIZE );
            ::ZeroMemory( &overlappedIO, sizeof(overlappedIO) );
            overlappedIO.hEvent = ::CreateEventW( GUCEF_NULL, FALSE, FALSE, GUCEF_NULL );
        }

        ~OverlappedIOCallbackObj()
        {GUCEF_TRACE;

            if ( GUCEF_NULL != overlappedIO.hEvent )
            {
                ::CloseHandle( overlappedIO.hEvent );
                overlappedIO.hEvent = GUCEF_NULL;
            }
        }

        private:

        OverlappedIOCallbackObj( const OverlappedIOCallbackObj& src );              // not implemented: Windows has the address of overlappedIO
        OverlappedIOCallbackObj& operator=( const OverlappedIOCallbackObj& src );   // not implemented
    };

    /** A change, with the watch it belongs to */
    struct SWatchChange
    {
        std::wstring watchKey;
        SChange change;
    };
    typedef GUCEF::vector< SWatchChange > TWatchChangeVector;

    typedef GUCEF::map< std::wstring, OverlappedIOCallbackObj* > OverlappedIOCallbackObjMap;

    CTimer m_osPollingTimer;
    CFileSystemDirectoryWatcher* m_wrapper;
    OverlappedIOCallbackObjMap m_dirsToWatch;
    TReadDirectoryChangesExWFunc m_readDirectoryChangesExW;
    UInt32 m_cycle;

    DWORD OptionsToNotifyFilter( const CDirWatchOptions& options ) const
    {GUCEF_TRACE;

        // Reading a file is not a modification: FILE_NOTIFY_CHANGE_LAST_ACCESS is left out
        DWORD notifyFilter = 0;
        if ( options.watchForFileRenames || options.watchForFileCreation || options.watchForFileDeletion )
            notifyFilter |= FILE_NOTIFY_CHANGE_FILE_NAME;
        if ( options.watchForFileModifications )
            notifyFilter |= FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_ATTRIBUTES | FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_CREATION | FILE_NOTIFY_CHANGE_SECURITY;
        if ( options.watchForDirRenames || options.watchForDirCreation || options.watchForDirDeletion )
            notifyFilter |= FILE_NOTIFY_CHANGE_DIR_NAME;
        if ( options.watchForDirModifications )
            notifyFilter |= FILE_NOTIFY_CHANGE_ATTRIBUTES | FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SECURITY;

        // Without the dir names a dir that is gone cannot be told from a file without the extended information
        if ( 0 != notifyFilter && options.watchSubTree )
            notifyFilter |= FILE_NOTIFY_CHANGE_DIR_NAME;
        return notifyFilter;
    }

    bool RequestDirChangeNotifications( OverlappedIOCallbackObj& watchObj )
    {GUCEF_TRACE;

        // This call needs to be reissued after every completion.
        for ( ;; )
        {
            DWORD dwBytes = 0;
            BOOL success = FALSE;
            if ( watchObj.useExtendedInfo && GUCEF_NULL != m_readDirectoryChangesExW )
            {
                success = m_readDirectoryChangesExW( watchObj.dirHandle                                 ,
                                                     &watchObj.notifyBuffer[ 0 ]                        ,
                                                     (DWORD) watchObj.notifyBuffer.size()               ,
                                                     watchObj.watchOptions.watchSubTree ? TRUE : FALSE  ,
                                                     watchObj.notifyFilter                              ,
                                                     &dwBytes                                           ,
                                                     &watchObj.overlappedIO                             ,
                                                     GUCEF_NULL                                         ,
                                                     GUCEF_READ_DIRECTORY_NOTIFY_EXTENDED_INFORMATION   );
            }
            else
            {
                watchObj.useExtendedInfo = false;
                success = ::ReadDirectoryChangesW( watchObj.dirHandle,                                // handle to directory
                                                   &watchObj.notifyBuffer[ 0 ],                       // read results buffer
                                                   (DWORD) watchObj.notifyBuffer.size(),              // length of buffer
                                                   watchObj.watchOptions.watchSubTree ? TRUE : FALSE, // monitoring option
                                                   watchObj.notifyFilter,                             // filter conditions
                                                   &dwBytes,                                          // not used with overlapped I/O
                                                   &watchObj.overlappedIO,                            // overlapped buffer
                                                   GUCEF_NULL );                                      // completion routine, a waitable event is used instead
            }

            if ( TRUE == success )
            {
                watchObj.requestPending = true;
                return true;
            }

            DWORD error = ::GetLastError();
            if ( ERROR_INVALID_PARAMETER == error && watchObj.notifyBuffer.size() > GUCEF_DIRWATCH_DEFAULT_BUFFER_SIZE )
            {
                // Dirs on a network share take no buffer larger than 64 KB
                watchObj.notifyBuffer.resize( GUCEF_DIRWATCH_DEFAULT_BUFFER_SIZE );
                continue;
            }
            if ( watchObj.useExtendedInfo && ( ERROR_INVALID_PARAMETER == error || ERROR_INVALID_FUNCTION == error || ERROR_NOT_SUPPORTED == error ) )
            {
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:RequestDirChangeNotifications: The file system of dir \"" + watchObj.dirPath + "\" gives no extended change information" );
                watchObj.useExtendedInfo = false;
                continue;
            }

            watchObj.requestPending = false;
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:RequestDirChangeNotifications: Failed to set change notification watch for dir \"" + watchObj.dirPath + "\". ErrorCode=" + CORE::UInt32ToString( error ) );
            return false;
        }
    }

    static HANDLE OpenDirHandle( const std::wstring& dirPathW )
    {GUCEF_TRACE;

        return ::CreateFileW( dirPathW.c_str(),
                              FILE_LIST_DIRECTORY,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              GUCEF_NULL,
                              OPEN_EXISTING,
                              FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED,
                              GUCEF_NULL );
    }

    /** Ends the request that is with Windows and closes the handle: Windows no longer uses the buffer when this returns */
    static void CloseWatch( OverlappedIOCallbackObj& watchObj )
    {GUCEF_TRACE;

        if ( INVALID_HANDLE_VALUE == watchObj.dirHandle || GUCEF_NULL == watchObj.dirHandle )
            return;

        if ( watchObj.requestPending )
        {
            ::CancelIoEx( watchObj.dirHandle, &watchObj.overlappedIO );
            DWORD bytes = 0;
            ::GetOverlappedResult( watchObj.dirHandle, &watchObj.overlappedIO, &bytes, TRUE );
            watchObj.requestPending = false;
        }
        ::CloseHandle( watchObj.dirHandle );
        watchObj.dirHandle = INVALID_HANDLE_VALUE;
    }

    bool AddDirToWatch( const CString& dirToWatch       ,
                        const CDirWatchOptions& options )
    {GUCEF_TRACE;

        if ( !DirExists( dirToWatch ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:AddDirToWatch: Unable to watch dir because it cannot be accessed or doesnt exist. Dir: " + dirToWatch );
            return false;
        }

        std::wstring dirToWatchW;
        if ( !Utf8toUtf16( ToUtf8String( dirToWatch ), dirToWatchW ) )
            return false;

        if ( m_dirsToWatch.find( dirToWatchW ) != m_dirsToWatch.end() )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:AddDirToWatch: Dir is already watched: " + dirToWatch );
            return false;
        }

        HANDLE dirHandle = OpenDirHandle( dirToWatchW );
        if ( INVALID_HANDLE_VALUE == dirHandle )
        {
            DWORD error = ::GetLastError();
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:AddDirToWatch: Failed to obtain watch handle for dir \"" + dirToWatch + "\". ErrorCode=" + CORE::UInt32ToString( error ) );
            return false;
        }

        OverlappedIOCallbackObj* watchObj = GUCEF_NEW OverlappedIOCallbackObj();
        watchObj->dirHandle = dirHandle;
        watchObj->dirPathW = dirToWatchW;
        watchObj->dirPath = dirToWatch;
        watchObj->notifyFilter = OptionsToNotifyFilter( options );
        watchObj->watchOptions = options;

        if ( RequestDirChangeNotifications( *watchObj ) )
        {
            m_dirsToWatch[ dirToWatchW ] = watchObj;
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:AddDirToWatch: Started watching dir: " + dirToWatch );
            m_osPollingTimer.SetEnabled( true );
            return true;
        }

        CloseWatch( *watchObj );
        GUCEF_DELETE watchObj;
        return false;
    }

    bool RemoveDirToWatch( const CString& dirToWatch )
    {GUCEF_TRACE;

        std::wstring dirToWatchW;
        if ( !Utf8toUtf16( ToUtf8String( dirToWatch ), dirToWatchW ) )
            return false;

        OverlappedIOCallbackObjMap::iterator i = m_dirsToWatch.find( dirToWatchW );
        if ( i != m_dirsToWatch.end() )
        {
            OverlappedIOCallbackObj* watchObj = (*i).second;
            CloseWatch( *watchObj );
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:RemoveDirToWatch: Stopped watching dir: " + watchObj->dirPath );
            GUCEF_DELETE watchObj;
            m_dirsToWatch.erase( i );

            if ( m_dirsToWatch.empty() )
                m_osPollingTimer.SetEnabled( false );
            return true;
        }
        return false;
    }

    bool RemoveAllWatches( void )
    {GUCEF_TRACE;

        m_osPollingTimer.SetEnabled( false );
        OverlappedIOCallbackObjMap::iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            OverlappedIOCallbackObj* watchObj = (*i).second;
            CloseWatch( *watchObj );
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:RemoveAllWatches: Stopped watching dir: " + watchObj->dirPath );
            GUCEF_DELETE watchObj;
            ++i;
        }
        m_dirsToWatch.clear();
        return true;
    }

    bool GetAllWatchedDirs( CString::StringSet& dirs ) const
    {GUCEF_TRACE;

        OverlappedIOCallbackObjMap::const_iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            dirs.insert( (*i).second->dirPath );
            ++i;
        }
        return true;
    }

    /** The name relative to the watched dir, with '/' as separator; a short (8.3) name of an existing item is made long */
    CString ToRelativeName( const OverlappedIOCallbackObj& watchObj, const WCHAR* name, DWORD nameLengthInBytes ) const
    {GUCEF_TRACE;

        std::wstring relNameW( name, nameLengthInBytes / sizeof(WCHAR) );

        // The maximum length of an 8.3 filename is twelve, including the dot
        std::wstring::size_type lastSep = relNameW.find_last_of( L"\\/" );
        std::wstring lastElement = std::wstring::npos == lastSep ? relNameW : relNameW.substr( lastSep+1 );
        if ( lastElement.size() <= 12 && std::wstring::npos != lastElement.find( L'~' ) )
        {
            std::wstring absPathW = watchObj.dirPathW;
            if ( !absPathW.empty() && L'\\' != absPathW[ absPathW.size()-1 ] && L'/' != absPathW[ absPathW.size()-1 ] )
                absPathW += L'\\';
            absPathW += relNameW;

            // Does not work for names that are gone
            WCHAR longPath[ MAX_PATH ];
            DWORD longPathLength = ::GetLongPathNameW( absPathW.c_str(), longPath, MAX_PATH );
            if ( longPathLength > 0 && longPathLength < MAX_PATH )
            {
                CString relName;
                if ( CDirectoryWatcherUtils::MakeRelativePath( watchObj.dirPath, ToUtf8String( std::wstring( longPath, longPathLength ) ), false, relName ) )
                    return relName;
            }
        }
        return CDirectoryWatcherUtils::NormalizeRelativePath( ToUtf8String( relNameW ) );
    }

    /** Whether the name is a dir, for a change without the extended information */
    bool IsDirWithoutExtendedInfo( const OverlappedIOCallbackObj& watchObj, const CString& relName, DWORD action ) const
    {GUCEF_TRACE;

        if ( FILE_ACTION_REMOVED != action && FILE_ACTION_RENAMED_OLD_NAME != action )
        {
            std::wstring relNameW;
            if ( Utf8toUtf16( ToUtf8String( relName ), relNameW ) )
            {
                std::wstring absPathW = watchObj.dirPathW;
                if ( !absPathW.empty() && L'\\' != absPathW[ absPathW.size()-1 ] && L'/' != absPathW[ absPathW.size()-1 ] )
                    absPathW += L'\\';
                absPathW += relNameW;

                DWORD attributes = ::GetFileAttributesW( absPathW.c_str() );
                if ( INVALID_FILE_ATTRIBUTES != attributes )
                    return 0 != ( attributes & FILE_ATTRIBUTE_DIRECTORY );
            }
        }
        return watchObj.knownDirs.find( relName ) != watchObj.knownDirs.end();
    }

    void AddChange( const OverlappedIOCallbackObj& watchObj, CDirectoryWatcherUtils::EChangeKind kind, const CString& name, const CString& oldName, TWatchChangeVector& changes )
    {GUCEF_TRACE;

        SWatchChange watchChange;
        watchChange.watchKey = watchObj.dirPathW;
        watchChange.change = SChange( kind, name, oldName );

        // Windows reports a write as several modifications in a row
        if ( CDirectoryWatcherUtils::CHANGE_FILE_MODIFIED == kind || CDirectoryWatcherUtils::CHANGE_DIR_MODIFIED == kind )
        {
            if ( !changes.empty() && changes.back().watchKey == watchChange.watchKey && changes.back().change == watchChange.change )
                return;
        }
        changes.push_back( watchChange );
    }

    /** A first half of a rename that got no second half: the name has left the watched tree */
    void FlushPendingRename( OverlappedIOCallbackObj& watchObj, TWatchChangeVector& changes )
    {GUCEF_TRACE;

        if ( !watchObj.hasPendingRenameOldName )
            return;
        watchObj.hasPendingRenameOldName = false;

        const CString oldName = watchObj.pendingRenameOldName;
        if ( watchObj.pendingRenameOldNameIsDir )
            watchObj.knownDirs.erase( oldName );
        if ( !CDirectoryWatcherUtils::IsInIgnoredDir( watchObj.watchOptions.ignoredDirs, oldName, watchObj.pendingRenameOldNameIsDir, false ) )
            AddChange( watchObj, watchObj.pendingRenameOldNameIsDir ? CDirectoryWatcherUtils::CHANGE_DIR_DELETED : CDirectoryWatcherUtils::CHANGE_FILE_DELETED, oldName, CString::Empty, changes );
    }

    /** Turns one completed result of Windows into changes; 'data' is a copy of it */
    void CollectChanges( OverlappedIOCallbackObj& watchObj, const GUCEF::vector< BYTE >& data, DWORD dataSize, bool extendedInfo, TWatchChangeVector& changes )
    {GUCEF_TRACE;

        const CString::StringSet& ignoredDirs = watchObj.watchOptions.ignoredDirs;
        DWORD offset = 0;
        for ( ;; )
        {
            DWORD action = 0;
            const WCHAR* name = GUCEF_NULL;
            DWORD nameLength = 0;
            DWORD nextEntryOffset = 0;
            bool isDir = false;

            if ( extendedInfo )
            {
                if ( offset + offsetof( SFileNotifyExtendedInformation, FileName ) > dataSize )
                    break;
                const SFileNotifyExtendedInformation* fni = reinterpret_cast< const SFileNotifyExtendedInformation* >( &data[ offset ] );
                action = fni->Action;
                name = fni->FileName;
                nameLength = fni->FileNameLength;
                nextEntryOffset = fni->NextEntryOffset;
                isDir = 0 != ( fni->FileAttributes & FILE_ATTRIBUTE_DIRECTORY );
                if ( offset + offsetof( SFileNotifyExtendedInformation, FileName ) + nameLength > dataSize )
                    break;
            }
            else
            {
                if ( offset + offsetof( FILE_NOTIFY_INFORMATION, FileName ) > dataSize )
                    break;
                const FILE_NOTIFY_INFORMATION* fni = reinterpret_cast< const FILE_NOTIFY_INFORMATION* >( &data[ offset ] );
                action = fni->Action;
                name = fni->FileName;
                nameLength = fni->FileNameLength;
                nextEntryOffset = fni->NextEntryOffset;
                if ( offset + offsetof( FILE_NOTIFY_INFORMATION, FileName ) + nameLength > dataSize )
                    break;
            }

            const CString relName = ToRelativeName( watchObj, name, nameLength );
            if ( !extendedInfo )
                isDir = IsDirWithoutExtendedInfo( watchObj, relName, action );

            // The first half of a rename is followed by the second half
            if ( FILE_ACTION_RENAMED_NEW_NAME != action )
                FlushPendingRename( watchObj, changes );

            const bool ignored = CDirectoryWatcherUtils::IsInIgnoredDir( ignoredDirs, relName, isDir, false );
            switch ( action )
            {
                case FILE_ACTION_ADDED :
                {
                    GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled FILE_ACTION_ADDED for: " + relName );
                    if ( isDir && !extendedInfo )
                        watchObj.knownDirs.insert( relName );
                    if ( !ignored )
                        AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_CREATED : CDirectoryWatcherUtils::CHANGE_FILE_CREATED, relName, CString::Empty, changes );
                    break;
                }
                case FILE_ACTION_REMOVED :
                {
                    GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled FILE_ACTION_REMOVED for: " + relName );
                    if ( isDir )
                        watchObj.knownDirs.erase( relName );
                    if ( !ignored )
                        AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_DELETED : CDirectoryWatcherUtils::CHANGE_FILE_DELETED, relName, CString::Empty, changes );
                    break;
                }
                case FILE_ACTION_MODIFIED :
                {
                    GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled FILE_ACTION_MODIFIED for: " + relName );
                    if ( !ignored )
                        AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_MODIFIED : CDirectoryWatcherUtils::CHANGE_FILE_MODIFIED, relName, CString::Empty, changes );
                    break;
                }
                case FILE_ACTION_RENAMED_OLD_NAME :
                {
                    GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled FILE_ACTION_RENAMED_OLD_NAME for: " + relName );
                    watchObj.hasPendingRenameOldName = true;
                    watchObj.pendingRenameOldName = relName;
                    watchObj.pendingRenameOldNameIsDir = isDir;
                    watchObj.pendingRenameCycle = m_cycle;
                    break;
                }
                case FILE_ACTION_RENAMED_NEW_NAME :
                {
                    GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled FILE_ACTION_RENAMED_NEW_NAME for: " + relName );
                    if ( isDir && !extendedInfo )
                        watchObj.knownDirs.insert( relName );

                    if ( !watchObj.hasPendingRenameOldName )
                    {
                        if ( !ignored )
                            AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_CREATED : CDirectoryWatcherUtils::CHANGE_FILE_CREATED, relName, CString::Empty, changes );
                        break;
                    }

                    watchObj.hasPendingRenameOldName = false;
                    const CString oldName = watchObj.pendingRenameOldName;
                    if ( watchObj.pendingRenameOldNameIsDir )
                        watchObj.knownDirs.erase( oldName );
                    const bool oldIgnored = CDirectoryWatcherUtils::IsInIgnoredDir( ignoredDirs, oldName, isDir, false );

                    // A rename into or out of an ignored dir is, for the receiver, a creation or a deletion
                    if ( oldIgnored && !ignored )
                        AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_CREATED : CDirectoryWatcherUtils::CHANGE_FILE_CREATED, relName, CString::Empty, changes );
                    else
                    if ( !oldIgnored && ignored )
                        AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_DELETED : CDirectoryWatcherUtils::CHANGE_FILE_DELETED, oldName, CString::Empty, changes );
                    else
                    if ( !oldIgnored && !ignored )
                        AddChange( watchObj, isDir ? CDirectoryWatcherUtils::CHANGE_DIR_RENAMED : CDirectoryWatcherUtils::CHANGE_FILE_RENAMED, relName, oldName, changes );
                    break;
                }
                default:
                    break;
            }

            if ( 0 == nextEntryOffset )
                break;
            offset += nextEntryOffset;
        }
    }

    /** Opens the watch again with a buffer twice as large: the buffer Windows keeps has the size of the first request on a handle */
    void ReopenWithLargerBuffer( OverlappedIOCallbackObj& watchObj )
    {GUCEF_TRACE;

        if ( watchObj.notifyBuffer.size() >= GUCEF_DIRWATCH_MAX_BUFFER_SIZE )
        {
            RequestDirChangeNotifications( watchObj );
            return;
        }

        HANDLE newHandle = OpenDirHandle( watchObj.dirPathW );
        if ( INVALID_HANDLE_VALUE == newHandle )
        {
            RequestDirChangeNotifications( watchObj );
            return;
        }

        CloseWatch( watchObj );
        watchObj.dirHandle = newHandle;
        watchObj.notifyBuffer.resize( watchObj.notifyBuffer.size() * 2 );
        GUCEF_WARNING_LOG( LOGLEVEL_IMPORTANT, "OSSpecificDirectoryWatcher: The watch of dir \"" + watchObj.dirPath + "\" continues with a buffer of " +
            CORE::UInt32ToString( (UInt32) watchObj.notifyBuffer.size() ) + " bytes" );
        RequestDirChangeNotifications( watchObj );
    }

    void RegisterEventHandlers( void )
    {GUCEF_TRACE;

        TEventCallback callback( this, &OSSpecificDirectoryWatcher::OnDirWatchPollingCycle );
        SubscribeTo( &m_osPollingTimer              ,
                     CORE::CTimer::TimerUpdateEvent ,
                     callback                       );
    }

    void OnDirWatchPollingCycle( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        ++m_cycle;

        // The changes of all watches are collected first: the observers may add and remove watches when they are told
        TWatchChangeVector changes;

        OverlappedIOCallbackObjMap::iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            OverlappedIOCallbackObj& watchObj = *(*i).second;
            ++i;

            // A watch whose request failed (its dir is gone, for one) gets no more changes
            if ( !watchObj.requestPending )
                continue;

            DWORD waitResult = ::WaitForSingleObject( watchObj.overlappedIO.hEvent, 0 );
            if ( WAIT_OBJECT_0 != waitResult )
            {
                if ( watchObj.hasPendingRenameOldName && watchObj.pendingRenameCycle < m_cycle )
                    FlushPendingRename( watchObj, changes );
                continue;
            }

            DWORD numberOfBytesTransferred = 0;
            BOOL completed = ::GetOverlappedResult( watchObj.dirHandle, &watchObj.overlappedIO, &numberOfBytesTransferred, FALSE );
            DWORD error = TRUE == completed ? ERROR_SUCCESS : ::GetLastError();
            if ( ERROR_IO_INCOMPLETE == error )
                continue;
            watchObj.requestPending = false;

            if ( TRUE == completed && 0 != numberOfBytesTransferred )
            {
                // The buffer is copied so that the next request can be with Windows while the changes are read
                const bool extendedInfo = watchObj.useExtendedInfo;
                GUCEF::vector< BYTE > data( watchObj.notifyBuffer.begin(), watchObj.notifyBuffer.begin() + numberOfBytesTransferred );
                RequestDirChangeNotifications( watchObj );
                CollectChanges( watchObj, data, numberOfBytesTransferred, extendedInfo, changes );
            }
            else
            if ( TRUE == completed || ERROR_NOTIFY_ENUM_DIR == error )
            {
                // A result without changes, or ERROR_NOTIFY_ENUM_DIR: Windows could not keep all the changes
                GUCEF_WARNING_LOG( LOGLEVEL_IMPORTANT, "OSSpecificDirectoryWatcher: Windows could not keep all the change notifications of dir \"" + watchObj.dirPath +
                    "\" (buffer of " + CORE::UInt32ToString( (UInt32) watchObj.notifyBuffer.size() ) + " bytes). Event notifications have been lost, the dir needs a rescan" );

                watchObj.hasPendingRenameOldName = false;
                ReopenWithLargerBuffer( watchObj );

                SWatchChange watchChange;
                watchChange.watchKey = watchObj.dirPathW;
                watchChange.change = SChange( CDirectoryWatcherUtils::CHANGE_RESCAN_NEEDED, watchObj.dirPath );
                changes.push_back( watchChange );
            }
            else
            {
                // ERROR_ACCESS_DENIED is what Windows gives when the watched dir itself is deleted
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher: Getting the change notifications of dir \"" + watchObj.dirPath + "\" failed. ErrorCode=" + CORE::UInt32ToString( error ) );
                if ( ERROR_ACCESS_DENIED != error && ERROR_OPERATION_ABORTED != error )
                    RequestDirChangeNotifications( watchObj );
            }
        }

        for ( size_t c=0; c<changes.size(); ++c )
        {
            OverlappedIOCallbackObjMap::iterator n = m_dirsToWatch.find( changes[ c ].watchKey );
            if ( n == m_dirsToWatch.end() )
                continue;   // watch removed in the meantime

            CEvent changeEventId;
            CICloneable* changeEventData = GUCEF_NULL;
            if ( CDirectoryWatcherUtils::ChangeToEvent( (*n).second->watchOptions, changes[ c ].change, changeEventId, changeEventData ) )
            {
                if ( CDirectoryWatcherUtils::CHANGE_RESCAN_NEEDED == changes[ c ].change.kind )
                {
                    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher: Dir \"" + changes[ c ].change.name + "\" needs a rescan" );
                }

                bool notifyMore = m_wrapper->NotifyObservers( changeEventId, changeEventData );
                GUCEF_DELETE changeEventData;
                if ( !notifyMore )
                    return;
            }
        }
    }

    void Init( void )
    {GUCEF_TRACE;

        // ReadDirectoryChangesExW() is there from Windows 10 version 1709 onwards
        HMODULE kernel32 = ::GetModuleHandleW( L"kernel32.dll" );
        if ( GUCEF_NULL != kernel32 )
            m_readDirectoryChangesExW = (TReadDirectoryChangesExWFunc) ::GetProcAddress( kernel32, "ReadDirectoryChangesExW" );

        RegisterEventHandlers();
        m_osPollingTimer.SetInterval( GUCEF_DIRWATCH_POLLING_INTERVAL_IN_MS );
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper )
        : m_osPollingTimer()
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_readDirectoryChangesExW( GUCEF_NULL )
        , m_cycle( 0 )
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper ,
                                PulseGeneratorPtr pulseGenerator     )
        : m_osPollingTimer( pulseGenerator )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_readDirectoryChangesExW( GUCEF_NULL )
        , m_cycle( 0 )
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( const OSSpecificDirectoryWatcher& src ,
                                CFileSystemDirectoryWatcher* wrapper  )
        : m_osPollingTimer( src.m_osPollingTimer )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_readDirectoryChangesExW( GUCEF_NULL )
        , m_cycle( 0 )
    {GUCEF_TRACE;

        Init();
        OverlappedIOCallbackObjMap::const_iterator i = src.m_dirsToWatch.begin();
        while ( i != src.m_dirsToWatch.end() )
        {
            const OverlappedIOCallbackObj& watchObj = *(*i).second;
            AddDirToWatch( watchObj.dirPath, watchObj.watchOptions );
            ++i;
        }
    }

    ~OSSpecificDirectoryWatcher()
    {GUCEF_TRACE;

        RemoveAllWatches();
    }
};

/*-------------------------------------------------------------------------*/

#elif defined( GUCEF_CORE_DIRWATCHER_USE_INOTIFY )

/*-------------------------------------------------------------------------*/

#define INOTIFY_EVENT_SIZE                  ( sizeof (struct inotify_event) )
#define INOTIFY_EVENT_BUF_LEN               ( 64 * ( INOTIFY_EVENT_SIZE + PATH_MAX + 1 ) )
#define INOTIFY_POLLING_INTERVAL_IN_MS      25

/**
 *  inotify watches a single directory, not a tree. For a watch with the option watchSubTree a watch is placed on every
 *  directory of the tree, and one on each directory that appears in it later. The names in the events are then paths
 *  relative to the watched directory, with '/' as separator, as on the other platforms.
 *  Opening or reading a file is not a modification: only writes, closes after a write and attribute changes are.
 *  A rename is reported when both halves of it are seen. A name that moves out of the tree is reported as deleted, a
 *  name that moves in from outside the tree as created.
 */
class GUCEF_HIDDEN OSSpecificDirectoryWatcher : public CObserver
{
    public:

    typedef CTEventHandlerFunctor< OSSpecificDirectoryWatcher > TEventCallback;
    typedef CIDirectoryWatcher::CDirWatchOptions CDirWatchOptions;

    class GUCEF_HIDDEN WatchEntry
    {
        public:
        CDirWatchOptions m_options;
        std::string m_absPath;      // the dir this watch is on
        std::string m_relPath;      // that dir relative to the watched root dir, empty for the root dir itself
        Int32 m_rootWd;             // the watch descriptor of the watched root dir

        WatchEntry( void )
            : m_options()
            , m_absPath()
            , m_relPath()
            , m_rootWd( -1 )
        {GUCEF_TRACE;
        }
    };
    typedef GUCEF::map< Int32, WatchEntry > TWatchEntryMap;
    typedef GUCEF::map< std::string, Int32 > TWatchDescriptorMap;

    class GUCEF_HIDDEN WatchCookieEntry
    {
        public:
        Int32 m_wd;
        bool m_isDir;
        std::string m_eventItemName;    // relative to the watched root dir
        UInt32 m_cycle;                 // the polling cycle the entry was made in

        WatchCookieEntry( void )
            : m_wd( -1 )
            , m_isDir( false )
            , m_eventItemName()
            , m_cycle( 0 )
        {GUCEF_TRACE;
        }
    };
    typedef GUCEF::map< UInt32, WatchCookieEntry > TWatchCookieEntryMap;

    CTimer m_osPollingTimer;
    CFileSystemDirectoryWatcher* m_wrapper;
    TWatchEntryMap m_dirsToWatch;
    TWatchDescriptorMap m_wdLookupMap;
    TWatchCookieEntryMap m_watchCookieMap;
    int m_inotify_fd;
    CDynamicBuffer m_notifyEventBuffer;
    struct timeval m_select_timeout;
    UInt32 m_cycle;
    GUCEF::set< std::string > m_rescansNeeded;     // absolute paths of dirs below which changes may have been missed, told in the polling cycle
    bool m_watchLimitLogged;

    uint32_t OptionsToNotifyFilter( const CDirWatchOptions& options ) const
    {GUCEF_TRACE;

        uint32_t notifyFilter = 0;
        if ( options.watchForFileCreation || options.watchForDirCreation )
            notifyFilter |= IN_CREATE;
        if ( options.watchForFileDeletion || options.watchForDirDeletion )
            notifyFilter |= IN_DELETE | IN_DELETE_SELF;
        if ( options.watchForFileRenames || options.watchForDirRenames )
            notifyFilter |= IN_MOVE_SELF | IN_MOVED_FROM | IN_MOVED_TO;
        if ( options.watchForFileModifications || options.watchForDirModifications )
            notifyFilter |= IN_ATTRIB | IN_CLOSE_WRITE | IN_MODIFY;

        // Keeping up with the directories of a tree takes the events of the directories appearing and going
        if ( options.watchSubTree )
            notifyFilter |= IN_CREATE | IN_DELETE | IN_DELETE_SELF | IN_MOVE_SELF | IN_MOVED_FROM | IN_MOVED_TO;
        return notifyFilter;
    }

    static std::string JoinRelPath( const std::string& relPath, const std::string& name )
    {GUCEF_TRACE;

        if ( relPath.empty() )
            return name;
        return relPath + "/" + name;
    }

    static CUtf8String U( const std::string& text )
    {
        return CUtf8String( text.c_str() );
    }

    void RegisterEventHandlers( void )
    {GUCEF_TRACE;

        TEventCallback callback( this, &OSSpecificDirectoryWatcher::OnDirWatchPollingCycle );
        SubscribeTo( &m_osPollingTimer              ,
                     CORE::CTimer::TimerUpdateEvent ,
                     callback                       );
    }

    /** The names of the subdirs and files of a dir; symbolic links are not followed */
    static void ListDir( const std::string& absPath, GUCEF::vector< std::string >& subDirs, GUCEF::vector< std::string >& files )
    {GUCEF_TRACE;

        DIR* dir = opendir( absPath.c_str() );
        if ( GUCEF_NULL == dir )
            return;
        struct dirent* entry = GUCEF_NULL;
        while ( GUCEF_NULL != ( entry = readdir( dir ) ) )
        {
            if ( 0 == strcmp( entry->d_name, "." ) || 0 == strcmp( entry->d_name, ".." ) )
                continue;

            std::string childPath = absPath + "/" + entry->d_name;
            struct stat info;
            if ( 0 != lstat( childPath.c_str(), &info ) )
                continue;
            if ( S_ISDIR( info.st_mode ) )
                subDirs.push_back( entry->d_name );
            else
                files.push_back( entry->d_name );
        }
        closedir( dir );
    }

    static bool IsDirIgnored( const CDirWatchOptions& options, const std::string& name, const std::string& relPath )
    {GUCEF_TRACE;

        if ( options.ignoredDirs.empty() )
            return false;
        return options.ignoredDirs.find( CString( name.c_str() ) ) != options.ignoredDirs.end() ||
               options.ignoredDirs.find( CString( relPath.c_str() ) ) != options.ignoredDirs.end();
    }

    /**
     *  Notes that changes below the dir may be missed. The observers are told in the polling cycle, not from within the
     *  placing of watches, so that they are never called while this watcher is changing its own state.
     */
    void NoteRescanNeeded( const std::string& absPath )
    {GUCEF_TRACE;

        m_rescansNeeded.insert( absPath );
    }

    /** Whether the observers can be notified further */
    bool NotifyRescansNeeded( void )
    {GUCEF_TRACE;

        while ( !m_rescansNeeded.empty() )
        {
            std::string absPath = *m_rescansNeeded.begin();
            m_rescansNeeded.erase( m_rescansNeeded.begin() );

            CIDirectoryWatcher::TRescanNeededEventData eData( U( absPath ) );
            if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::RescanNeededEvent, &eData ) )
                return false;
        }
        return true;
    }

    void LogFailedWatch( const std::string& absPath, int errorCode, bool isRoot )
    {GUCEF_TRACE;

        if ( ENOSPC == errorCode )
        {
            // Once per run of failures: a tree larger than the limit would log every dir of it
            if ( !m_watchLimitLogged )
            {
                m_watchLimitLogged = true;
                GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "OSSpecificDirectoryWatcher: Unable to watch dir \"" + CString( absPath.c_str() ) +
                    "\" and possibly others: the limit of inotify watches (fs.inotify.max_user_watches) is reached. Changes in the dirs that are not watched are not reported" );
            }
            return;
        }
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher: Unable to watch " + CString( isRoot ? "the dir \"" : "the sub dir \"" ) + CString( absPath.c_str() ) +
            "\": " + CString( strerror( errorCode ) ) + " (errno " + Int32ToString( errorCode ) + ")" + CString( isRoot ? "" : ". Changes in it are not reported" ) );
    }

    /**
     *  Places a watch on the dir and, with the option for it, on all dirs below it.
     *  With 'reportExisting' what is in the dirs already is reported as created: it may have been made
     *  before the watch was there.
     *  A dir below the root that cannot be watched is noted as needing a rescan (RescanNeededEvent): what changes in it is not reported.
     *  Returns the watch descriptor of the dir, -1 when it cannot be watched
     */
    Int32 AddWatchOnDirTree( const std::string& absPath, const std::string& relPath, Int32 rootWd, const CDirWatchOptions& options, bool reportExisting, bool isRoot )
    {GUCEF_TRACE;

        // A dir below the root is watched as the dir it was found as: not through a symbolic link that replaced it in the meantime
        uint32_t mask = OptionsToNotifyFilter( options ) | IN_ONLYDIR;
        if ( !isRoot )
            mask |= IN_DONT_FOLLOW;

        int watchDescriptor = inotify_add_watch( m_inotify_fd, absPath.c_str(), mask );
        if ( -1 == watchDescriptor )
        {
            const int errorCode = errno;
            LogFailedWatch( absPath, errorCode, isRoot );

            // A dir that went in the meantime has nothing to miss: its going is reported by the dir above it
            if ( !isRoot && ENOENT != errorCode && ENOTDIR != errorCode )
                NoteRescanNeeded( absPath );
            return -1;
        }
        m_watchLimitLogged = false;

        WatchEntry& entry = m_dirsToWatch[ watchDescriptor ];
        entry.m_options = options;
        entry.m_absPath = absPath;
        entry.m_relPath = relPath;
        entry.m_rootWd = isRoot ? watchDescriptor : rootWd;
        rootWd = entry.m_rootWd;

        if ( !options.watchSubTree )
            return watchDescriptor;

        GUCEF::vector< std::string > subDirs;
        GUCEF::vector< std::string > files;
        ListDir( absPath, subDirs, files );

        if ( reportExisting && options.watchForFileCreation )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                CIDirectoryWatcher::TFileCreatedEventData eData( U( JoinRelPath( relPath, files[ i ] ) ) );
                m_wrapper->NotifyObservers( CIDirectoryWatcher::FileCreatedEvent, &eData );
            }
        }
        for ( size_t i=0; i<subDirs.size(); ++i )
        {
            std::string subRelPath = JoinRelPath( relPath, subDirs[ i ] );
            if ( IsDirIgnored( options, subDirs[ i ], subRelPath ) )
                continue;
            if ( reportExisting && options.watchForDirCreation )
            {
                CIDirectoryWatcher::TDirCreatedEventData eData( U( subRelPath ) );
                m_wrapper->NotifyObservers( CIDirectoryWatcher::DirCreatedEvent, &eData );
            }
            AddWatchOnDirTree( absPath + "/" + subDirs[ i ], subRelPath, rootWd, options, reportExisting, false );
        }
        return watchDescriptor;
    }

    /** Removes the watches on the dirs of a root dir that are at or below the relative path; the root dir itself stays when 'relPath' is empty */
    void RemoveWatchesBelow( Int32 rootWd, const std::string& relPath )
    {GUCEF_TRACE;

        std::string prefix = relPath + "/";
        TWatchEntryMap::iterator n = m_dirsToWatch.begin();
        while ( n != m_dirsToWatch.end() )
        {
            WatchEntry& entry = (*n).second;
            const bool isBelow = entry.m_rootWd == rootWd && !entry.m_relPath.empty() &&
                                 ( entry.m_relPath == relPath || 0 == entry.m_relPath.compare( 0, prefix.size(), prefix ) );
            if ( isBelow )
            {
                inotify_rm_watch( m_inotify_fd, (*n).first );
                m_dirsToWatch.erase( n++ );
            }
            else
                ++n;
        }
    }

    bool AddDirToWatch( const CString& dirToWatch       ,
                        const CDirWatchOptions& options )
    {GUCEF_TRACE;

        if ( -1 == m_inotify_fd )
            return false;

        std::string utfDirToWatch = ToUtf8String( dirToWatch ).C_String();
        while ( utfDirToWatch.size() > 1 && '/' == utfDirToWatch[ utfDirToWatch.size()-1 ] )
            utfDirToWatch.erase( utfDirToWatch.size()-1 );

        // The sub dirs that cannot be watched are reported with a RescanNeededEvent in the next polling cycle
        Int32 watchDescriptor = AddWatchOnDirTree( utfDirToWatch, std::string(), -1, options, false, true );
        if ( -1 != watchDescriptor )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "AddDirToWatch: Added watch of dir \"" + dirToWatch + "\"" );

            m_wdLookupMap[ utfDirToWatch ] = watchDescriptor;
            m_osPollingTimer.SetEnabled( true );
            return true;
        }
        else
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "AddDirToWatch: Failed to add watch to dir \"" + dirToWatch + "\"" );
            return false;
        }
    }

    bool RemoveDirToWatch( const CString& dirToWatch )
    {GUCEF_TRACE;

        if ( -1 == m_inotify_fd )
            return false;

        std::string utfDirToWatch = ToUtf8String( dirToWatch ).C_String();
        while ( utfDirToWatch.size() > 1 && '/' == utfDirToWatch[ utfDirToWatch.size()-1 ] )
            utfDirToWatch.erase( utfDirToWatch.size()-1 );

        TWatchDescriptorMap::iterator i = m_wdLookupMap.find( utfDirToWatch );
        if ( i != m_wdLookupMap.end() )
        {
            const Int32 rootWd = (*i).second;
            RemoveWatchesBelow( rootWd, std::string() );
            m_wdLookupMap.erase( i );

            TWatchEntryMap::iterator n = m_dirsToWatch.find( rootWd );
            if ( n != m_dirsToWatch.end() )
            {
                int failed = inotify_rm_watch( m_inotify_fd, (*n).first );
                m_dirsToWatch.erase( n );
                if ( 0 == failed )
                {
                    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "RemoveDirToWatch: Removed watch of dir \"" + dirToWatch + "\"" );

                    if ( m_dirsToWatch.empty() )
                        m_osPollingTimer.SetEnabled( false );

                    return true;
                }
                else
                {
                    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "RemoveDirToWatch: Failed to remove watch of dir \"" + dirToWatch + "\"" );
                }
            }
            else
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "RemoveDirToWatch: Request to remove watch of dir \"" + dirToWatch + "\" but we did not the watch entry for the watch descriptor" );
            }
        }
        else
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "RemoveDirToWatch: Request to remove watch of dir \"" + dirToWatch + "\" but we did not have any such watch" );
        }
        return false;
    }

    bool RemoveAllWatches( void )
    {GUCEF_TRACE;

        if ( -1 == m_inotify_fd )
            return false;

        m_osPollingTimer.SetEnabled( false );

        int failCount = 0;
        TWatchEntryMap::iterator n = m_dirsToWatch.begin();
        while ( n != m_dirsToWatch.end() )
        {
            int failed = inotify_rm_watch( m_inotify_fd, (*n).first );
            if ( 0 != failed && EINVAL != errno )
            {
                ++failCount;
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "RemoveAllWatches: Failed to remove watch of dir \"" + CString( (*n).second.m_absPath.c_str() ) + "\"" );
            }
            else
            {
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "RemoveAllWatches: Removed watch of dir \"" + CString( (*n).second.m_absPath.c_str() ) + "\"" );
            }
            ++n;
        }

        m_wdLookupMap.clear();
        m_dirsToWatch.clear();
        m_watchCookieMap.clear();
        m_rescansNeeded.clear();
        m_watchLimitLogged = false;

        return 0 == failCount;
    }

    bool GetAllWatchedDirs( CString::StringSet& dirs ) const
    {GUCEF_TRACE;

        TWatchDescriptorMap::const_iterator i = m_wdLookupMap.begin();
        while ( i != m_wdLookupMap.end() )
        {
            const std::string& watchedDir = (*i).first;
            dirs.insert( CString( watchedDir.c_str() ) );
            ++i;
        }
        return true;
    }

    /** Whether the observers can be notified further */
    bool NotifyCreated( const WatchEntry& watchObj, bool isDir, const std::string& relName )
    {GUCEF_TRACE;

        if ( isDir )
        {
            if ( watchObj.m_options.watchForDirCreation )
            {
                CIDirectoryWatcher::TDirCreatedEventData eData( U( relName ) );
                return m_wrapper->NotifyObservers( CIDirectoryWatcher::DirCreatedEvent, &eData );
            }
        }
        else
        if ( watchObj.m_options.watchForFileCreation )
        {
            CIDirectoryWatcher::TFileCreatedEventData eData( U( relName ) );
            return m_wrapper->NotifyObservers( CIDirectoryWatcher::FileCreatedEvent, &eData );
        }
        return true;
    }

    bool NotifyDeleted( const WatchEntry& watchObj, bool isDir, const std::string& relName )
    {GUCEF_TRACE;

        if ( isDir )
        {
            if ( watchObj.m_options.watchForDirDeletion )
            {
                CIDirectoryWatcher::TDirDeletedEventData eData( U( relName ) );
                return m_wrapper->NotifyObservers( CIDirectoryWatcher::DirDeletedEvent, &eData );
            }
        }
        else
        if ( watchObj.m_options.watchForFileDeletion )
        {
            CIDirectoryWatcher::TFileDeletedEventData eData( U( relName ) );
            return m_wrapper->NotifyObservers( CIDirectoryWatcher::FileDeletedEvent, &eData );
        }
        return true;
    }

    /** The names that were moved away from and never seen arriving have left the watched tree */
    void FlushUnpairedMoves( void )
    {GUCEF_TRACE;

        TWatchCookieEntryMap::iterator k = m_watchCookieMap.begin();
        while ( k != m_watchCookieMap.end() )
        {
            WatchCookieEntry cookieEntry = (*k).second;
            if ( cookieEntry.m_cycle + 1 < m_cycle )
            {
                m_watchCookieMap.erase( k++ );
                TWatchEntryMap::iterator n = m_dirsToWatch.find( cookieEntry.m_wd );
                if ( n != m_dirsToWatch.end() )
                {
                    if ( cookieEntry.m_isDir )
                        RemoveWatchesBelow( (*n).second.m_rootWd, cookieEntry.m_eventItemName );
                    if ( !NotifyDeleted( (*n).second, cookieEntry.m_isDir, cookieEntry.m_eventItemName ) )
                        return;
                }
            }
            else
                ++k;
        }
    }

    void OnDirWatchPollingCycle( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        ++m_cycle;

        fd_set rfds;
        FD_ZERO( &rfds );
        FD_SET( m_inotify_fd, &rfds );

        int selectResult = select( m_inotify_fd + 1, &rfds, GUCEF_NULL, GUCEF_NULL, &m_select_timeout );
        if ( selectResult == -1 )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:OnDirWatchPollingCycle: select() failed" );
            return;
        }

        if ( 0 == FD_ISSET( m_inotify_fd, &rfds ) )
        {
            if ( !NotifyRescansNeeded() )
                return;
            FlushUnpairedMoves();
            return; // nothing to do
        }

        int totalBytes = read( m_inotify_fd, m_notifyEventBuffer.GetBufferPtr(), INOTIFY_EVENT_BUF_LEN );
        if ( totalBytes < 0 )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:OnDirWatchPollingCycle: Failed to read inotify event messages" );
            return;
        }
        m_notifyEventBuffer.SetDataSize( (UInt32) totalBytes );

        int byteOffset=0;
        while ( byteOffset < totalBytes )
        {
            struct inotify_event* event = (struct inotify_event*) m_notifyEventBuffer.GetBufferPtr( (UInt32) byteOffset );

            // Advance by structure header plus variable payload bytes to the next message header
            byteOffset += INOTIFY_EVENT_SIZE + event->len;

            if ( event->mask & IN_Q_OVERFLOW )
            {
                // The queue is shared by all watches: any watched dir may have lost events
                GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "OSSpecificDirectoryWatcher: OS Signaled IN_Q_OVERFLOW, events have been lost (fs.inotify.max_queued_events). The watched dirs need a rescan" );
                TWatchDescriptorMap::const_iterator w = m_wdLookupMap.begin();
                while ( w != m_wdLookupMap.end() )
                {
                    NoteRescanNeeded( (*w).first );
                    ++w;
                }
                continue;
            }

            TWatchEntryMap::iterator n = m_dirsToWatch.find( event->wd );
            if ( n == m_dirsToWatch.end() )
                continue;

            if ( event->mask & IN_IGNORED )
            {
                // The watch is gone, the OS removed it because the dir is gone
                const Int32 goneWd = (*n).first;
                if ( (*n).second.m_rootWd == goneWd )
                {
                    TWatchDescriptorMap::iterator w = m_wdLookupMap.begin();
                    while ( w != m_wdLookupMap.end() )
                    {
                        if ( (*w).second == goneWd )
                            m_wdLookupMap.erase( w++ );
                        else
                            ++w;
                    }
                }
                m_dirsToWatch.erase( n );
                continue;
            }

            // Events about the watched dir itself have no name: the dir above it reports it by name
            if ( 0 == event->len )
                continue;

            WatchEntry watchObj = (*n).second;
            const bool isDir = 0 != ( event->mask & IN_ISDIR );
            const std::string utf8Name = event->name;
            const std::string relName = JoinRelPath( watchObj.m_relPath, utf8Name );

            if ( event->mask & IN_CREATE )
            {
                GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled IN_CREATE for: " + CString( relName.c_str() ) );

                if ( isDir && IsDirIgnored( watchObj.m_options, utf8Name, relName ) )
                    continue;
                if ( isDir && watchObj.m_options.watchSubTree )
                    AddWatchOnDirTree( watchObj.m_absPath + "/" + utf8Name, relName, watchObj.m_rootWd, watchObj.m_options, true, false );
                if ( !NotifyCreated( watchObj, isDir, relName ) ) return;
            }
            else
            if ( event->mask & IN_DELETE )
            {
                GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled IN_DELETE for: " + CString( relName.c_str() ) );

                if ( isDir )
                    RemoveWatchesBelow( watchObj.m_rootWd, relName );
                if ( !NotifyDeleted( watchObj, isDir, relName ) ) return;
            }
            else
            if ( event->mask & ( IN_MODIFY | IN_ATTRIB | IN_CLOSE_WRITE ) )
            {
                GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled IN_MODIFY or IN_ATTRIB or IN_CLOSE_WRITE for: " + CString( relName.c_str() ) );

                if ( isDir )
                {
                    if ( watchObj.m_options.watchForDirModifications )
                    {
                        CIDirectoryWatcher::TDirModifiedEventData eData( U( relName ) );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::DirModifiedEvent, &eData ) ) return;
                    }
                }
                else
                if ( watchObj.m_options.watchForFileModifications )
                {
                    CIDirectoryWatcher::TFileModifiedEventData eData( U( relName ) );
                    if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::FileModifiedEvent, &eData ) ) return;
                }
            }
            else
            if ( event->mask & IN_MOVED_FROM )
            {
                GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled IN_MOVED_FROM for: " + CString( relName.c_str() ) );

                WatchCookieEntry& cookieEntry = m_watchCookieMap[ event->cookie ];
                cookieEntry.m_wd = event->wd;
                cookieEntry.m_isDir = isDir;
                cookieEntry.m_eventItemName = relName;
                cookieEntry.m_cycle = m_cycle;

                // The watches of a moved dir are on the old names, they are placed again at the new name
                if ( isDir )
                    RemoveWatchesBelow( watchObj.m_rootWd, relName );
            }
            else
            if ( event->mask & IN_MOVED_TO )
            {
                GUCEF_SYSTEM_LOG( LOGLEVEL_BELOW_NORMAL, "OSSpecificDirectoryWatcher: OS Signaled IN_MOVED_TO for: " + CString( relName.c_str() ) );

                TWatchCookieEntryMap::iterator k = m_watchCookieMap.find( event->cookie );
                const bool isRename = k != m_watchCookieMap.end();
                const std::string oldName = isRename ? (*k).second.m_eventItemName : std::string();
                if ( isRename )
                    m_watchCookieMap.erase( k );

                if ( isDir && IsDirIgnored( watchObj.m_options, utf8Name, relName ) )
                    continue;
                if ( isDir && watchObj.m_options.watchSubTree )
                    AddWatchOnDirTree( watchObj.m_absPath + "/" + utf8Name, relName, watchObj.m_rootWd, watchObj.m_options, !isRename, false );

                if ( isRename )
                {
                    if ( isDir )
                    {
                        if ( watchObj.m_options.watchForDirRenames )
                        {
                            CIDirectoryWatcher::TDirRenamedEventData eData;
                            eData.GetData().oldDirName = CString( oldName.c_str() );
                            eData.GetData().newDirName = CString( relName.c_str() );
                            if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::DirRenamedEvent, &eData ) ) return;
                        }
                    }
                    else
                    if ( watchObj.m_options.watchForFileRenames )
                    {
                        CIDirectoryWatcher::TFileRenamedEventData eData;
                        eData.GetData().oldFilename = CString( oldName.c_str() );
                        eData.GetData().newFilename = CString( relName.c_str() );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::FileRenamedEvent, &eData ) ) return;
                    }
                }
                else
                {
                    // moved in from outside the watched tree
                    if ( !NotifyCreated( watchObj, isDir, relName ) ) return;
                }
            }
        }

        if ( !NotifyRescansNeeded() )
            return;
        FlushUnpairedMoves();
    }

    bool Init( void )
    {
        RegisterEventHandlers();

        int fd = inotify_init();
        if ( fd < 0 )
            return false;
        m_inotify_fd = fd;

        if ( !m_notifyEventBuffer.SetBufferSize( INOTIFY_EVENT_BUF_LEN ) )
        {
            close( m_inotify_fd );
            m_inotify_fd = -1;
            return false;
        }

        m_select_timeout.tv_sec = 0;
        m_select_timeout.tv_usec = 0;
        m_osPollingTimer.SetInterval( INOTIFY_POLLING_INTERVAL_IN_MS );

        return true;
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper )
        : m_osPollingTimer()
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_wdLookupMap()
        , m_watchCookieMap()
        , m_inotify_fd( -1 )
        , m_cycle( 0 )
        , m_rescansNeeded()
        , m_watchLimitLogged( false )
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper ,
                                PulseGeneratorPtr pulseGenerator     )
        : m_osPollingTimer( pulseGenerator )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_wdLookupMap()
        , m_watchCookieMap()
        , m_inotify_fd( -1 )
        , m_cycle( 0 )
        , m_rescansNeeded()
        , m_watchLimitLogged( false )
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( const OSSpecificDirectoryWatcher& src ,
                                CFileSystemDirectoryWatcher* wrapper  )
        : m_osPollingTimer( src.m_osPollingTimer )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_wdLookupMap()
        , m_watchCookieMap()
        , m_inotify_fd( -1 )
        , m_cycle( 0 )
        , m_rescansNeeded()
        , m_watchLimitLogged( false )
    {GUCEF_TRACE;

        if ( Init() )
        {
            TWatchDescriptorMap::const_iterator i = src.m_wdLookupMap.begin();
            while ( i != src.m_wdLookupMap.end() )
            {
                Int32 watchDescriptor = (*i).second;
                TWatchEntryMap::const_iterator n = src.m_dirsToWatch.find( watchDescriptor );
                if ( n != src.m_dirsToWatch.end() )
                {
                    const WatchEntry& watchObj = (*n).second;
                    AddDirToWatch( CString( (*i).first.c_str() ), watchObj.m_options );
                }
                ++i;
            }
        }
    }

    ~OSSpecificDirectoryWatcher()
    {GUCEF_TRACE;

        RemoveAllWatches();

        if ( m_inotify_fd >= 0 )
        {
            close( m_inotify_fd );
            m_inotify_fd = -1;
        }
    }
};

/*-------------------------------------------------------------------------*/

#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

/*-------------------------------------------------------------------------*/

#define FSEVENTS_POLLING_INTERVAL_IN_MS     25
#define FSEVENTS_LATENCY_IN_SECONDS         0.025

/**
 *  macOS watches the file system with FSEvents. It has no inotify's view of a single directory: it reports what happens at
 *  paths, for a whole tree, from a thread of its own. What it reports is made to look like what inotify gives: a watch is
 *  of the files and directories directly in a directory (the whole tree when the options ask for the sub tree, then the names
 *  are paths relative to the watched directory), and the events are handed over from the polling timer, in the thread of the
 *  application, as for the other platforms.
 *  FSEvents has no cookie to tie the 2 halves of a rename together: the old name (which is gone) and the new name (which is there)
 *  are reported one after the other, and those are paired up. A half without the other one in the same report of FSEvents
 *  is a name that moved out of the tree (reported as deleted) or into it (reported as created).
 *  FSEvents reports the dirs of CDirWatchOptions::ignoredDirs too: their events are dropped here.
 */
class GUCEF_HIDDEN OSSpecificDirectoryWatcher : public CObserver
{
    public:

    typedef CTEventHandlerFunctor< OSSpecificDirectoryWatcher > TEventCallback;
    typedef CIDirectoryWatcher::CDirWatchOptions CDirWatchOptions;

    enum EChangeKind
    {
        CHANGE_FILE_CREATED ,
        CHANGE_FILE_DELETED ,
        CHANGE_FILE_MODIFIED ,
        CHANGE_FILE_RENAMED ,
        CHANGE_DIR_CREATED ,
        CHANGE_DIR_DELETED ,
        CHANGE_DIR_MODIFIED ,
        CHANGE_DIR_RENAMED ,
        CHANGE_RESCAN_NEEDED        // events were dropped or the dir 'name' (absolute) must be scanned: RescanNeededEvent
    };

    struct SChange
    {
        EChangeKind kind;
        CUtf8String name;           // what changed, for a rename the new name
        CUtf8String oldName;        // for a rename the name it had
        CUtf8String watchedDir;     // the watched directory the change was in, as it was given to AddDirToWatch()
    };
    typedef std::vector< SChange > TChangeVector;

    class GUCEF_HIDDEN WatchEntry
    {
        public:

        CDirWatchOptions m_options;
        CUtf8String m_watchedDir;           // as given
        std::string m_realPath;             // as the file system reports paths: no symbolic links and no trailing slash
        FSEventStreamRef m_stream;
        OSSpecificDirectoryWatcher* m_owner;
        std::set< std::string > m_announcedPaths;   // paths whose creation was told: FSEvents keeps the 'created' flag on every later event of a path. Only used by the thread of FSEvents

        WatchEntry( void )
            : m_options()
            , m_watchedDir()
            , m_realPath()
            , m_stream( NULL )
            , m_owner( GUCEF_NULL )
            , m_announcedPaths()
        {GUCEF_TRACE;
        }
    };
    typedef GUCEF::map< CUtf8String, WatchEntry* > TWatchEntryMap;

    CTimer m_osPollingTimer;
    CFileSystemDirectoryWatcher* m_wrapper;
    TWatchEntryMap m_dirsToWatch;
    dispatch_queue_t m_queue;
    MT::CMutex m_pendingLock;
    TChangeVector m_pendingChanges;

    static bool PathExists( const std::string& path )
    {GUCEF_TRACE;

        struct stat info;
        return 0 == ::lstat( path.c_str(), &info );
    }

    /** An old name of a rename without the new name: it moved out of the watched tree */
    static void AddUnpairedRenamedFrom( const WatchEntry& entry, const std::string& relative, bool isDir, bool ignored, TChangeVector& changes )
    {
        if ( ignored )
            return;
        SChange change;
        change.kind = isDir ? CHANGE_DIR_DELETED : CHANGE_FILE_DELETED;
        change.name = relative.c_str();
        change.watchedDir = entry.m_watchedDir;
        changes.push_back( change );
    }

    /** What FSEvents told, from its own thread: made into changes of the watched directory and queued for the polling timer */
    static void StreamCallback( ConstFSEventStreamRef stream                 ,
                                void* clientCallBackInfo                     ,
                                size_t numEvents                             ,
                                void* eventPaths                             ,
                                const FSEventStreamEventFlags eventFlags[]   ,
                                const FSEventStreamEventId eventIds[]        )
    {
        WatchEntry* entry = static_cast< WatchEntry* >( clientCallBackInfo );
        if ( GUCEF_NULL == entry || GUCEF_NULL == entry->m_owner )
            return;

        const char* const* paths = static_cast< const char* const* >( eventPaths );
        const CString::StringSet& ignoredDirs = entry->m_options.ignoredDirs;
        TChangeVector changes;
        bool haveRenamedFrom = false;
        std::string renamedFrom;
        bool renamedFromIsDir = false;
        bool renamedFromIgnored = false;

        for ( size_t i=0; i<numEvents; ++i )
        {
            const FSEventStreamEventFlags flags = eventFlags[ i ];
            std::string path = paths[ i ];

            if ( 0 != ( flags & ( kFSEventStreamEventFlagMustScanSubDirs | kFSEventStreamEventFlagUserDropped | kFSEventStreamEventFlagKernelDropped ) ) )
            {
                // FSEvents coalesced or dropped what happened below the path: the receiver has to look for itself
                SChange change;
                change.kind = CHANGE_RESCAN_NEEDED;
                if ( 0 != ( flags & ( kFSEventStreamEventFlagUserDropped | kFSEventStreamEventFlagKernelDropped ) ) )
                    change.name = entry->m_watchedDir;
                else
                {
                    // a dir below the watched dir that is left out needs no rescan
                    CString relativeDir;
                    if ( CDirectoryWatcherUtils::MakeRelativePath( CString( entry->m_realPath.c_str() ), CString( path.c_str() ), true, relativeDir ) &&
                         CDirectoryWatcherUtils::IsInIgnoredDir( ignoredDirs, relativeDir, true, true ) )
                        continue;
                    change.name = path.c_str();
                }
                change.watchedDir = entry->m_watchedDir;
                changes.push_back( change );
                continue;
            }
            if ( 0 != ( flags & ( kFSEventStreamEventFlagRootChanged | kFSEventStreamEventFlagMount | kFSEventStreamEventFlagUnmount | kFSEventStreamEventFlagHistoryDone ) ) )
                continue;

            // what is in the watched directory: a path below it
            const std::string& root = entry->m_realPath;
            if ( path.size() <= root.size() + 1 || 0 != path.compare( 0, root.size(), root ) || '/' != path[ root.size() ] )
                continue;
            std::string relative = path.substr( root.size() + 1 );
            if ( !entry->m_options.watchSubTree && std::string::npos != relative.find( '/' ) )
                continue;

            const bool isDir = 0 != ( flags & kFSEventStreamEventFlagItemIsDir );
            const bool ignored = CDirectoryWatcherUtils::IsInIgnoredDir( ignoredDirs, CString( relative.c_str() ), isDir, true );

            // What FSEvents reports for a path is what has happened to it so far, and not only since the last report: the flags of
            // an earlier create stay on the events of the path after it. What an event is about now is told by the file system:
            // a path that is gone was deleted (or moved away), one that is there and has not been told about is new.
            const bool exists = PathExists( path );
            if ( !exists && 0 != ( flags & kFSEventStreamEventFlagItemRemoved ) )
            {
                // a path that is not there (any more) and was removed: deleted, also when it has been renamed before
                if ( !ignored )
                {
                    SChange change;
                    change.kind = isDir ? CHANGE_DIR_DELETED : CHANGE_FILE_DELETED;
                    change.name = relative.c_str();
                    change.watchedDir = entry->m_watchedDir;
                    changes.push_back( change );
                }
                entry->m_announcedPaths.erase( path );
                continue;
            }
            else
            if ( 0 != ( flags & kFSEventStreamEventFlagItemRenamed ) )
            {
                entry->m_announcedPaths.erase( path );
                if ( exists )
                    entry->m_announcedPaths.insert( path );
            }
            else
            if ( !exists )
            {
                entry->m_announcedPaths.erase( path );
                continue;
            }
            else
            if ( 0 != ( flags & kFSEventStreamEventFlagItemCreated ) )
            {
                if ( entry->m_announcedPaths.insert( path ).second && !ignored )
                {
                    SChange change;
                    change.kind = isDir ? CHANGE_DIR_CREATED : CHANGE_FILE_CREATED;
                    change.name = relative.c_str();
                    change.watchedDir = entry->m_watchedDir;
                    changes.push_back( change );

                    // creating a directory is not a change of it
                    if ( isDir )
                        continue;
                }
            }

            if ( 0 != ( flags & kFSEventStreamEventFlagItemRenamed ) )
            {
                // the old name is not there any more, the new one is: they are reported one after the other
                if ( !PathExists( path ) )
                {
                    // an earlier old name without a new one moved out of the tree
                    if ( haveRenamedFrom )
                        AddUnpairedRenamedFrom( *entry, renamedFrom, renamedFromIsDir, renamedFromIgnored, changes );
                    haveRenamedFrom = true;
                    renamedFrom = relative;
                    renamedFromIsDir = isDir;
                    renamedFromIgnored = ignored;
                }
                else
                if ( haveRenamedFrom && renamedFromIsDir == isDir )
                {
                    // a rename into or out of an ignored dir is, for the receiver, a creation or a deletion
                    SChange change;
                    change.watchedDir = entry->m_watchedDir;
                    if ( !renamedFromIgnored && !ignored )
                    {
                        change.kind = isDir ? CHANGE_DIR_RENAMED : CHANGE_FILE_RENAMED;
                        change.name = relative.c_str();
                        change.oldName = renamedFrom.c_str();
                        changes.push_back( change );
                    }
                    else
                    if ( renamedFromIgnored && !ignored )
                    {
                        change.kind = isDir ? CHANGE_DIR_CREATED : CHANGE_FILE_CREATED;
                        change.name = relative.c_str();
                        changes.push_back( change );
                    }
                    else
                    if ( !renamedFromIgnored && ignored )
                    {
                        change.kind = isDir ? CHANGE_DIR_DELETED : CHANGE_FILE_DELETED;
                        change.name = renamedFrom.c_str();
                        changes.push_back( change );
                    }
                    haveRenamedFrom = false;
                }
                else
                if ( !ignored )
                {
                    // a new name without an old one moved into the tree
                    SChange change;
                    change.kind = isDir ? CHANGE_DIR_CREATED : CHANGE_FILE_CREATED;
                    change.name = relative.c_str();
                    change.watchedDir = entry->m_watchedDir;
                    changes.push_back( change );
                }
            }
            // the rename of a path is told as that, whatever else the flags still say about it
            if ( !ignored && 0 == ( flags & kFSEventStreamEventFlagItemRenamed ) &&
                 0 != ( flags & ( kFSEventStreamEventFlagItemModified | kFSEventStreamEventFlagItemInodeMetaMod | kFSEventStreamEventFlagItemXattrMod |
                                  kFSEventStreamEventFlagItemChangeOwner | kFSEventStreamEventFlagItemFinderInfoMod ) ) )
            {
                SChange change;
                change.kind = isDir ? CHANGE_DIR_MODIFIED : CHANGE_FILE_MODIFIED;
                change.name = relative.c_str();
                change.watchedDir = entry->m_watchedDir;
                changes.push_back( change );
            }
        }

        if ( haveRenamedFrom )
            AddUnpairedRenamedFrom( *entry, renamedFrom, renamedFromIsDir, renamedFromIgnored, changes );

        if ( !changes.empty() )
        {
            MT::CScopeMutex lock( entry->m_owner->m_pendingLock );
            entry->m_owner->m_pendingChanges.insert( entry->m_owner->m_pendingChanges.end(), changes.begin(), changes.end() );
        }
    }

    void RegisterEventHandlers( void )
    {GUCEF_TRACE;

        TEventCallback callback( this, &OSSpecificDirectoryWatcher::OnDirWatchPollingCycle );
        SubscribeTo( &m_osPollingTimer              ,
                     CORE::CTimer::TimerUpdateEvent ,
                     callback                       );
    }

    bool AddDirToWatch( const CString& dirToWatch       ,
                        const CDirWatchOptions& options )
    {GUCEF_TRACE;

        CUtf8String utfDirToWatch = ToUtf8String( dirToWatch );
        if ( m_dirsToWatch.find( utfDirToWatch ) != m_dirsToWatch.end() )
            return false;       // already watched

        // FSEvents reports the paths the file system has: without symbolic links, as /private/var and not /var
        char realPathBuffer[ PATH_MAX + 1 ];
        if ( GUCEF_NULL == ::realpath( utfDirToWatch.C_String(), realPathBuffer ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "AddDirToWatch: Failed to add watch to dir \"" + dirToWatch + "\": it does not exist" );
            return false;
        }
        std::string realPath = realPathBuffer;
        while ( realPath.size() > 1 && '/' == realPath[ realPath.size()-1 ] )
            realPath.erase( realPath.size()-1 );

        WatchEntry* entry = GUCEF_NEW WatchEntry();
        entry->m_options = options;
        entry->m_watchedDir = utfDirToWatch;
        entry->m_realPath = realPath;
        entry->m_owner = this;

        CFStringRef cfPath = ::CFStringCreateWithCString( kCFAllocatorDefault, realPath.c_str(), kCFStringEncodingUTF8 );
        CFArrayRef cfPaths = GUCEF_NULL != cfPath ? ::CFArrayCreate( kCFAllocatorDefault, (const void**) &cfPath, 1, &kCFTypeArrayCallBacks ) : NULL;
        if ( NULL != cfPath )
            ::CFRelease( cfPath );
        if ( NULL == cfPaths )
        {
            GUCEF_DELETE entry;
            return false;
        }

        FSEventStreamContext context;
        memset( &context, 0, sizeof( context ) );
        context.info = entry;
        entry->m_stream = ::FSEventStreamCreate( kCFAllocatorDefault                                                   ,
                                                 &OSSpecificDirectoryWatcher::StreamCallback                           ,
                                                 &context                                                              ,
                                                 cfPaths                                                               ,
                                                 kFSEventStreamEventIdSinceNow                                         ,
                                                 FSEVENTS_LATENCY_IN_SECONDS                                           ,
                                                 kFSEventStreamCreateFlagFileEvents | kFSEventStreamCreateFlagNoDefer  );
        ::CFRelease( cfPaths );
        if ( NULL == entry->m_stream )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "AddDirToWatch: Failed to add watch to dir \"" + dirToWatch + "\"" );
            GUCEF_DELETE entry;
            return false;
        }

        ::FSEventStreamSetDispatchQueue( entry->m_stream, m_queue );
        if ( !::FSEventStreamStart( entry->m_stream ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "AddDirToWatch: Failed to start the watch of dir \"" + dirToWatch + "\"" );
            ::FSEventStreamInvalidate( entry->m_stream );
            ::FSEventStreamRelease( entry->m_stream );
            GUCEF_DELETE entry;
            return false;
        }

        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "AddDirToWatch: Added watch of dir \"" + dirToWatch + "\"" );
        m_dirsToWatch[ utfDirToWatch ] = entry;
        m_osPollingTimer.SetEnabled( true );
        return true;
    }

    /** Stops the stream: what it had in flight is delivered first, the callback is not called any more when this returns */
    static void StopWatchEntry( WatchEntry* entry )
    {GUCEF_TRACE;

        if ( NULL != entry->m_stream )
        {
            ::FSEventStreamFlushSync( entry->m_stream );
            ::FSEventStreamStop( entry->m_stream );
            ::FSEventStreamInvalidate( entry->m_stream );
            ::FSEventStreamRelease( entry->m_stream );
            entry->m_stream = NULL;
        }
        entry->m_owner = GUCEF_NULL;
    }

    bool RemoveDirToWatch( const CString& dirToWatch )
    {GUCEF_TRACE;

        CUtf8String utfDirToWatch = ToUtf8String( dirToWatch );
        TWatchEntryMap::iterator i = m_dirsToWatch.find( utfDirToWatch );
        if ( i == m_dirsToWatch.end() )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "RemoveDirToWatch: Request to remove watch of dir \"" + dirToWatch + "\" but we did not have any such watch" );
            return false;
        }

        StopWatchEntry( (*i).second );
        GUCEF_DELETE (*i).second;
        m_dirsToWatch.erase( i );
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "RemoveDirToWatch: Removed watch of dir \"" + dirToWatch + "\"" );

        if ( m_dirsToWatch.empty() )
            m_osPollingTimer.SetEnabled( false );
        return true;
    }

    bool RemoveAllWatches( void )
    {GUCEF_TRACE;

        m_osPollingTimer.SetEnabled( false );

        TWatchEntryMap::iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            StopWatchEntry( (*i).second );
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "RemoveAllWatches: Removed watch of dir \"" + ToString( (*i).first ) + "\"" );
            GUCEF_DELETE (*i).second;
            ++i;
        }
        m_dirsToWatch.clear();

        // what was not handed over yet belongs to watches that are gone
        MT::CScopeMutex lock( m_pendingLock );
        m_pendingChanges.clear();
        return true;
    }

    bool GetAllWatchedDirs( CString::StringSet& dirs ) const
    {GUCEF_TRACE;

        TWatchEntryMap::const_iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            dirs.insert( ToString( (*i).first ) );
            ++i;
        }
        return true;
    }

    void OnDirWatchPollingCycle( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        TChangeVector changes;
        {
            MT::CScopeMutex lock( m_pendingLock );
            changes.swap( m_pendingChanges );
        }

        for ( size_t i=0; i<changes.size(); ++i )
        {
            const SChange& change = changes[ i ];
            TWatchEntryMap::iterator n = m_dirsToWatch.find( change.watchedDir );
            if ( n == m_dirsToWatch.end() )
                continue;   // watch removed in the meantime
            const CDirWatchOptions& options = (*n).second->m_options;

            switch ( change.kind )
            {
                case CHANGE_FILE_CREATED:
                {
                    if ( options.watchForFileCreation )
                    {
                        CIDirectoryWatcher::TFileCreatedEventData eData( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::FileCreatedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_FILE_DELETED:
                {
                    if ( options.watchForFileDeletion )
                    {
                        CIDirectoryWatcher::TFileDeletedEventData eData( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::FileDeletedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_FILE_MODIFIED:
                {
                    if ( options.watchForFileModifications )
                    {
                        CIDirectoryWatcher::TFileModifiedEventData eData( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::FileModifiedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_FILE_RENAMED:
                {
                    if ( options.watchForFileRenames )
                    {
                        CIDirectoryWatcher::TFileRenamedEventData eData;
                        eData.GetData().oldFilename = ToString( change.oldName );
                        eData.GetData().newFilename = ToString( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::FileRenamedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_DIR_CREATED:
                {
                    if ( options.watchForDirCreation )
                    {
                        CIDirectoryWatcher::TDirCreatedEventData eData( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::DirCreatedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_DIR_DELETED:
                {
                    if ( options.watchForDirDeletion )
                    {
                        CIDirectoryWatcher::TDirDeletedEventData eData( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::DirDeletedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_DIR_MODIFIED:
                {
                    if ( options.watchForDirModifications )
                    {
                        CIDirectoryWatcher::TDirModifiedEventData eData( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::DirModifiedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_DIR_RENAMED:
                {
                    if ( options.watchForDirRenames )
                    {
                        CIDirectoryWatcher::TDirRenamedEventData eData;
                        eData.GetData().oldDirName = ToString( change.oldName );
                        eData.GetData().newDirName = ToString( change.name );
                        if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::DirRenamedEvent, &eData ) ) return;
                    }
                    break;
                }
                case CHANGE_RESCAN_NEEDED:
                {
                    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher: FSEvents dropped or coalesced the events below \"" + ToString( change.name ) + "\", it needs a rescan" );
                    CIDirectoryWatcher::TRescanNeededEventData eData( ToString( change.name ) );
                    if ( !m_wrapper->NotifyObservers( CIDirectoryWatcher::RescanNeededEvent, &eData ) ) return;
                    break;
                }
            }
        }
    }

    void Init( void )
    {GUCEF_TRACE;

        m_queue = ::dispatch_queue_create( "gucef.core.fsevents", DISPATCH_QUEUE_SERIAL );
        RegisterEventHandlers();
        m_osPollingTimer.SetInterval( FSEVENTS_POLLING_INTERVAL_IN_MS );
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper )
        : m_osPollingTimer()
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_queue( NULL )
        , m_pendingLock()
        , m_pendingChanges()
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper ,
                                PulseGeneratorPtr pulseGenerator     )
        : m_osPollingTimer( pulseGenerator )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_queue( NULL )
        , m_pendingLock()
        , m_pendingChanges()
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( const OSSpecificDirectoryWatcher& src ,
                                CFileSystemDirectoryWatcher* wrapper  )
        : m_osPollingTimer( src.m_osPollingTimer )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
        , m_queue( NULL )
        , m_pendingLock()
        , m_pendingChanges()
    {GUCEF_TRACE;

        Init();
        TWatchEntryMap::const_iterator i = src.m_dirsToWatch.begin();
        while ( i != src.m_dirsToWatch.end() )
        {
            AddDirToWatch( ToString( (*i).first ), (*i).second->m_options );
            ++i;
        }
    }

    ~OSSpecificDirectoryWatcher()
    {GUCEF_TRACE;

        RemoveAllWatches();
        if ( NULL != m_queue )
        {
            ::dispatch_release( m_queue );
            m_queue = NULL;
        }
    }
};

/*-------------------------------------------------------------------------*/

#else

/*-------------------------------------------------------------------------*/

#define GUCEF_DIRWATCH_POLLING_INTERVAL_IN_MS       1000

/**
 *  The platforms without a change notification API that is used here (iOS and the other Apple platforms besides macOS,
 *  Emscripten, the BSDs, other Unixes) watch by polling: every GUCEF_DIRWATCH_POLLING_INTERVAL_IN_MS the watched dir (with
 *  watchSubTree its whole tree) is read and compared with what was read the time before.
 *  The events are those of the other platforms: names relative to the watched dir with '/' as separator, the dirs of
 *  CDirWatchOptions::ignoredDirs left out. A change that is undone between two readings is not seen. A file rename
 *  is seen when the gone and the new file are the only ones with that size and modification time; any other move, a
 *  renamed dir included, is reported as deletions and creations. Dirs are not reported as modified.
 *  Reading a large tree every interval costs: this watcher is meant for a few dirs of modest size.
 */
class GUCEF_HIDDEN OSSpecificDirectoryWatcher : public CObserver
{
    public:

    typedef CTEventHandlerFunctor< OSSpecificDirectoryWatcher > TEventCallback;
    typedef CIDirectoryWatcher::CDirWatchOptions CDirWatchOptions;

    class GUCEF_HIDDEN WatchEntry
    {
        public:

        CDirWatchOptions m_options;
        CString m_dirPath;
        CDirectoryWatcherUtils::TDirSnapshot m_snapshot;
        bool m_readable;                // the dir could be read the last time

        WatchEntry( void )
            : m_options()
            , m_dirPath()
            , m_snapshot()
            , m_readable( true )
        {GUCEF_TRACE;
        }
    };
    typedef GUCEF::map< CString, WatchEntry > TWatchEntryMap;

    struct SWatchChange
    {
        CString watchKey;
        CDirectoryWatcherUtils::SChange change;
    };
    typedef GUCEF::vector< SWatchChange > TWatchChangeVector;

    CTimer m_osPollingTimer;
    CFileSystemDirectoryWatcher* m_wrapper;
    TWatchEntryMap m_dirsToWatch;

    void RegisterEventHandlers( void )
    {GUCEF_TRACE;

        TEventCallback callback( this, &OSSpecificDirectoryWatcher::OnDirWatchPollingCycle );
        SubscribeTo( &m_osPollingTimer              ,
                     CORE::CTimer::TimerUpdateEvent ,
                     callback                       );
    }

    bool AddDirToWatch( const CString& dirToWatch       ,
                        const CDirWatchOptions& options )
    {GUCEF_TRACE;

        if ( m_dirsToWatch.find( dirToWatch ) != m_dirsToWatch.end() )
            return false;       // already watched

        WatchEntry entry;
        entry.m_options = options;
        entry.m_dirPath = dirToWatch;
        if ( !CDirectoryWatcherUtils::TakeSnapshot( dirToWatch, options, true, entry.m_snapshot ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:AddDirToWatch: Unable to watch dir because it cannot be accessed or doesnt exist. Dir: " + dirToWatch );
            return false;
        }

        m_dirsToWatch[ dirToWatch ] = entry;
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher:AddDirToWatch: Started polling dir: " + dirToWatch );
        m_osPollingTimer.SetEnabled( true );
        return true;
    }

    bool RemoveDirToWatch( const CString& dirToWatch )
    {GUCEF_TRACE;

        TWatchEntryMap::iterator i = m_dirsToWatch.find( dirToWatch );
        if ( i == m_dirsToWatch.end() )
            return false;

        m_dirsToWatch.erase( i );
        if ( m_dirsToWatch.empty() )
            m_osPollingTimer.SetEnabled( false );
        return true;
    }

    bool RemoveAllWatches( void )
    {GUCEF_TRACE;

        m_osPollingTimer.SetEnabled( false );
        m_dirsToWatch.clear();
        return true;
    }

    bool GetAllWatchedDirs( CString::StringSet& dirs ) const
    {GUCEF_TRACE;

        TWatchEntryMap::const_iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            dirs.insert( (*i).first );
            ++i;
        }
        return true;
    }

    void OnDirWatchPollingCycle( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        // The changes of all watches are collected first: the observers may add and remove watches when they are told
        TWatchChangeVector changes;

        TWatchEntryMap::iterator i = m_dirsToWatch.begin();
        while ( i != m_dirsToWatch.end() )
        {
            WatchEntry& entry = (*i).second;

            CDirectoryWatcherUtils::TDirSnapshot snapshot;
            if ( CDirectoryWatcherUtils::TakeSnapshot( entry.m_dirPath, entry.m_options, true, snapshot ) )
            {
                CDirectoryWatcherUtils::TChangeVector dirChanges;
                CDirectoryWatcherUtils::DiffSnapshots( entry.m_snapshot, snapshot, dirChanges );
                for ( size_t c=0; c<dirChanges.size(); ++c )
                {
                    SWatchChange watchChange;
                    watchChange.watchKey = (*i).first;
                    watchChange.change = dirChanges[ c ];
                    changes.push_back( watchChange );
                }
                entry.m_snapshot.swap( snapshot );
                entry.m_readable = true;
            }
            else
            if ( entry.m_readable )
            {
                // The watched dir itself is gone or cannot be read: what was in it is kept until it can be read again
                entry.m_readable = false;
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "OSSpecificDirectoryWatcher: Unable to read watched dir \"" + entry.m_dirPath + "\"" );
            }
            ++i;
        }

        for ( size_t c=0; c<changes.size(); ++c )
        {
            TWatchEntryMap::iterator n = m_dirsToWatch.find( changes[ c ].watchKey );
            if ( n == m_dirsToWatch.end() )
                continue;   // watch removed in the meantime

            CEvent changeEventId;
            CICloneable* changeEventData = GUCEF_NULL;
            if ( CDirectoryWatcherUtils::ChangeToEvent( (*n).second.m_options, changes[ c ].change, changeEventId, changeEventData ) )
            {
                bool notifyMore = m_wrapper->NotifyObservers( changeEventId, changeEventData );
                GUCEF_DELETE changeEventData;
                if ( !notifyMore )
                    return;
            }
        }
    }

    void Init( void )
    {GUCEF_TRACE;

        RegisterEventHandlers();
        m_osPollingTimer.SetInterval( GUCEF_DIRWATCH_POLLING_INTERVAL_IN_MS );
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper )
        : m_osPollingTimer()
        , m_wrapper( wrapper )
        , m_dirsToWatch()
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( CFileSystemDirectoryWatcher* wrapper ,
                                PulseGeneratorPtr pulseGenerator     )
        : m_osPollingTimer( pulseGenerator )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
    {GUCEF_TRACE;

        Init();
    }

    OSSpecificDirectoryWatcher( const OSSpecificDirectoryWatcher& src ,
                                CFileSystemDirectoryWatcher* wrapper  )
        : m_osPollingTimer( src.m_osPollingTimer )
        , m_wrapper( wrapper )
        , m_dirsToWatch()
    {GUCEF_TRACE;

        Init();
        TWatchEntryMap::const_iterator i = src.m_dirsToWatch.begin();
        while ( i != src.m_dirsToWatch.end() )
        {
            AddDirToWatch( (*i).first, (*i).second.m_options );
            ++i;
        }
    }

    ~OSSpecificDirectoryWatcher()
    {GUCEF_TRACE;

        RemoveAllWatches();
    }
};

/*-------------------------------------------------------------------------*/

#endif

/*-------------------------------------------------------------------------*/

bool
CFileSystemDirectoryWatcher::AddDirToWatch( const CString& dirToWatch       ,
                                            const CDirWatchOptions& options ,
                                            bool tryToCreatePathIfNotExists )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osSpecificImpl )
    {
        CString fullDirToWatch = RelativePath( dirToWatch );

        if ( tryToCreatePathIfNotExists && !DirExists( fullDirToWatch ) )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "FileSystemDirectoryWatcher:AddDirToWatch: Directory does not exist, will try to create it first: " + fullDirToWatch );
            if ( CreateDirs( fullDirToWatch ) )
            {
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "FileSystemDirectoryWatcher:AddDirToWatch: Directory created: " + fullDirToWatch );
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FileSystemDirectoryWatcher:AddDirToWatch: Failed to create directory: " + fullDirToWatch );
            }
        }

        if ( m_osSpecificImpl->AddDirToWatch( fullDirToWatch, options ) )
        {
            TStartedWatchingDirectoryEventData eData( fullDirToWatch );
            NotifyObservers( StartedWatchingDirectoryEvent, &eData );
            return true;
        }
        return false;
    }
    else
        return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemDirectoryWatcher::RemoveDirToWatch( const CString& dirToWatch )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osSpecificImpl )
    {
        if ( m_osSpecificImpl->RemoveDirToWatch( dirToWatch ) )
        {
            TStoppedWatchingDirectoryEventData eData( dirToWatch );
            NotifyObservers( StoppedWatchingDirectoryEvent, &eData );
            return true;
        }
        return false;
    }
    else
        return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemDirectoryWatcher::RemoveAllWatches( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osSpecificImpl )
        return m_osSpecificImpl->RemoveAllWatches();
    else
        return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemDirectoryWatcher::GetAllWatchedDirs( CString::StringSet& dirs ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osSpecificImpl )
    {
        if ( m_osSpecificImpl->GetAllWatchedDirs( dirs ) )
        {
            return true;
        }
        return false;
    }
    else
        return false;
}

/*-------------------------------------------------------------------------*/

CFileSystemDirectoryWatcher::CFileSystemDirectoryWatcher( void )
    : CObservingNotifier()
    , CIDirectoryWatcher()
    , m_osSpecificImpl( GUCEF_NEW OSSpecificDirectoryWatcher( this ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFileSystemDirectoryWatcher::CFileSystemDirectoryWatcher( const CFileSystemDirectoryWatcher& src )
    : CObservingNotifier()
    , CIDirectoryWatcher( src )
    , m_osSpecificImpl( GUCEF_NEW OSSpecificDirectoryWatcher( *src.m_osSpecificImpl, this ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFileSystemDirectoryWatcher::CFileSystemDirectoryWatcher( PulseGeneratorPtr pulseGenerator )
    : CObservingNotifier()
    , CIDirectoryWatcher()
    , m_osSpecificImpl( GUCEF_NEW OSSpecificDirectoryWatcher( this, pulseGenerator ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFileSystemDirectoryWatcher::~CFileSystemDirectoryWatcher()
{GUCEF_TRACE;

    GUCEF_DELETE m_osSpecificImpl;
    m_osSpecificImpl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CFileSystemDirectoryWatcher&
CFileSystemDirectoryWatcher::operator=( const CFileSystemDirectoryWatcher& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CIDirectoryWatcher::operator=( src );

        GUCEF_DELETE m_osSpecificImpl;
        m_osSpecificImpl = GUCEF_NULL;

        m_osSpecificImpl = GUCEF_NEW OSSpecificDirectoryWatcher( *src.m_osSpecificImpl, this );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CString&
CFileSystemDirectoryWatcher::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::CORE::CFileSystemDirectoryWatcher";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
