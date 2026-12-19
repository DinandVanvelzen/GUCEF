/*
 *  AssetConverterLib: a volume that overrides the look of a scene inside its bounds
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetLookVolume.h"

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

CAssetLookVolume::CAssetLookVolume( void )
    : node( -1 )
    , shape( SHAPE_BOX )
    , blendDistance( 0.0f )
    , falloff( FALLOFF_LINEAR )
    , priority( 0.0f )
    , weight( 1.0f )
    , settings()
{GUCEF_TRACE;

    extents[ 0 ] = extents[ 1 ] = extents[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLookVolume::Serialize( CORE::CDataNode& data ) const
{GUCEF_TRACE;

    const CAssetLookVolume d;
    typedef CAssetValueCodec C;

    data.SetAttribute( "node", node );
    data.SetAttribute( "shape", SHAPE_SPHERE == shape ? "sphere" : "box" );
    C::WriteFloats( data, "extents", extents, d.extents, 3 );
    C::WriteFloat( data, "blendDistance", blendDistance, d.blendDistance );
    if ( falloff != d.falloff )
        data.SetAttribute( "falloff", FALLOFF_QUADRATIC == falloff ? "quadratic" : "quadraticHalvedDistance" );
    C::WriteFloat( data, "priority", priority, d.priority );
    C::WriteFloat( data, "weight", weight, d.weight );
    if ( !settings.IsEmpty() )
    {
        CORE::CDataNode* child = data.AddChild( "settings", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == child || !settings.Serialize( *child ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLookVolume::Deserialize( const CORE::CDataNode& data )
{GUCEF_TRACE;

    const CAssetLookVolume d;
    typedef CAssetValueCodec C;
    *this = d;

    node = C::ReadInt32( data, "node", d.node );
    shape = C::ReadString( data, "shape", "box" ) == "sphere" ? SHAPE_SPHERE : SHAPE_BOX;
    C::ReadFloats( data, "extents", extents, d.extents, 3 );
    blendDistance = C::ReadFloat( data, "blendDistance", d.blendDistance );
    {
        const CORE::CString falloffName = C::ReadString( data, "falloff", "linear" );
        falloff = "quadratic" == falloffName ? FALLOFF_QUADRATIC : ( "quadraticHalvedDistance" == falloffName ? FALLOFF_QUADRATIC_HALVED_DISTANCE : FALLOFF_LINEAR );
    }
    priority = C::ReadFloat( data, "priority", d.priority );
    weight = C::ReadFloat( data, "weight", d.weight );
    const CORE::CDataNode* child = data.FindChild( "settings" );
    if ( GUCEF_NULL != child )
        return settings.Deserialize( *child );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetLookVolume::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        extents[ i ] *= scale;
    blendDistance *= scale;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
