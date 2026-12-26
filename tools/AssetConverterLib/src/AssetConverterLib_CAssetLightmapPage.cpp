/*
 *  a lightmap page of baked lighting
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

#include "AssetConverterLib_CAssetLightmapPage.h"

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

namespace {

const char* const EncodingNames[] = { "unrealHQ", "unrealLQ", "linear", "linearDirectional", "shadowDistanceField", "shadowmask" };
const UInt32 EncodingCount = sizeof( EncodingNames ) / sizeof( EncodingNames[ 0 ] );

}


/*-------------------------------------------------------------------------*/

CAssetLightmapPage::CAssetLightmapPage( void )
    : m_encoding( ENCODING_LINEAR )
    , m_file()
    , m_directionFile()
    , m_skyOcclusionFile()
    , m_aoMaskFile()
    , m_width( 0 )
    , m_height( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CAssetLightmapPage::GetEncodingName( EEncoding encoding )
{GUCEF_TRACE;

    return (UInt32) encoding < EncodingCount ? EncodingNames[ encoding ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightmapPage::FindEncoding( const CORE::CString& name, EEncoding& encoding )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<EncodingCount; ++i )
    {
        if ( name == EncodingNames[ i ] )
        {
            encoding = (EEncoding) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightmapPage::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "encoding", GetEncodingName( m_encoding ) );
    node.SetAttribute( "file", m_file );
    CAssetValueCodec::WriteString( node, "directionFile", m_directionFile, CORE::CString::Empty );
    CAssetValueCodec::WriteString( node, "skyOcclusionFile", m_skyOcclusionFile, CORE::CString::Empty );
    CAssetValueCodec::WriteString( node, "aoMaskFile", m_aoMaskFile, CORE::CString::Empty );
    node.SetAttribute( "width", m_width );
    node.SetAttribute( "height", m_height );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightmapPage::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CAssetLightmapPage();
    if ( !FindEncoding( CAssetValueCodec::ReadString( node, "encoding", CORE::CString::Empty ), m_encoding ) )
        return false;
    m_file = CAssetValueCodec::ReadString( node, "file", CORE::CString::Empty );
    m_directionFile = CAssetValueCodec::ReadString( node, "directionFile", CORE::CString::Empty );
    m_skyOcclusionFile = CAssetValueCodec::ReadString( node, "skyOcclusionFile", CORE::CString::Empty );
    m_aoMaskFile = CAssetValueCodec::ReadString( node, "aoMaskFile", CORE::CString::Empty );
    m_width = CAssetValueCodec::ReadUInt32( node, "width", 0 );
    m_height = CAssetValueCodec::ReadUInt32( node, "height", 0 );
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
