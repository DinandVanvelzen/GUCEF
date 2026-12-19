/*
 *  assetpluginASSIMP: CAssimpVfsIOSystem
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "assetpluginASSIMP_CAssimpVfsIOStream.h"
#include "assetpluginASSIMP_CAssimpVfsIOSystem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssimpVfsIOSystem::CAssimpVfsIOSystem( void )
    : Assimp::IOSystem()
    , m_openedFiles()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssimpVfsIOSystem::~CAssimpVfsIOSystem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssimpVfsIOSystem::Collapse( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString::StringVector parts = ASSETCONVERTER::CVfsPaths::Normalize( path ).ParseElements( '/', false );
    CORE::CString::StringVector kept;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( "." == parts[ i ] || parts[ i ].IsNULLOrEmpty() )
            continue;
        if ( ".." == parts[ i ] )
        {
            if ( !kept.empty() )
                kept.pop_back();
            continue;
        }
        kept.push_back( parts[ i ] );
    }
    CORE::CString result;
    for ( size_t i=0; i<kept.size(); ++i )
    {
        if ( i > 0 )
            result += "/";
        result += kept[ i ];
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssimpVfsIOSystem::ResolveFile( const char* file )
{GUCEF_TRACE;

    if ( GUCEF_NULL == file || '\0' == file[ 0 ] )
        return CORE::CString::Empty;

    const CORE::CString path = Collapse( CORE::CString( file ) );
    if ( path.IsNULLOrEmpty() )
        return CORE::CString::Empty;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( path ) )
        return path;

    // the name of the file in another case: the files of the folder are compared without regard to the case
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( path );
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( path ).Lowercase();
    VFS::CVFS::TStringVector names;
    if ( !vfs.GetFileList( names, folder, false, false, VFS::CString::Empty, GUCEF_UINT32MAX ) )
        return CORE::CString::Empty;
    for ( size_t n=0; n<names.size(); ++n )
        if ( ASSETCONVERTER::CVfsPaths::NameOf( names[ n ] ).Lowercase() == name )
            return ASSETCONVERTER::CVfsPaths::Join( folder, ASSETCONVERTER::CVfsPaths::NameOf( names[ n ] ) );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssimpVfsIOSystem::Exists( const char* file ) const
{GUCEF_TRACE;

    return !ResolveFile( file ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

char
CAssimpVfsIOSystem::getOsSeparator( void ) const
{GUCEF_TRACE;

    return '/';
}

/*-------------------------------------------------------------------------*/

Assimp::IOStream*
CAssimpVfsIOSystem::Open( const char* file, const char* mode )
{GUCEF_TRACE;

    // read only: a mode with 'w', 'a' or '+' asks for a file to change
    if ( GUCEF_NULL != mode && GUCEF_NULL != strpbrk( mode, "wa+" ) )
        return GUCEF_NULL;

    const CORE::CString path = ResolveFile( file );
    if ( path.IsNULLOrEmpty() )
        return GUCEF_NULL;

    VFS::TBasicVfsResourcePtr resource = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( path, "rb", false );
    if ( resource.IsNULL() )
        return GUCEF_NULL;

    CAssimpVfsIOStream* stream = GUCEF_NEW CAssimpVfsIOStream( resource );
    if ( !stream->IsValid() )
    {
        GUCEF_DELETE stream;
        return GUCEF_NULL;
    }

    bool known = false;
    for ( size_t f=0; f<m_openedFiles.size() && !known; ++f )
        known = m_openedFiles[ f ] == path;
    if ( !known )
        m_openedFiles.push_back( path );
    return stream;
}

/*-------------------------------------------------------------------------*/

void
CAssimpVfsIOSystem::Close( Assimp::IOStream* stream )
{GUCEF_TRACE;

    GUCEF_DELETE stream;
}

/*-------------------------------------------------------------------------*/

bool
CAssimpVfsIOSystem::ComparePaths( const char* one, const char* second ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == one || GUCEF_NULL == second )
        return false;
    return Collapse( CORE::CString( one ) ).Lowercase() == Collapse( CORE::CString( second ) ).Lowercase();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CAssimpVfsIOSystem::GetOpenedFiles( void ) const
{GUCEF_TRACE;

    return m_openedFiles;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
