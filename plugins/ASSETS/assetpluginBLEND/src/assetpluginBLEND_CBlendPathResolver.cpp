/*
 *  assetpluginBLEND: Finds the files a Blender file names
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "assetpluginBLEND_CBlendPathResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The path of a (relative) name below a folder, with '.' and '..' parts resolved */
CORE::CString
Collapse( const CORE::CString& folder, const CORE::CString& relative )
{
    CORE::CString::StringVector parts = ASSETCONVERTER::CVfsPaths::Normalize( folder ).ParseElements( '/', false );
    const CORE::CString::StringVector more = ASSETCONVERTER::CVfsPaths::Normalize( relative ).ParseElements( '/', false );
    for ( size_t i=0; i<more.size(); ++i )
    {
        if ( "." == more[ i ] )
            continue;
        if ( ".." == more[ i ] )
        {
            if ( !parts.empty() )
                parts.pop_back();
            continue;
        }
        parts.push_back( more[ i ] );
    }
    CORE::CString path;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( i > 0 )
            path += "/";
        path += parts[ i ];
    }
    return path;
}

UInt32
CommonPrefix( const CORE::CString& a, const CORE::CString& b )
{
    const char* x = a.C_String();
    const char* y = b.C_String();
    UInt32 length = 0;
    while ( '\0' != x[ length ] && x[ length ] == y[ length ] )
        ++length;
    return length;
}

}

/*-------------------------------------------------------------------------*/

CBlendPathResolver::CBlendPathResolver( const CORE::CString& blendPath, ASSETCONVERTER::CAssetPackContext& context )
    : m_blendPath( blendPath )
    , m_folder( ASSETCONVERTER::CVfsPaths::FolderOf( blendPath ) )
    , m_context( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBlendPathResolver::GetBlendPath( void ) const
{GUCEF_TRACE;

    return m_blendPath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendPathResolver::Resolve( const CORE::CString& blenderPath ) const
{GUCEF_TRACE;

    if ( blenderPath.IsNULLOrEmpty() )
        return CORE::CString::Empty;

    CORE::CString text = blenderPath.ReplaceChar( '\\', '/' );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool isRelative = text.Length() >= 2 && '/' == text.C_String()[ 0 ] && '/' == text.C_String()[ 1 ];
    if ( isRelative )
    {
        const CORE::CString candidate = Collapse( m_folder, CORE::CString( text.C_String() + 2 ) );
        if ( vfs.FileExists( candidate ) )
            return candidate;
    }

    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( text );
    if ( name.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    const CORE::CString sibling = ASSETCONVERTER::CVfsPaths::Join( m_folder, name );
    if ( vfs.FileExists( sibling ) )
        return sibling;

    CORE::CString::StringVector candidates;
    if ( !m_context.FindFilesByName( name, candidates ) )
        return CORE::CString::Empty;
    CORE::CString best;
    UInt32 bestLength = 0;
    for ( size_t c=0; c<candidates.size(); ++c )
    {
        const UInt32 length = CommonPrefix( candidates[ c ], m_folder );
        if ( best.IsNULLOrEmpty() || length > bestLength )
        {
            best = candidates[ c ];
            bestLength = length;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
