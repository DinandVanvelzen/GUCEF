/*
 *  vfspluginCFB_TestApp: tests of the compound file VFS plugin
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include "TestCfbWriter.h"
#include "TestArchiveConformance.h"
#include "TestCfbConformance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace {

/** a compound file made of the reference tree, loaded as an archive object */
class CCfbConformanceFixture : public CArchiveConformanceFixture
{
    public:

    CCfbConformanceFixture( UInt16 version, CTestCfbWriter::EFragmentation fragmentation, const CORE::CString& name )
        : CArchiveConformanceFixture()
        , m_version( version )
        , m_fragmentation( fragmentation )
        , m_name( name )
        , m_dir()
        , m_path()
        , m_tree( false )
        , m_capabilities()
        , m_archive()
    {
        m_capabilities.isWritable = false;
        m_capabilities.supportsDirectoryWatching = false;
        m_capabilities.hasModificationTimes = false;
        m_capabilities.canMutateTree = false;
        m_capabilities.canProvideOutsidePath = false;
        m_capabilities.supportsFileHash = true;
        m_capabilities.fileHashIsMd5 = true;
        m_capabilities.supportsFileMetaData = true;
        m_capabilities.honoursMaxListEntries = true;
        m_capabilities.dirListHonoursIncludePath = true;
        m_capabilities.dirListRecursesIntoSubDirs = true;
        m_capabilities.dirEntriesHaveTrailingSeparator = true;
        m_capabilities.confinesPathsToArchive = true;
        m_capabilities.readHandlesRefuseWrites = true;
        m_capabilities.supportsLargeFiles = false;
        m_capabilities.storesEmptyFiles = false;
        m_capabilities.supportsPartialWrites = false;
        m_capabilities.supportsAtomicMove = false;
        m_capabilities.supportsDirOperations = false;
        m_capabilities.supportsConcurrentCallers = true;
    }

    virtual ~CCfbConformanceFixture() GUCEF_VIRTUAL_OVERRIDE
    {
        Teardown();
    }

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_name;
    }

    virtual bool Setup( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        Teardown();
        m_dir = CORE::CombinePath( CORE::TempDir(), "vfspluginCFB_Conformance" );
        CORE::CreateDirs( m_dir );
        m_path = CORE::CombinePath( m_dir, "tree.bin" );

        CTestCfbWriter writer( m_version );
        writer.SetFragmentation( m_fragmentation );
        GUCEF::map< CORE::CString, UInt32 > storages;

        const CArchiveConformanceTree::TEntryVector& entries = m_tree.GetEntries();
        for ( CArchiveConformanceTree::TEntryVector::const_iterator i = entries.begin(); i != entries.end(); ++i )
        {
            if ( (*i).isDirectory )
            {
                EnsureStorage( writer, storages, (*i).path );
                continue;
            }

            CORE::CDynamicBuffer content;
            if ( (*i).size > 0 )
            {
                content.SetDataSize( (UInt32) (*i).size );
                CArchiveConformanceTree::FillEntryContent( *i, 0, content.GetBufferPtr(), (UInt32) (*i).size );
            }
            const CORE::CString parent = CArchiveConformanceTree::ParentPath( (*i).path );
            const UInt32 parentIndex = EnsureStorage( writer, storages, parent );
            writer.AddStream( parentIndex, LastSegment( (*i).path ), content );
        }

        if ( !writer.BuildToFile( m_path ) )
            return false;

        VFS::CArchiveSettings settings;
        settings.SetArchiveName( "conformance" );
        settings.SetArchivePath( m_path );
        settings.SetActualArchivePath( m_path );
        settings.SetArchiveType( "cfb" );
        m_archive = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchive( "cfb" );
        if ( m_archive.IsNULL() || !m_archive->LoadArchive( settings ) )
        {
            m_archive.Unlink();
            return false;
        }
        return true;
    }

    virtual void Teardown( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_archive.IsNULL() )
        {
            m_archive->UnloadArchive();
            m_archive.Unlink();
        }
        if ( !m_path.IsNULLOrEmpty() )
        {
            CORE::DeleteFile( m_path );
            m_path.Clear();
        }
    }

    virtual VFS::CArchive* GetArchive( void ) GUCEF_VIRTUAL_OVERRIDE { return m_archive.GetPointerAlways(); }
    virtual const CArchiveConformanceTree& GetTree( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_tree; }
    virtual const CArchiveConformanceCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_capabilities; }

    private:

    static CORE::CString LastSegment( const CORE::CString& path )
    {
        const Int32 slash = path.HasChar( '/', false );
        return slash < 0 ? path : path.CutChars( (UInt32) slash + 1, true );
    }

    static UInt32 EnsureStorage( CTestCfbWriter& writer, GUCEF::map< CORE::CString, UInt32 >& storages, const CORE::CString& path )
    {
        if ( path.IsNULLOrEmpty() )
            return 0;
        GUCEF::map< CORE::CString, UInt32 >::const_iterator found = storages.find( path );
        if ( found != storages.end() )
            return (*found).second;
        const UInt32 parentIndex = EnsureStorage( writer, storages, CArchiveConformanceTree::ParentPath( path ) );
        const UInt32 index = writer.AddStorage( parentIndex, LastSegment( path ) );
        storages[ path ] = index;
        return index;
    }

    UInt16 m_version;
    CTestCfbWriter::EFragmentation m_fragmentation;
    CORE::CString m_name;
    CORE::CString m_dir;
    CORE::CString m_path;
    CArchiveConformanceTree m_tree;
    CArchiveConformanceCapabilities m_capabilities;
    VFS::CVFS::TArchivePtr m_archive;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCfbConformanceTests( void )
{GUCEF_TRACE;

    CCfbConformanceFixture version3( 3, CTestCfbWriter::FRAGMENTATION_NONE, "Cfb (version 3)" );
    PerformArchiveConformanceSuite( version3 );
    CCfbConformanceFixture version3Shuffled( 3, CTestCfbWriter::FRAGMENTATION_SHUFFLED, "Cfb (version 3, shuffled sectors)" );
    PerformArchiveConformanceSuite( version3Shuffled );
    CCfbConformanceFixture version4( 4, CTestCfbWriter::FRAGMENTATION_NONE, "Cfb (version 4)" );
    PerformArchiveConformanceSuite( version4 );
    CCfbConformanceFixture version4Shuffled( 4, CTestCfbWriter::FRAGMENTATION_SHUFFLED, "Cfb (version 4, shuffled sectors)" );
    PerformArchiveConformanceSuite( version4Shuffled );
}

/*-------------------------------------------------------------------------*/
