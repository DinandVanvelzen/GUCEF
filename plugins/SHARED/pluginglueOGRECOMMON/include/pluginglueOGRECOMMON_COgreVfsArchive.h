/*
 *  pluginglueOGRECOMMON: Header only adapters between GUCEF and the Ogre 1.x and Ogre-Next APIs, compiled into the plugins that use them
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

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <time.h>

#include "OgreArchive.h"
#include "OgreException.h"

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREARCHIVELISTING_H
#include "pluginglueOGRECOMMON_COgreArchiveListing.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREARCHIVELISTING_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREARCHIVELISTING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CVFSRESOURCETOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CVfsResourceToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CVFSRESOURCETOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CVFSRESOURCETOOGREDATASTREAM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An Ogre archive over a directory of the VFS. The name of the archive is the VFS path of its root, for example
 *  "/assets", which is what a resource group location names.
 *
 *  A name of the form "<root>|<scope>" (MakeScopedName()) gives an archive whose names are relative to the root but
 *  whose listing holds only the files below the folder 'scope' of the root ("/store/gucef-ogre3d|site/My Pack" lists
 *  "site/My Pack/a/b.mesh"): a resource group sees the files of one folder by the paths that are relative to a root
 *  above it, without the listing of everything else below that root.
 *
 *  Every query is relative to that root: open(), exists() and getModifiedTime() all prefix it. The archive is read
 *  only. Opening a file for writing gives the file for reading, as the archive cannot write; create() and remove()
 *  are not supported.
 *
 *  The files and directories below the root are listed once, when the first query needs them, and the queries of
 *  Ogre are answered from that listing. The listing is built again after the VFS mounted or unmounted an archive,
 *  when a remote archive tells that the listing of a folder below the root arrived or that a file below it changed, and
 *  when InvalidateListing() is called, which an application does after it added files to a writeable mount that Ogre
 *  should see. Names that are not in the listing do not exist for Ogre. The index of a resource group of Ogre is made
 *  from the listing when the location is added to the group: a group that must see the new files adds the location again.
 *
 *  The sizes of the files are asked of the VFS when a query needs them (listFileInfo(), findFileInfo()).
 *  The archive can be used from several threads.
 */
