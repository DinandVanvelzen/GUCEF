/*
 *  gucefGUPPACK_TestApp: GUCEF tests of the guppack library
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#include "gucefGUPPACK_CGupPackEntryDigest.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "gucefGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#include "TestPackMounts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

static const char* SettingBlockCacheBytes = "blockCacheBytes";
static const char* SettingVerifyBlocks = "verifyBlocks";
static const char* SettingPatches = "guppack.patches";

/*-------------------------------------------------------------------------*/

CTestPackMounts::CMount::CMount( void )
    : name()
    , mountPath()
    , set()
    , tree()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestPackMounts::CTestPackMounts( void )
    : m_lock()
    , m_rootDirectories()
    , m_rootAliases()
    , m_mounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestPackMounts::~CTestPackMounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::AddRoot( const CORE::CString& directory ,
                          const CORE::CString& name      ,
                          bool writeable                 ,
                          bool recursive                 ,
                          const CORE::CString& alias     )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_rootDirectories.push_back( directory );
    m_rootAliases.push_back( NormalizePath( alias ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestPackMounts::NormalizePath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( result.ByteSize() > 1 && result.C_String()[ 0 ] == '/' )
        result = result.CutChars( 1, true );
    while ( result.ByteSize() > 1 && result.C_String()[ result.ByteSize() - 2 ] == '/' )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestPackMounts::ResolveArchivePath( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CString normalized = NormalizePath( path );
    for ( size_t i = 0; i < m_rootAliases.size(); ++i )
    {
        const CORE::CString& alias = m_rootAliases[ i ];
        if ( normalized == alias )
            return m_rootDirectories[ i ];
        if ( normalized.ByteSize() > alias.ByteSize() && 0 == strncmp( normalized.C_String(), alias.C_String(), alias.ByteSize() - 1 ) && normalized.C_String()[ alias.ByteSize() - 1 ] == '/' )
            return CORE::CombinePath( m_rootDirectories[ i ], normalized.CutChars( alias.ByteSize(), true ) );
    }
    return path;
}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::MountArchive( const CORE::CString& name        ,
                               const CORE::CString& archivePath ,
                               const CORE::CString& type        ,
                               const CORE::CString& mountPath   ,
                               bool writeable                   ,
                               bool autoMount                   )
{GUCEF_TRACE;

    CTestMountSettings settings;
    settings.SetArchiveName( name );
    settings.SetArchivePath( archivePath );
    settings.SetArchiveType( type );
    settings.SetMountPath( mountPath );
    settings.SetWriteableRequested( writeable );
    return MountArchive( settings );
}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::MountArchive( const CTestMountSettings& settings )
{GUCEF_TRACE;

    // a pack is read only, and a mount path is served by one mount
    if ( settings.GetWriteableRequested() || settings.GetArchiveType() != "guppack" )
        return false;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString mountPath = NormalizePath( settings.GetMountPath().IsNULLOrEmpty() ? settings.GetArchiveName() : settings.GetMountPath() );
    for ( size_t i = 0; i < m_mounts.size(); ++i )
        if ( m_mounts[ i ]->name == settings.GetArchiveName() )
            return false;

    GUCEF::CORE::CString::StringVector patchNames;
    const CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
    if ( specific.HasKey( SettingPatches ) )
        patchNames = specific.GetValue( SettingPatches ).AsString().ParseElements( ',', false );

    GUPPACK::CGupPackLoader loader;
    if ( specific.HasKey( SettingBlockCacheBytes ) )
        loader.SetBlockCacheBytes( specific.GetValue( SettingBlockCacheBytes ).AsUInt64( 16 * 1024 * 1024 ) );
    if ( specific.HasKey( SettingVerifyBlocks ) && specific.GetValue( SettingVerifyBlocks ).AsString().Lowercase() == "always" )
        loader.SetVerifyBlocks( true );
    loader.SetPolicyPath( settings.GetMountPath().IsNULLOrEmpty() ? settings.GetArchiveName() : settings.GetMountPath() );

    TMountPtr mount( GUCEF_NEW CMount() );
    if ( !loader.LoadSet( ResolveArchivePath( settings.GetArchivePath() ), patchNames, mount->set ) )
        return false;
    mount->name = settings.GetArchiveName();
    mount->mountPath = mountPath;
    mount->tree.Build( mount->set );
    m_mounts.push_back( mount );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::UnmountArchiveByName( const CORE::CString& name )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i = 0; i < m_mounts.size(); ++i )
    {
        if ( m_mounts[ i ]->name == name )
        {
            m_mounts.erase( m_mounts.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CTestPackMounts::TMountPtr
CTestPackMounts::FindMount( const CORE::CString& path, CORE::CString& pathInMount ) const
{GUCEF_TRACE;

    const CORE::CString normalized = NormalizePath( path );
    TMountPtr best;
    for ( size_t i = 0; i < m_mounts.size(); ++i )
    {
        const CORE::CString& mountPath = m_mounts[ i ]->mountPath;
        const UInt32 length = mountPath.ByteSize() > 0 ? mountPath.ByteSize() - 1 : 0;
        const UInt32 pathLength = normalized.ByteSize() > 0 ? normalized.ByteSize() - 1 : 0;
        if ( pathLength < length || 0 != strncmp( normalized.C_String(), mountPath.C_String(), length ) )
            continue;
        if ( pathLength > length && normalized.C_String()[ length ] != '/' )
            continue;
        if ( best.IsNULL() || mountPath.ByteSize() > best->mountPath.ByteSize() )
        {
            best = m_mounts[ i ];
            pathInMount = pathLength > length ? normalized.CutChars( length + 1, true ) : CORE::CString::Empty;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::FileExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString inMount;
    TMountPtr mount = FindMount( path, inMount );
    UInt32 id = 0;
    return !mount.IsNULL() && mount->set.ResolveFile( inMount, id );
}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::DirExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString inMount;
    TMountPtr mount = FindMount( path, inMount );
    return !mount.IsNULL() && mount->tree.DirectoryExists( inMount );
}

/*-------------------------------------------------------------------------*/

UInt64
CTestPackMounts::GetFileSize( const CORE::CString& path ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString inMount;
    TMountPtr mount = FindMount( path, inMount );
    UInt32 id = 0;
    if ( mount.IsNULL() || !mount->set.ResolveFile( inMount, id ) )
        return 0;
    return mount->set.GetEntry( id ).size;
}

/*-------------------------------------------------------------------------*/

bool
CTestPackMounts::GetFileSha256( const CORE::CString& path, UInt8* digest32 ) const
{GUCEF_TRACE;

    TMountPtr mount;
    UInt32 id = 0;
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString inMount;
        mount = FindMount( path, inMount );
        if ( mount.IsNULL() || !mount->set.ResolveFile( inMount, id ) )
            return false;
    }
    UInt32 localEntry = 0;
    GUPPACK::TGupPackReaderPtr reader = mount->set.GetReaderOf( id, localEntry );
    return GUPPACK::CGupPackEntryDigest::Sha256( reader, localEntry, digest32 );
}

/*-------------------------------------------------------------------------*/

TTestPackResourcePtr
CTestPackMounts::GetFile( const CORE::CString& path, const char* mode, bool overwrite ) const
{GUCEF_TRACE;

    // read only
    if ( GUCEF_NULL == mode || *mode != 'r' )
        return TTestPackResourcePtr();

    TMountPtr mount;
    UInt32 id = 0;
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString inMount;
        mount = FindMount( path, inMount );
        if ( mount.IsNULL() || !mount->set.ResolveFile( inMount, id ) )
            return TTestPackResourcePtr();
    }
    UInt32 localEntry = 0;
    GUPPACK::TGupPackReaderPtr reader = mount->set.GetReaderOf( id, localEntry );
    CORE::IOAccessPtr access( GUCEF_NEW GUPPACK::CGupPackEntryIOAccess( reader, localEntry ) );
    return TTestPackResourcePtr( GUCEF_NEW CTestPackResource( access ) );
}

/*-------------------------------------------------------------------------*/

void
CTestPackMounts::ListDirectory( TStringVector& list, const CMount& mount, const CORE::CString& dirKey, const CORE::CString& rootKey, const CORE::CString& relativePrefix, bool wantDirs, bool recursive, bool includePath ) const
{GUCEF_TRACE;

    const GUPPACK::CGupPackDirectoryTree::TChildVector* children = mount.tree.GetChildren( dirKey );
    if ( GUCEF_NULL == children )
        return;
    for ( GUPPACK::CGupPackDirectoryTree::TChildVector::const_iterator c = children->begin(); c != children->end(); ++c )
    {
        const CORE::CString& childName = (*c).GetName();
        const CORE::CString relativePath = relativePrefix.IsNULLOrEmpty() ? childName : relativePrefix + "/" + childName;
        if ( (*c).IsDirectory() == wantDirs )
        {
            CORE::CString listed = wantDirs ? relativePath : childName;
            if ( includePath )
                listed = "/" + CORE::CombinePath( mount.mountPath, rootKey.IsNULLOrEmpty() ? relativePath : rootKey + "/" + relativePath );
            if ( wantDirs )
                listed += '/';
            list.push_back( listed );
        }
        if ( recursive && (*c).IsDirectory() )
            ListDirectory( list, mount, dirKey.IsNULLOrEmpty() ? childName : dirKey + "/" + childName, rootKey, relativePath, wantDirs, recursive, includePath );
    }
}

/*-------------------------------------------------------------------------*/

void
CTestPackMounts::GetFileList( TStringVector& list, const CORE::CString& location, bool recursive, bool includePath, const CORE::CString::StringSet& filters ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString inMount;
    TMountPtr mount = FindMount( location, inMount );
    if ( !mount.IsNULL() )
        ListDirectory( list, *mount, GUPPACK::CGupPackDirectoryTree::NormalizeDirectoryPath( inMount ), GUPPACK::CGupPackDirectoryTree::NormalizeDirectoryPath( inMount ), CORE::CString::Empty, false, recursive, includePath );
}

/*-------------------------------------------------------------------------*/

void
CTestPackMounts::GetDirList( TStringVector& list, const CORE::CString& location, bool recursive, bool includePath, const CORE::CString::StringSet& filters ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString inMount;
    TMountPtr mount = FindMount( location, inMount );
    if ( !mount.IsNULL() )
        ListDirectory( list, *mount, GUPPACK::CGupPackDirectoryTree::NormalizeDirectoryPath( inMount ), GUPPACK::CGupPackDirectoryTree::NormalizeDirectoryPath( inMount ), CORE::CString::Empty, true, recursive, includePath );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------*/
