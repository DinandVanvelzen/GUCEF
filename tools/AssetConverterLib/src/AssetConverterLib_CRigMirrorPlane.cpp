/*
 *  AssetConverterLib: the plane rigs are mirrored across, and the mirror image of points and bind transforms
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

#include "AssetConverterLib_CRigMirrorPlane.h"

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


CRigMirrorPlane::CRigMirrorPlane( void )
    : axis( 0 )
    , offset( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigMirrorPlane::ParseAxis( const CORE::CString& text, UInt32& axisIndex )
{GUCEF_TRACE;

    if ( text == "x" || text == "X" )
        axisIndex = 0;
    else if ( text == "y" || text == "Y" )
        axisIndex = 1;
    else if ( text == "z" || text == "Z" )
        axisIndex = 2;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigMirrorPlane::Parse( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return false;
    UInt32 parsedAxis = 0;
    if ( !ParseAxis( text.SubstrFromRange( 0, 1 ), parsedAxis ) )
        return false;
    Float32 parsedOffset = 0.0f;
    if ( text.Length() > 1 )
    {
        if ( text.Length() < 3 || text.SubstrFromRange( 1, 2 ) != "=" )
            return false;
        const CORE::CString number = text.SubstrFromRange( 2, text.Length() );
        // a text that is no number reads as either default
        parsedOffset = CORE::StringToFloat( number, 0.0f );
        if ( parsedOffset != CORE::StringToFloat( number, 1.0f ) || parsedOffset != parsedOffset )
            return false;
    }
    axis = parsedAxis;
    offset = parsedOffset;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CRigMirrorPlane::GetSignedDistance( const Float32* point ) const
{GUCEF_TRACE;

    return (Float64) point[ axis ] - (Float64) offset;
}

/*-------------------------------------------------------------------------*/

CRigMirrorPlane::TMatrix
CRigMirrorPlane::GetReflection( void ) const
{GUCEF_TRACE;

    TMatrix m = TMatrix::Identity();
    m( axis, axis ) = -1.0f;
    m( axis, 3 ) = 2.0f * offset;
    return m;
}

/*-------------------------------------------------------------------------*/

CRigMirrorPlane::TMatrix
CRigMirrorPlane::MirrorInverseBind( const TMatrix& inverseBind, UInt32 flipAxis ) const
{GUCEF_TRACE;

    TMatrix m = inverseBind;
    const Float32 determinant = m( 0, 0 ) * ( m( 1, 1 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 1 ) )
                              - m( 0, 1 ) * ( m( 1, 0 ) * m( 2, 2 ) - m( 1, 2 ) * m( 2, 0 ) )
                              + m( 0, 2 ) * ( m( 1, 0 ) * m( 2, 1 ) - m( 1, 1 ) * m( 2, 0 ) );
    // B^-1 M
    for ( UInt32 r=0; r<3; ++r )
    {
        m( r, 3 ) += 2.0f * offset * m( r, axis );
        m( r, axis ) = -m( r, axis );
    }
    // F B^-1 M
    if ( determinant >= 0.0f && flipAxis < 3 )
        for ( UInt32 c=0; c<4; ++c )
            m( flipAxis, c ) = -m( flipAxis, c );
    return m;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
