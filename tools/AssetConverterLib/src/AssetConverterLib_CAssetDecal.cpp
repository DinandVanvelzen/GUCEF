/*
 *  AssetConverterLib: a decal projected onto the surfaces of a scene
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

#include "AssetConverterLib_CAssetDecal.h"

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

CAssetDecal::CAssetDecal( void )
    : name()
    , material( -1 )
    , sortOrder( 0 )
    , opacity( 1.0f )
    , fadeScreenSize( 0.0f )
    , fadeStartDelay( 0.0f )
    , fadeDuration( 0.0f )
    , drawDistance( 0.0f )
    , fadeScale( 0.9f )
    , startAngleFade( 180.0f )
    , endAngleFade( 180.0f )
    , affects( AffectsDefault )
    , affectsTransparency( false )
    , layerMask( 0xFFFFFFFFu )
{GUCEF_TRACE;

    size[ 0 ] = size[ 1 ] = size[ 2 ] = 1.0f;
    offset[ 0 ] = offset[ 1 ] = offset[ 2 ] = 0.0f;
    uvScale[ 0 ] = uvScale[ 1 ] = 1.0f;
    uvOffset[ 0 ] = uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetDecal::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const CAssetDecal d;
    typedef CAssetValueCodec C;

    node.SetAttribute( "name", name );
    node.SetAttribute( "material", material );
    C::WriteFloats( node, "size", size, d.size, 3 );
    C::WriteFloats( node, "offset", offset, d.offset, 3 );
    C::WriteFloats( node, "uvScale", uvScale, d.uvScale, 2 );
    C::WriteFloats( node, "uvOffset", uvOffset, d.uvOffset, 2 );
    C::WriteInt32( node, "sortOrder", sortOrder, d.sortOrder );
    C::WriteFloat( node, "opacity", opacity, d.opacity );
    C::WriteFloat( node, "fadeScreenSize", fadeScreenSize, d.fadeScreenSize );
    C::WriteFloat( node, "fadeStartDelay", fadeStartDelay, d.fadeStartDelay );
    C::WriteFloat( node, "fadeDuration", fadeDuration, d.fadeDuration );
    C::WriteFloat( node, "drawDistance", drawDistance, d.drawDistance );
    C::WriteFloat( node, "fadeScale", fadeScale, d.fadeScale );
    C::WriteFloat( node, "startAngleFade", startAngleFade, d.startAngleFade );
    C::WriteFloat( node, "endAngleFade", endAngleFade, d.endAngleFade );
    C::WriteUInt32( node, "affects", affects, d.affects );
    C::WriteBool( node, "affectsTransparency", affectsTransparency, d.affectsTransparency );
    C::WriteUInt32( node, "layerMask", layerMask, d.layerMask );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetDecal::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetDecal d;
    typedef CAssetValueCodec C;
    *this = d;

    name = C::ReadString( node, "name", d.name );
    material = C::ReadInt32( node, "material", d.material );
    C::ReadFloats( node, "size", size, d.size, 3 );
    C::ReadFloats( node, "offset", offset, d.offset, 3 );
    C::ReadFloats( node, "uvScale", uvScale, d.uvScale, 2 );
    C::ReadFloats( node, "uvOffset", uvOffset, d.uvOffset, 2 );
    sortOrder = C::ReadInt32( node, "sortOrder", d.sortOrder );
    opacity = C::ReadFloat( node, "opacity", d.opacity );
    fadeScreenSize = C::ReadFloat( node, "fadeScreenSize", d.fadeScreenSize );
    fadeStartDelay = C::ReadFloat( node, "fadeStartDelay", d.fadeStartDelay );
    fadeDuration = C::ReadFloat( node, "fadeDuration", d.fadeDuration );
    drawDistance = C::ReadFloat( node, "drawDistance", d.drawDistance );
    fadeScale = C::ReadFloat( node, "fadeScale", d.fadeScale );
    startAngleFade = C::ReadFloat( node, "startAngleFade", d.startAngleFade );
    endAngleFade = C::ReadFloat( node, "endAngleFade", d.endAngleFade );
    affects = C::ReadUInt32( node, "affects", d.affects );
    affectsTransparency = C::ReadBool( node, "affectsTransparency", d.affectsTransparency );
    layerMask = C::ReadUInt32( node, "layerMask", d.layerMask );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetDecal::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        size[ i ] *= scale;
        offset[ i ] *= scale;
    }
    drawDistance *= scale;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