class COgreVfsArchive : public Ogre::Archive ,
                        public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< COgreVfsArchive >  TEventCallback;

    enum { MaxDirectoryDepth = 64 };

    COgreVfsArchive( const Ogre::String& name     ,
                     const Ogre::String& archType ,
                     VFS::CVFS& vfs               )
        : Ogre::Archive( name, archType )
        , CORE::CObserver()
        , m_vfs( vfs )
        , m_rootLock()
        , m_root( NormalizeRoot( RootOfName( name ) ) )
        , m_scope( COgreArchiveListing::Normalize( ScopeOfName( name ) ) )
        , m_lock()
        , m_listing()
        , m_listingBuilt( false )
        , m_sizesLoaded( false )
        , m_generation( 0 )
        , m_builtGeneration( 0 )
        , m_buildCount( 0 )
        , m_warnedAboutWrite( false )
    {GUCEF_TRACE;
        mReadOnly = true;
    }

    virtual ~COgreVfsArchive() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        // the VFS does not call us while we are being taken apart
        SignalUpcomingObserverDestruction();
    }

    virtual bool isCaseSensitive( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return true;
    }

    virtual void load( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the root can be mounted later than the archive is made, so nothing is read here
        TEventCallback mountedCallback( this, &COgreVfsArchive::OnVfsMountChanged );
        SubscribeTo( &m_vfs, VFS::CVFS::ArchiveMountedEvent, mountedCallback );
        TEventCallback unmountedCallback( this, &COgreVfsArchive::OnVfsMountChanged );
        SubscribeTo( &m_vfs, VFS::CVFS::ArchiveUnmountedEvent, unmountedCallback );
        // what a remote place tells of the files below the root: a listing that arrived brings files the listing of this archive does not have
        TEventCallback listingCallback( this, &COgreVfsArchive::OnVfsContentChanged );
        SubscribeTo( &m_vfs, VFS::CRemoteArchiveEvents::ListingArrivedEvent, listingCallback );
        TEventCallback changedCallback( this, &COgreVfsArchive::OnVfsContentChanged );
        SubscribeTo( &m_vfs, VFS::CRemoteArchiveEvents::FileChangedEvent, changedCallback );
        InvalidateListing();
    }

    virtual void unload( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
        MT::CScopeMutex lock( m_lock );
        m_listing.Clear();
        m_listingBuilt = false;
        m_sizesLoaded = false;
    }

    virtual Ogre::DataStreamPtr open( const Ogre::String& filename, bool readOnly = true ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !readOnly )
            WarnAboutWriteRequest( filename );

        CORE::CString path;
        if ( !ResolvePath( filename, path ) )
            return Ogre::DataStreamPtr();

        // always "rb": the mode "rw" is not a mode of the VFS and the archive is read only
        VFS::TBasicVfsResourcePtr resource = m_vfs.GetFile( path, "rb" );
        if ( resource.IsNULL() || resource->GetAccess().IsNULL() )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreVfsArchive: file " << path << " could not be opened" );
            return Ogre::DataStreamPtr();
        }
        return Ogre::DataStreamPtr( new CVfsResourceToOgreDataStream( resource, filename ) );
    }

    virtual Ogre::StringVectorPtr list( bool recursive = true, bool dirs = false ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::StringVectorPtr result( new Ogre::StringVector() );
        MT::CScopeMutex lock( m_lock );
        EnsureListing();
        m_listing.List( recursive, dirs, *result );
        return result;
    }

    virtual Ogre::FileInfoListPtr listFileInfo( bool recursive = true, bool dirs = false ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::FileInfoListPtr result( new Ogre::FileInfoList() );
        MT::CScopeMutex lock( m_lock );
        EnsureListing();
        EnsureSizes();
        m_listing.ListInfo( recursive, dirs, this, *result );
        return result;
    }

    virtual Ogre::StringVectorPtr find( const Ogre::String& pattern, bool recursive = true, bool dirs = false ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::StringVectorPtr result( new Ogre::StringVector() );
        MT::CScopeMutex lock( m_lock );
        EnsureListing();
        m_listing.Find( pattern, recursive, dirs, isCaseSensitive(), *result );
        return result;
    }

    virtual Ogre::FileInfoListPtr findFileInfo( const Ogre::String& pattern, bool recursive = true, bool dirs = false ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::FileInfoListPtr result( new Ogre::FileInfoList() );
        MT::CScopeMutex lock( m_lock );
        EnsureListing();
        EnsureSizes();
        m_listing.FindInfo( pattern, recursive, dirs, isCaseSensitive(), this, *result );
        return result;
    }

    virtual bool exists( const Ogre::String& filename ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( COgreArchiveListing::HasParentReference( filename ) )
            return false;

        MT::CScopeMutex lock( m_lock );
        EnsureListing();
        return m_listing.HasFile( filename );
    }

    virtual time_t getModifiedTime( const Ogre::String& filename ) GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CString path;
        if ( !ResolvePath( filename, path ) )
            return 0;

        return ToUnixEpochTimeT( m_vfs.GetFileModificationTime( path ) );
    }

    /** The listing is built again at the next query */
    void InvalidateListing( void )
    {GUCEF_TRACE;
        ++m_generation;
    }

    /** How many times the VFS was asked for the listing, for tests and diagnostics */
    UInt32 GetListingBuildCount( void ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_buildCount;
    }

    /** The separator of the root and the scope in the name of a scoped archive */
    static char GetScopeSeparator( void )
    {
        return '|';
    }

    /** The name of an archive rooted at 'root' that lists only the files below its folder 'scope'; the root alone for an empty scope */
    static Ogre::String MakeScopedName( const Ogre::String& root, const Ogre::String& scope )
    {GUCEF_TRACE;

        const Ogre::String cleanScope = COgreArchiveListing::Normalize( scope );
        if ( cleanScope.empty() )
            return root;
        return root + GetScopeSeparator() + cleanScope;
    }

    /** The root part of the name of an archive: all of it for a name without a scope */
    static Ogre::String RootOfName( const Ogre::String& name )
    {GUCEF_TRACE;

        const size_t at = name.find( GetScopeSeparator() );
        return Ogre::String::npos == at ? name : name.substr( 0, at );
    }

    /** The scope part of the name of an archive: empty for a name without a scope */
    static Ogre::String ScopeOfName( const Ogre::String& name )
    {GUCEF_TRACE;

        const size_t at = name.find( GetScopeSeparator() );
        return Ogre::String::npos == at ? Ogre::String() : name.substr( at + 1 );
    }

    /** The folder below the root that the listing is limited to, relative to the root; empty when the archive lists all of the root */
    const Ogre::String& GetScope( void ) const
    {
        return m_scope;
    }

    /** The VFS path of the root of the archive, without trailing '/'. Empty for the root of the VFS */
    Ogre::String GetRootPath( void ) const
    {GUCEF_TRACE;

        // an archive that mounts itself has another root at every load(), which can be while other threads ask it something
        MT::CScopeMutex lock( m_rootLock );
        return m_root;
    }

    /** The VFS path of a file of the archive, false for names that leave the root */
    bool ResolvePath( const Ogre::String& filename, CORE::CString& vfsPath ) const
    {GUCEF_TRACE;

        if ( COgreArchiveListing::HasParentReference( filename ) )
            return false;

        const Ogre::String relative = COgreArchiveListing::Normalize( filename );
        if ( relative.empty() )
            return false;

        vfsPath = ( GetRootPath() + "/" + relative ).c_str();
        return true;
    }

    static time_t ToUnixEpochTimeT( const CORE::CDateTime& dt )
    {GUCEF_TRACE;

        // a date time that was never set has no year
        if ( dt.GetDate().GetYear() < 1970 )
            return 0;
        return (time_t) ( dt.ToUTC().ToUnixEpochBasedTicksInMillisecs() / 1000 );
    }

    protected:

    /** For archives that are mounted by the archive itself, which then root the archive at the mount point */
    void SetRootPath( const Ogre::String& vfsRoot )
    {GUCEF_TRACE;

        const Ogre::String root = NormalizeRoot( vfsRoot );
        {
            MT::CScopeMutex lock( m_rootLock );
            m_root = root;
        }
        // after the change: a listing that is being built with the previous root is then built again
        InvalidateListing();
    }

    VFS::CVFS& GetVfs( void ) const
    {
        return m_vfs;
    }

    static Ogre::String NormalizeRoot( const Ogre::String& name )
    {GUCEF_TRACE;

        // "/" and "" are the root of the VFS: the root is kept without trailing '/', so a path is root + "/" + file
        const Ogre::String clean = COgreArchiveListing::Normalize( name );
        if ( clean.empty() )
            return Ogre::String();
        return "/" + clean;
    }

    private:

    void OnVfsMountChanged( CORE::CNotifier* notifier   ,
                            const CORE::CEvent& eventId ,
                            CORE::CICloneable* evenData )
    {GUCEF_TRACE;

        // never takes the lock of the listing: the VFS can notify while it holds its own locks, which the
        // listing takes in the opposite order when it asks the VFS for the files
        InvalidateListing();
    }

    void OnVfsContentChanged( CORE::CNotifier* notifier   ,
                              const CORE::CEvent& eventId ,
                              CORE::CICloneable* evenData )
    {GUCEF_TRACE;

        // never takes the lock of the listing, see OnVfsMountChanged()
        const VFS::CVfsArrivalInfo* info = static_cast< const VFS::CVfsArrivalInfo* >( evenData );
        if ( GUCEF_NULL == info || IsBelowRoot( info->path ) )
            InvalidateListing();
    }

    /** Whether a VFS path is the root of the archive or below it */
    bool IsBelowRoot( const CORE::CString& vfsPath ) const
    {GUCEF_TRACE;

        const Ogre::String path = COgreArchiveListing::Normalize( vfsPath.C_String() );
        const Ogre::String root = COgreArchiveListing::Normalize( GetRootPath() );
        if ( root.empty() )
            return true;
        return path == root || ( path.size() > root.size() && 0 == path.compare( 0, root.size(), root ) && '/' == path[ root.size() ] );
    }

    void WarnAboutWriteRequest( const Ogre::String& filename ) const
    {GUCEF_TRACE;

        if ( !m_warnedAboutWrite.Exchange( true ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreVfsArchive: " << mName << " is read only, file "
                << filename << " is opened for reading" );
        }
    }

    /** Needs the lock of the listing */
    void EnsureListing( void ) const
    {GUCEF_TRACE;

        const UInt32 generation = m_generation.Load();
        if ( m_listingBuilt && generation == m_builtGeneration )
            return;

        m_listing.Clear();
        m_sizesLoaded = false;

        // the directories one level at a time, their names come back relative to the directory that was listed; a scope and
        // the folders above it are directories of the listing, what is beside them is not listed
        if ( !m_scope.empty() )
            m_listing.AddDirectory( m_scope );
        const Ogre::String rootPath = GetRootPath();
        CollectDirectories( rootPath, m_scope, 0 );

        // with a separator at the end the content of the root is asked for: a root that is an archive file of the VFS lists what is in it
        const CORE::CString root = CORE::CString( ( rootPath + "/" + ( m_scope.empty() ? Ogre::String() : m_scope + "/" ) ).c_str() );
        VFS::CVFS::TStringVector files;
        m_vfs.GetFileList( files, root, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
        VFS::CVFS::TStringVector::const_iterator i = files.begin();
        while ( i != files.end() )
        {
            const Ogre::String rel = RelativeToRoot( rootPath, (*i).C_String() );
            if ( !rel.empty() )
                m_listing.AddFile( rel, 0 );
            ++i;
        }

        m_listingBuilt = true;
        m_builtGeneration = generation;
        ++m_buildCount;
    }

    /** Needs the lock of the listing. Adds the directories below the directory of the archive, and what is below those */
    void CollectDirectories( const Ogre::String& rootPath, const Ogre::String& directory, UInt32 depth ) const
    {GUCEF_TRACE;

        // a bound for archives that list a directory below itself
        if ( depth >= MaxDirectoryDepth )
            return;

        const Ogre::String location = directory.empty() ? rootPath + "/" : rootPath + "/" + directory;
        VFS::CVFS::TStringVector children;
        m_vfs.GetDirList( children, CORE::CString( location.c_str() ), false, false, CORE::CString::Empty, GUCEF_UINT32MAX );

        VFS::CVFS::TStringVector::const_iterator i = children.begin();
        while ( i != children.end() )
        {
            // only the name of the directory is of use: archives write it with or without the path that was listed
            Ogre::String name = COgreArchiveListing::Normalize( (*i).C_String() );
            const size_t slash = name.rfind( '/' );
            if ( Ogre::String::npos != slash )
                name.erase( 0, slash + 1 );
            if ( !name.empty() && ".." != name )
            {
                const Ogre::String relative = directory.empty() ? name : directory + "/" + name;
                if ( m_listing.AddDirectory( relative ) )
                    CollectDirectories( rootPath, relative, depth + 1 );
            }
            ++i;
        }
    }

    /** Needs the lock of the listing */
    void EnsureSizes( void ) const
    {GUCEF_TRACE;

        if ( m_sizesLoaded )
            return;

        const Ogre::String rootPath = GetRootPath();
        COgreArchiveListing::TEntryVector& entries = m_listing.GetEntries();
        COgreArchiveListing::TEntryVector::iterator i = entries.begin();
        while ( i != entries.end() )
        {
            if ( !(*i).isDirectory )
                (*i).size = m_vfs.GetFileSize( ( rootPath + "/" + (*i).path ).c_str() );
            ++i;
        }
        m_sizesLoaded = true;
    }

    /** The path the VFS listed, as a path relative to the root of the archive */
    static Ogre::String RelativeToRoot( const Ogre::String& rootPath, const Ogre::String& listed )
    {GUCEF_TRACE;

        const Ogre::String clean = COgreArchiveListing::Normalize( listed );
        const Ogre::String rootClean = rootPath.empty() ? Ogre::String() : rootPath.substr( 1 );
        if ( !rootClean.empty() && 0 == clean.compare( 0, rootClean.size() + 1, rootClean + "/" ) )
            return clean.substr( rootClean.size() + 1 );
        return clean;
    }

    private:

    COgreVfsArchive( const COgreVfsArchive& src );              /**< not implemented */
    COgreVfsArchive& operator=( const COgreVfsArchive& src );   /**< not implemented */

    private:

    VFS::CVFS& m_vfs;
    mutable MT::CMutex m_rootLock;                  /**< of m_root only: no other lock is taken while it is held */
    Ogre::String m_root;
    Ogre::String m_scope;
    mutable MT::CMutex m_lock;
    mutable COgreArchiveListing m_listing;
    mutable bool m_listingBuilt;
    mutable bool m_sizesLoaded;
    MT::CTAtomic< UInt32 > m_generation;
    mutable UInt32 m_builtGeneration;
    mutable UInt32 m_buildCount;
    mutable MT::CTAtomic< bool > m_warnedAboutWrite;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREVFSARCHIVE_H ? */
