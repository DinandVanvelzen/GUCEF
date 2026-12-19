/*
 *  AssetWorkbenchLib: the picture of the UV checker and the pictures a material script names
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

#include <ctype.h>
#include <string.h>

#include "AssetWorkbenchLib_CWorkbenchMaterials.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
CWorkbenchMaterials::MakeCheckerPicture( void )
{GUCEF_TRACE;

    const UInt32 size = 256;
    const UInt32 cells = 8;
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            const UInt32 cellX = x * cells / size;
            const UInt32 cellY = y * cells / size;
            const bool dark = 0 != ( ( cellX + cellY ) & 1 );
            const Float32 u = (Float32) x / (Float32) size;
            const Float32 v = (Float32) y / (Float32) size;
            const Float32 shade = dark ? 0.55f : 1.0f;
            UInt8* pixel = data + ( y * size + x ) * 4;
            pixel[ 0 ] = (UInt8) ( 255.0f * shade * ( 0.35f + 0.65f * u ) );
            pixel[ 1 ] = (UInt8) ( 255.0f * shade * ( 0.35f + 0.65f * v ) );
            pixel[ 2 ] = (UInt8) ( 255.0f * shade * 0.45f );
            pixel[ 3 ] = 255;
        }
    }
    return picture;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMaterials::GetScriptTextureNames( const CORE::CString& scriptText, GUCEF::set< CORE::CString >& names )
{GUCEF_TRACE;

    const char* chars = scriptText.C_String();
    const size_t size = scriptText.ByteSize() > 0 ? (size_t) scriptText.ByteSize() - 1 : 0;
    const char keyword[] = "texture";
    const size_t keywordSize = sizeof( keyword ) - 1;
    for ( size_t i=0; i+keywordSize<size; ++i )
    {
        if ( 0 != strncmp( chars + i, keyword, keywordSize ) )
            continue;
        // a word of its own: "texture_unit", "texture_alias" and the like are other words
        if ( ( i > 0 && !isspace( (unsigned char) chars[ i - 1 ] ) ) || !isspace( (unsigned char) chars[ i + keywordSize ] ) )
            continue;
        size_t start = i + keywordSize;
        while ( start < size && ( ' ' == chars[ start ] || '\t' == chars[ start ] ) )
            ++start;
        size_t end = start;
        if ( start < size && '"' == chars[ start ] )
        {
            ++start;
            end = start;
            while ( end < size && '"' != chars[ end ] && '\n' != chars[ end ] )
                ++end;
        }
        else
        {
            while ( end < size && !isspace( (unsigned char) chars[ end ] ) )
                ++end;
        }
        if ( end > start )
            names.insert( CORE::CString( chars + start, (UInt32) ( end - start ) ) );
        i = end;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
