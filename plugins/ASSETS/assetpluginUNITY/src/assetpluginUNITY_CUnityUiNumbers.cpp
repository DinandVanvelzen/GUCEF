/*
 *  assetpluginUNITY: the text forms of the numbers in the UI layouts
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginUNITY_CUnityUiNumbers.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnityUiNumbers::FormatFloat( Float64 value )
{GUCEF_TRACE;

    // six decimals, then the zeros and a point at the end go; the locale of the C library may write a comma
    CORE::CString text = CORE::DoubleToString( value ).ReplaceChar( ',', '.' );
    if ( text.HasChar( '.', true ) < 0 )
        return text;
    const Int32 dot = text.HasChar( '.', true );
    if ( text.Length() > (UInt32) dot + 7 )
        text = text.SubstrFromRange( 0, (UInt32) dot + 7 );
    UInt32 end = text.Length();
    while ( end > (UInt32) dot + 1 && '0' == text[ end - 1 ] )
        --end;
    if ( end == (UInt32) dot + 1 )
        --end;
    text = text.SubstrFromRange( 0, end );
    if ( "-0" == text )
        return "0";
    return text;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiNumbers::RoundPixels( Float64 value, bool* rounded )
{GUCEF_TRACE;

    const Float64 half = value < 0.0 ? -0.5 : 0.5;
    const Int32 result = (Int32) ( value + half );
    if ( GUCEF_NULL != rounded )
    {
        const Float64 distance = value - (Float64) result;
        if ( distance > 0.01 || distance < -0.01 )
            *rounded = true;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiNumbers::ToByte( Float32 component )
{GUCEF_TRACE;

    if ( !( component > 0.0f ) )
        return 0;
    if ( component >= 1.0f )
        return 255;
    return (Int32) ( component * 255.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiNumbers::FormatColour( Float32 r, Float32 g, Float32 b, Float32 a )
{GUCEF_TRACE;

    return CORE::Int32ToString( ToByte( r ) ) + ',' + CORE::Int32ToString( ToByte( g ) ) + ',' + CORE::Int32ToString( ToByte( b ) ) + ',' + CORE::Int32ToString( ToByte( a ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiNumbers::FormatPair( Float64 first, Float64 second )
{GUCEF_TRACE;

    return FormatFloat( first ) + ',' + FormatFloat( second );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
