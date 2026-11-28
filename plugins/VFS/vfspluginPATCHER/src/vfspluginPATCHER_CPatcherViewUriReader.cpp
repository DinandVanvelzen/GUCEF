/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CURIRESOURCEACCESSORFACTORY_H
#include "gucefCORE_CUriResourceAccessorFactory.h"
#define GUCEF_CORE_CURIRESOURCEACCESSORFACTORY_H
#endif /* GUCEF_CORE_CURIRESOURCEACCESSORFACTORY_H ? */

#ifndef GUCEF_CORE_CURI_H
#include "gucefCORE_CUri.h"
#define GUCEF_CORE_CURI_H
#endif /* GUCEF_CORE_CURI_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "vfspluginPATCHER_CPatcherViewUriReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

VFS::CVfsCallResult
GetAccessor( const CORE::CString& uriText, const CORE::CUri& uri, CORE::CUriResourceAccessorFactory::TProductPtr& accessor )
{GUCEF_TRACE;

    if ( uri.GetScheme().IsNULLOrEmpty() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_INVALID_PATH, "\"" + uriText + "\" is not a URI with a scheme" );

    accessor = CORE::CCoreGlobal::Instance()->GetUriResourceAccessorFactory().CreateAccessor( uri );
    if ( accessor.IsNULL() )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "there is no accessor for URIs of the scheme \"" + uri.GetScheme() +
                                    "\" (http and https need the web module of the application to be loaded)" );
    return VFS::CVfsCallResult();
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewUriReader::ReadWhole( const CORE::CString& uriText, UInt32 maxBytes, CORE::CDynamicBuffer& content, bool& tooLarge )
{GUCEF_TRACE;

    content.Clear( true );
    tooLarge = false;

    CORE::CUri uri( uriText );
    CORE::CUriResourceAccessorFactory::TProductPtr accessor;
    VFS::CVfsCallResult result = GetAccessor( uriText, uri, accessor );
    if ( !result.IsSuccess() )
        return result;

    // one byte more than allowed tells a resource that is too large without reading all of it
    const Int64 bytesToGet = (Int64) maxBytes + 1;
    if ( !accessor->GetPartialResource( uri, 0, bytesToGet, content ) )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "\"" + uriText + "\" cannot be read" );

    if ( (UInt64) content.GetDataSize() > (UInt64) maxBytes )
    {
        tooLarge = true;
        content.Clear( true );
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_TOO_LONG, "\"" + uriText + "\" has more than " + CORE::ToString( maxBytes ) + " bytes" );
    }
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
CPatcherViewUriReader::ReadRange( const CORE::CString& uriText, UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead )
{GUCEF_TRACE;

    bytesRead = 0;
    if ( 0 == length )
        return VFS::CVfsCallResult();
    if ( GUCEF_NULL == buffer )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "no buffer to read into" );

    CORE::CUri uri( uriText );
    CORE::CUriResourceAccessorFactory::TProductPtr accessor;
    VFS::CVfsCallResult result = GetAccessor( uriText, uri, accessor );
    if ( !result.IsSuccess() )
        return result;

    CORE::CDynamicBuffer received( length, true );
    if ( !accessor->GetPartialResource( uri, offset, (Int64) length, received ) )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "\"" + uriText + "\" cannot be read at " + CORE::ToString( offset ) );

    // an accessor that ignores the range (a server that answers with the whole resource) gives more: only what was asked is taken
    UInt32 got = received.GetDataSize();
    if ( got > length )
        got = length;
    if ( got > 0 )
        ::memcpy( buffer, received.GetConstBufferPtr(), got );
    bytesRead = got;
    return VFS::CVfsCallResult();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewUriReader::AsDirectory( const CORE::CString& baseUri )
{GUCEF_TRACE;

    if ( baseUri.IsNULLOrEmpty() || '/' == baseUri[ baseUri.Length() - 1 ] )
        return baseUri;
    return baseUri + "/";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewUriReader::Join( const CORE::CString& baseUri, const CORE::CString& relativePath )
{GUCEF_TRACE;

    return AsDirectory( baseUri ) + relativePath;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
