/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_CORE_CSINGLEINSTANCE_H
#include "gucefCORE_CSingleInstance.h"
#define GUCEF_CORE_CSINGLEINSTANCE_H
#endif /* GUCEF_CORE_CSINGLEINSTANCE_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Manages the packages of a repository in its packages dir, normally dependencies/external:
 *
 *      PackageFeeds.xml    the feeds and what is wanted from them (committed)
 *      Packages.lock.xml   the exact packages with their checksums (committed, written by Update())
 *      Packages.cmake      where the fetched packages are, for the build (generated)
 *      <feed>/downloads/   the package files
 *      <feed>/prefix/      the unpacked packages
 *      <feed>/modules/     the ModuleInfo.xml per module, which makes a packaged module a dependency like any other
 *      <feed>/ProjectGenPackageFeed.xml  marks the dir as fetched packages and records what was unpacked
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageManager
{
    public:

    static const char* FeedsFileName;           /**< "PackageFeeds.xml" */
    static const char* LockFileName;            /**< "Packages.lock.xml" */
    static const char* CMakeFileName;           /**< "Packages.cmake" */
    static const char* FeedMarkerFileName;      /**< "ProjectGenPackageFeed.xml" */
    static const char* DefinitionsFileName;     /**< "ModuleInfo.xml", the listing of the BinaryPackage definitions in the packages dir */

    typedef std::vector< CPackageFeed > TPackageFeedVector;
    typedef std::map< CORE::CString, CPackageSnapshot > TStringToPackageSnapshotMap;

    /**
     *  The name of the lock that keeps the processes that work in one packages dir apart: Update(), Fetch() and
     *  EnsureDefinitions() hold it while they change the lock file, the downloads and the unpacked packages. It is an
     *  exclusive lock of the operating system on a file in GetLockFolder(), so it ends with the process. A process that
     *  finds it taken waits for it (SetLockWaitSeconds()); where the folder cannot be made nothing is locked.
     */
    static const char* LockName;                /**< "gucef-packages" */

    explicit CPackageManager( const CORE::CString& packagesDir );

    ~CPackageManager();

    /**
     *  The platforms the packages are fetched for: names or aliases (mswin, linux, android, ...) separated by ';', or "all".
     *  A package that a BinaryPackage definition names for platforms is only fetched when one of them is a target. What the
     *  build files of a platform need to know about such a package comes from the lock. The default is the platform this
     *  runs on, which is empty here.
     */
    void SetTargetPlatforms( const CORE::CString& platforms );

    /** How long to wait for another process that works in the packages dir, 600 seconds by default. Zero does not wait */
    void SetLockWaitSeconds( CORE::UInt32 seconds );

    /** The folder of the lock file of the packages dir (a sub dir of it, which git ignores like the rest of what is fetched) */
    CORE::CString GetLockFolder( void ) const;

    /** The platforms this runs on: the targets unless SetTargetPlatforms() says otherwise */
    static CORE::CStringSet GetHostPlatforms( void );

    /** True when a package for the platforms (empty for all) is fetched for one of the targets */
    bool IsRequiredOnTarget( const CORE::CStringSet& platforms ) const;

    /**
     *  Moves the lock to a snapshot of the feeds and fetches it
     *
     *  @param feedName    the feed to update, empty for all of them
     *  @param snapshotId  the snapshot wanted, empty for the newest one
     */
    bool Update( const CORE::CString& feedName, const CORE::CString& snapshotId );

    /** Makes the fetched packages match the lock. Does nothing for a feed that already does */
    bool Fetch( void );

    /** Logs the state per feed. True when everything locked has been fetched */
    bool Status( void );

    /**
     *  Makes the packages that the BinaryPackage definitions with one of the given aliases name available: a package that
     *  is not in the lock is resolved and locked when mayLock is set (the checksum comes from the feed), and fails
     *  otherwise. A package that is locked and not in place is fetched. Packages of definitions with other aliases and the
     *  other requirements of the feeds are left alone. Does nothing when no such definition exists.
     */
    bool EnsureDefinitions( const CORE::CStringSet& moduleAliases, bool mayLock );

    /**
     *  The dir the package is in once fetched: below the dir of its feed, named after the package. Holds the ModuleInfo.xml
     *  that the provider wrote for it
     */
    CORE::CString GetPackageDir( const CORE::CString& feedName, const CORE::CString& externalPackageName ) const;

    /** The name of the dir of a package: the name of the package in the context of its feed, usable as a dir name */
    static CORE::CString GetPackageDirName( const CORE::CString& externalPackageName );

    /** Reads the lock file: the packages per feed name */
    bool LoadLock( TStringToPackageSnapshotMap& lock ) const;

    bool LoadFeeds( TPackageFeedVector& feeds ) const;

    /**
     *  The packages of a snapshot a feed asks for: those required, the build tools, and everything of the feed those
     *  depend on. Dependencies the feed does not have are left to the system. False when a requirement is not in the
     *  snapshot.
     */
    static bool SelectPackages( const CPackageFeed& feed          ,
                                const CPackageSnapshot& available ,
                                CPackageSnapshot& selected        );

    /**
     *  The text as the content of a quoted CMake argument ("..."): backslashes, quotes, '$' and ';' escaped, line ends
     *  as \n, so that a name from a package cannot end the argument, refer to a variable or split a list
     */
    static CORE::CString EscapeCMakeQuotedArgument( const CORE::CString& text );

    private:

    /** Holds the lock of the packages dir for its lifetime. Nesting is fine: the outermost one takes it, the last one gives it up */
    class CLockScope
    {
        public:
        explicit CLockScope( const CPackageManager& manager );
        ~CLockScope();
        bool IsHeld( void ) const;

        private:
        CLockScope( const CLockScope& src );
        CLockScope& operator=( const CLockScope& src );
        const CPackageManager& m_manager;
        bool m_held;
    };
    friend class CLockScope;

    bool AcquireLock( void ) const;
    void ReleaseLock( void ) const;

    CPackageManager( const CPackageManager& src );
    CPackageManager& operator=( const CPackageManager& src );

    CORE::CString GetPathInPackagesDir( const CORE::CString& name ) const;

    struct SDefinition
    {
        CORE::CString feedName;
        CPackageFeed::SRequirement requirement;
    };
    typedef std::vector< SDefinition > TDefinitionVector;

    /** Reads the Package elements of the ModuleInfo.xml in the packages dir. Nothing to read is no failure */
    bool LoadDefinitions( TDefinitionVector& definitions ) const;

    bool SaveLock( const TStringToPackageSnapshotMap& lock, const TPackageFeedVector& feeds ) const;

    bool FetchFeed( const CPackageFeed& feed, const CPackageSnapshot& locked ) const;

    bool IsFeedFetched( const CPackageFeed& feed, const CPackageSnapshot& locked ) const;

    bool WriteCMakeFile( const TPackageFeedVector& feeds ) const;

    /**
     *  Records the description of the packages of definitions in the lock where it is missing: taken from the package dir
     *  where the package was fetched, otherwise from a package unpacked for it alone. Needs the network in the latter case.
     *  Only for the definitions with one of the aliases, all of them when there are none. Sets changed when something was recorded.
     */
    bool CompleteDescriptions( const TPackageFeedVector& feeds, const CORE::CStringSet& moduleAliases, TStringToPackageSnapshotMap& lock, bool& changed ) const;

    /** Writes the description from the lock into the dir of every package of a definition that is not fetched for the targets */
    bool WriteStoredDescriptions( const TPackageFeedVector& feeds, const CORE::CStringSet& moduleAliases, const TStringToPackageSnapshotMap& lock, bool mustBeComplete ) const;

    CORE::CString m_packagesDir;
    CORE::CStringSet m_targetPlatforms;
    CORE::UInt32 m_lockWaitSeconds;
    mutable CORE::CSingleInstance* m_lock;
    mutable CORE::UInt32 m_lockDepth;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */
