/*
 *  AssetConverterLib: finds the file of a texture that a source asset names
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

#include <string.h>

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

#include "AssetConverterLib_CTextureFileResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
CommonPrefix( const CORE::CString& a, const CORE::CString& b )
{
    const UInt32 lengthA = a.ByteSize() > 0 ? a.ByteSize() - 1 : 0;
    const UInt32 lengthB = b.ByteSize() > 0 ? b.ByteSize() - 1 : 0;
    UInt32 length = 0;
    while ( length < lengthA && length < lengthB && a.C_String()[ length ] == b.C_String()[ length ] )
        ++length;
    return length;
}

/*-------------------------------------------------------------------------*/

CTextureFileResolver::CTextureFileResolver( const CORE::CString& sourcePath, const CAssetPackContext& context )
    : m_folder( CVfsPaths::FolderOf( sourcePath ) )
    , m_context( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureFileResolver::~CTextureFileResolver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CTextureFileResolver::Resolve( const CORE::CString& name ) const
{GUCEF_TRACE;

    CORE::CString path = name.ReplaceChar( '\\', '/' );
    if ( path.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    // the drive of a Windows path means nothing here
    if ( path.ByteSize() > 3 && ':' == path.C_String()[ 1 ] )
        path = path.CutChars( 2, true );
    while ( !path.IsNULLOrEmpty() && '/' == path.C_String()[ 0 ] )
        path = path.CutChars( 1, true );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString fileName = CVfsPaths::NameOf( path );
    const CORE::CString above = CVfsPaths::FolderOf( m_folder );

    CORE::CString candidates[ 3 ];
    candidates[ 0 ] = CVfsPaths::Join( m_folder, path );
    candidates[ 1 ] = CVfsPaths::Join( above, path );
    candidates[ 2 ] = CVfsPaths::Join( m_folder, fileName );
    for ( UInt32 c=0; c<3; ++c )
        if ( !candidates[ c ].IsNULLOrEmpty() && vfs.FileExists( candidates[ c ] ) )
            return candidates[ c ];

    CORE::CString::StringVector found;
    if ( fileName.IsNULLOrEmpty() || !m_context.FindFilesByName( fileName, found ) )
        return CORE::CString::Empty;
    CORE::CString best;
    UInt32 bestLength = 0;
    for ( size_t f=0; f<found.size(); ++f )
    {
        const UInt32 length = CommonPrefix( found[ f ], m_folder );
        if ( best.IsNULLOrEmpty() || length > bestLength )
        {
            best = found[ f ];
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

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
