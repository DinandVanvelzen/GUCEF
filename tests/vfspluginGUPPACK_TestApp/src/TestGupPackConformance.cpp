/*
 *  vfspluginGUPPACK_TestApp: tests of the guppack VFS plugin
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

#ifndef GUCEF_CORE_CROIOACCESS_H
#include "CROIOAccess.h"
#define GUCEF_CORE_CROIOACCESS_H
#endif /* GUCEF_CORE_CROIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#include "vfspluginGUPPACK_CGupPackArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H ? */

#include "TestArchiveConformance.h"
#include "TestGupPackConformance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::GUPPACK;
using namespace GUCEF::VFSPLUGIN::GUPPACK;

namespace {

/** the content of an entry of the reference tree, as a stream that the builder reads */
class CTreeSource : public CORE::CROIOAccess
{
    public:

    explicit CTreeSource( const CArchiveConformanceTree::SEntry& entry )
        : CORE::CROIOAccess(), m_entry( entry ), m_pos( 0 ) {}

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE { m_pos = 0; }
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual UInt32 Read( void* dest, UInt32 esize, UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt64 wanted = (UInt64) esize * elements;
        const UInt64 left = m_entry.size - m_pos;
        if ( wanted > left )
            wanted = left;
        if ( wanted > 0x10000000u )
            wanted = 0x10000000u;
        CArchiveConformanceTree::FillEntryContent( m_entry, m_pos, dest, (UInt32) wanted );
        m_pos += wanted;
        return esize > 0 ? (UInt32) ( wanted / esize ) : 0;
    }

    virtual UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_pos; }
    virtual Int32 Seek( Int64 offset, Int32 origin ) GUCEF_VIRTUAL_OVERRIDE { return -1; }
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE { char c = 0; Read( &c, 1, 1 ); return c; }
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_pos >= m_entry.size; }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_entry.size; }
    virtual MT::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CTreeSource( m_entry ); }

    private:

    CArchiveConformanceTree::SEntry m_entry;
    UInt64 m_pos;
};

/*-------------------------------------------------------------------------*/

/** a guppack made of the reference tree, mounted as an archive object */
class CGupPackConformanceFixture : public CArchiveConformanceFixture
{
    public:

    explicit CGupPackConformanceFixture( EGupPackCompressionScope scope )
        : CArchiveConformanceFixture()
        , m_scope( scope )
        , m_dir()
        , m_packPath()
        , m_tree( false )
        , m_capabilities()
        , m_archive( GUCEF_NULL )
    {
        m_capabilities.isWritable = false;
        m_capabilities.supportsDirectoryWatching = false;
        m_capabilities.hasModificationTimes = false;
        m_capabilities.canMutateTree = false;
        m_capabilities.canProvideOutsidePath = false;
        m_capabilities.supportsFileHash = true;
        m_capabilities.fileHashIsMd5 = true;
        m_capabilities.digestAlgorithm = VFS::CVfsDigest::ALGORITHM_SHA256;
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

    virtual ~CGupPackConformanceFixture() GUCEF_VIRTUAL_OVERRIDE
    {
        Teardown();
    }

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        switch ( m_scope )
        {
            case GUPPACK_SCOPE_BLOCK:   return "GupPack (block compressed)";
            case GUPPACK_SCOPE_STREAM:  return "GupPack (stream compressed)";
            default:                    return "GupPack (stored)";
        }
    }

    virtual bool Setup( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        Teardown();
        m_dir = CORE::CombinePath( CORE::TempDir(), "vfspluginGUPPACK_Conformance" );
        CORE::CreateDirs( m_dir );
        m_packPath = CORE::CombinePath( m_dir, "tree.guppack" );

        {
            CORE::CFileAccess output( m_packPath, "wb" );
            if ( !output.Opened() )
                return false;
            CGupPackBuilderSettings packSettings;
            packSettings.SetPackName( "conformance" );
            packSettings.SetUseSolidBlocks( ( m_scope == GUPPACK_SCOPE_BLOCK ) );
            CGupPackBuilder builder( output, packSettings );

            const CArchiveConformanceTree::TEntryVector& entries = m_tree.GetEntries();
            for ( CArchiveConformanceTree::TEntryVector::const_iterator i = entries.begin(); i != entries.end(); ++i )
            {
                if ( (*i).isDirectory )
                {
                    if ( !builder.AddDirectory( (*i).path ) )
                        return Failed( builder, (*i).path );
                    continue;
                }
                CGupPackEntrySettings settings;
                settings.SetScope( m_scope );
                CTreeSource source( *i );
                if ( !builder.AddEntry( (*i).path, source, settings ) )
                    return Failed( builder, (*i).path );
            }
            if ( !builder.Finish() )
                return Failed( builder, "Finish" );
        }

        VFS::CArchiveSettings settings;
        settings.SetArchiveName( "conformance" );
        settings.SetArchivePath( m_packPath );
        settings.SetActualArchivePath( m_packPath );
        settings.SetArchiveType( "guppack" );
        m_archive = GUCEF_NEW CGupPackArchive();
        if ( !m_archive->LoadArchive( settings ) )
        {
            GUCEF_DELETE m_archive;
            m_archive = GUCEF_NULL;
            return false;
        }
        return true;
    }

    virtual void Teardown( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL != m_archive )
        {
            m_archive->UnloadArchive();
            GUCEF_DELETE m_archive;
            m_archive = GUCEF_NULL;
        }
        if ( !m_packPath.IsNULLOrEmpty() )
        {
            CORE::DeleteFile( m_packPath );
            m_packPath.Clear();
        }
    }

    virtual VFS::CArchive* GetArchive( void ) GUCEF_VIRTUAL_OVERRIDE { return m_archive; }
    virtual const CArchiveConformanceTree& GetTree( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_tree; }
    virtual const CArchiveConformanceCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_capabilities; }

    private:

    bool Failed( CGupPackBuilder& builder, const CORE::CString& what )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackConformanceFixture: " + what + ": " + builder.GetError() );
        return false;
    }

    EGupPackCompressionScope m_scope;
    CORE::CString m_dir;
    CORE::CString m_packPath;
    CArchiveConformanceTree m_tree;
    CArchiveConformanceCapabilities m_capabilities;
    CGupPackArchive* m_archive;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackConformanceTests( void )
{GUCEF_TRACE;

    CGupPackConformanceFixture stored( GUPPACK_SCOPE_NONE );
    PerformArchiveConformanceSuite( stored );
    CGupPackConformanceFixture block( GUPPACK_SCOPE_BLOCK );
    PerformArchiveConformanceSuite( block );
    CGupPackConformanceFixture stream( GUPPACK_SCOPE_STREAM );
    PerformArchiveConformanceSuite( stream );
}

/*-------------------------------------------------------------------------*/
