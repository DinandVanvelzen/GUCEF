/*
 *  AssetConverterLib: finds and replaces references in one file format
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

#include "AssetConverterLib_CIPackBuildReferenceCodec.h"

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

CIPackBuildReferenceCodec::CIPackBuildReferenceCodec( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPackBuildReferenceCodec::~CIPackBuildReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CIPackBuildReferenceCodec::ToText( const char* bytes, size_t length )
{GUCEF_TRACE;

    if ( GUCEF_NULL == bytes || 0 == length )
        return CORE::CString::Empty;
    GUCEF::vector< char > text( bytes, bytes + length );
    text.push_back( '\0' );
    return CORE::CString( &text[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildReferenceCodec::GetFileText( const CORE::CDynamicBuffer& file, const char*& text, UInt32& size, UInt32& start, CORE::CString& reason )
{GUCEF_TRACE;

    size = file.GetDataSize();
    text = size > 0 ? static_cast< const char* >( file.GetConstBufferPtr() ) : "";
    start = ( size >= 3 && 0 == memcmp( text, "\xEF\xBB\xBF", 3 ) ) ? 3 : 0;
    if ( size > 0 && GUCEF_NULL != memchr( text, '\0', size ) )
    {
        reason = "The file is not a text file: it holds a zero byte";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
