/*
 *  AssetConverterLib: the light distribution of a luminaire (IES profile)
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

#include <math.h>

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetLightProfile.h"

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

CAssetLightProfile::CAssetLightProfile( void )
    : name()
    , source()
    , verticalAngles()
    , horizontalAngles()
    , candela()
    , maxCandela( 0.0f )
    , lumens( 0.0f )
    , multiplier( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetLightProfile::GetColumnCount( void ) const
{GUCEF_TRACE;

    return horizontalAngles.size() > 1 ? (UInt32) horizontalAngles.size() : 1;
}

/*-------------------------------------------------------------------------*/

Float32
CAssetLightProfile::EvaluateColumn( UInt32 column, Float32 vertical ) const
{GUCEF_TRACE;

    const size_t count = verticalAngles.size();
    if ( 0 == count || vertical < verticalAngles[ 0 ] || vertical > verticalAngles[ count - 1 ] )
        return 0.0f;
    const size_t base = (size_t) column * count;
    if ( base + count > candela.size() )
        return 0.0f;
    size_t i = 0;
    while ( i + 1 < count && verticalAngles[ i + 1 ] < vertical )
        ++i;
    if ( i + 1 >= count )
        return candela[ base + count - 1 ];
    const Float32 span = verticalAngles[ i + 1 ] - verticalAngles[ i ];
    const Float32 f = span > 0.0f ? ( vertical - verticalAngles[ i ] ) / span : 0.0f;
    return candela[ base + i ] + ( candela[ base + i + 1 ] - candela[ base + i ] ) * f;
}

/*-------------------------------------------------------------------------*/

Float32
CAssetLightProfile::Evaluate( Float32 vertical, Float32 horizontal ) const
{GUCEF_TRACE;

    const size_t columns = horizontalAngles.size();
    if ( columns <= 1 )
        return EvaluateColumn( 0, vertical );

    Float32 h = fmodf( horizontal, 360.0f );
    if ( h < 0.0f )
        h += 360.0f;
    if ( h < horizontalAngles[ 0 ] )
        h += 360.0f;

    // the columns around h: the last column and the first one a turn later close the circle
    size_t lower = 0;
    while ( lower + 1 < columns && horizontalAngles[ lower + 1 ] <= h )
        ++lower;
    const size_t upper = lower + 1 < columns ? lower + 1 : 0;
    const Float32 lowerAngle = horizontalAngles[ lower ];
    const Float32 upperAngle = lower + 1 < columns ? horizontalAngles[ upper ] : horizontalAngles[ 0 ] + 360.0f;
    const Float32 span = upperAngle - lowerAngle;
    const Float32 f = span > 0.0f ? ( h - lowerAngle ) / span : 0.0f;
    const Float32 a = EvaluateColumn( (UInt32) lower, vertical );
    const Float32 b = EvaluateColumn( (UInt32) upper, vertical );
    return a + ( b - a ) * f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightProfile::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( verticalAngles.empty() )
    {
        problem = "there are no vertical angles";
        return false;
    }
    for ( size_t i=0; i<verticalAngles.size(); ++i )
        if ( i > 0 && !( verticalAngles[ i ] > verticalAngles[ i - 1 ] ) )
        {
            problem = "the vertical angles do not ascend";
            return false;
        }
    for ( size_t i=0; i<horizontalAngles.size(); ++i )
    {
        if ( horizontalAngles[ i ] < 0.0f || horizontalAngles[ i ] > 360.0f )
        {
            problem = "a horizontal angle is outside 0 .. 360";
            return false;
        }
        if ( i > 0 && !( horizontalAngles[ i ] > horizontalAngles[ i - 1 ] ) )
        {
            problem = "the horizontal angles do not ascend";
            return false;
        }
    }
    if ( candela.size() != verticalAngles.size() * GetColumnCount() )
    {
        problem = "the number of intensities is not the number of vertical angles times the number of horizontal columns";
        return false;
    }
    for ( size_t i=0; i<candela.size(); ++i )
        if ( !( candela[ i ] >= 0.0f ) )
        {
            problem = "an intensity is negative";
            return false;
        }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightProfile::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "format", "gupies" );
    node.SetAttribute( "version", (UInt32) 1 );
    node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    node.SetAttribute( "maxCandela", maxCandela );
    node.SetAttribute( "lumens", lumens );
    node.SetAttribute( "multiplier", multiplier );
    C::WriteFloatList( node, "verticalAngles", verticalAngles.empty() ? GUCEF_NULL : &verticalAngles[ 0 ], verticalAngles.size() );
    C::WriteFloatList( node, "horizontalAngles", horizontalAngles.empty() ? GUCEF_NULL : &horizontalAngles[ 0 ], horizontalAngles.size() );
    C::WriteFloatList( node, "candela", candela.empty() ? GUCEF_NULL : &candela[ 0 ], candela.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightProfile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    *this = CAssetLightProfile();
    name = C::ReadString( node, "name", CORE::CString::Empty );
    source = C::ReadString( node, "source", CORE::CString::Empty );
    maxCandela = C::ReadFloat( node, "maxCandela", 0.0f );
    lumens = C::ReadFloat( node, "lumens", 0.0f );
    multiplier = C::ReadFloat( node, "multiplier", 1.0f );
    C::ReadFloatList( node, "verticalAngles", verticalAngles );
    C::ReadFloatList( node, "horizontalAngles", horizontalAngles );
    C::ReadFloatList( node, "candela", candela );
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
