/*
 *  AssetConverterLib: the names of cooked files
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

#include "AssetConverterLib_CCookedFileNames.h"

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

CORE::CString
CCookedFileNames::Sanitize( const CORE::CString& name, const CORE::CString& fallback )
{GUCEF_TRACE;

    CORE::CString result;
    const char* c = name.C_String();
    for ( ; GUCEF_NULL != c && '\0' != *c; ++c )
    {
        const unsigned char ch = (unsigned char) *c;
        if ( ch < 32 || '"' == ch || '\\' == ch || '/' == ch || ':' == ch || '*' == ch || '?' == ch || '<' == ch || '>' == ch || '|' == ch || '&' == ch || '\'' == ch )
            result += '_';
        else
            result += *c;
    }
    result = result.Trim( true ).Trim( false );
    while ( result.Length() > 0 && '.' == result[ result.Length()-1 ] )
        result = result.CutChars( 1, false );
    if ( result.IsNULLOrEmpty() || "." == result || ".." == result )
        return fallback;
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedFileNames::SanitizePath( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = CVfsPaths::Normalize( path ).ParseElements( '/', false );
    CORE::CString result;
    for ( size_t i=0; i<parts.size(); ++i )
        result = CVfsPaths::Join( result, Sanitize( parts[ i ], "_" ) );
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedFileNames::ToOutputPath( const CORE::CString& name, const CORE::CString& resourcePath )
{GUCEF_TRACE;

    const CORE::CString path = CVfsPaths::Normalize( name );
    const CORE::CString prefix = CVfsPaths::Normalize( resourcePath );
    CORE::CString relative;
    if ( !prefix.IsNULLOrEmpty() && CVfsPaths::MakeRelative( prefix, path, relative ) )
        return relative;
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedFileNames::ToResourceName( const CORE::CString& outputPath, const CORE::CString& resourcePath )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::Normalize( resourcePath ), CVfsPaths::Normalize( outputPath ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
