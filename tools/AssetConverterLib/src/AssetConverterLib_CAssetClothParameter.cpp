/*
 *  a simulation parameter of a cloth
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

#include "AssetConverterLib_CAssetClothParameter.h"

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

CAssetClothParameter::CAssetClothParameter( void )
    : name()
    , low( 0.0f )
    , high( 0.0f )
    , weightMap()
    , text()
    , isDistance( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetClothParameter::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "name", name );
    C::WriteFloat( node, "low", low, 0.0f );
    C::WriteFloat( node, "high", high, 0.0f );
    C::WriteString( node, "weightMap", weightMap, CORE::CString::Empty );
    C::WriteString( node, "text", text, CORE::CString::Empty );
    C::WriteBool( node, "isDistance", isDistance, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetClothParameter::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    name = C::ReadString( node, "name", CORE::CString::Empty );
    low = C::ReadFloat( node, "low", 0.0f );
    high = C::ReadFloat( node, "high", 0.0f );
    weightMap = C::ReadString( node, "weightMap", CORE::CString::Empty );
    text = C::ReadString( node, "text", CORE::CString::Empty );
    isDistance = C::ReadBool( node, "isDistance", false );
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
