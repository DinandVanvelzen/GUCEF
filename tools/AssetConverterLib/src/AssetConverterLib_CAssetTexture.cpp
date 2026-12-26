/*
 *  AssetConverterLib: a texture of the intermediate model: its sources and the operations that make it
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

#include "AssetConverterLib_CAssetTexture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString WrapModeName( IMAGE::TWrapMode mode ) { return IMAGE::ToString( mode ); }

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetTexture::CAssetTexture( void )
    : m_name()
    , m_sources()
    , m_operations()
    , m_shape( TEXTURESHAPE_2D )
    , m_faceFiles()
    , m_faceSize( 0 )
    , m_usage( TEXTUREUSAGE_COLOUR )
    , m_wrapS( IMAGE::WRAPMODE_REPEAT )
    , m_wrapT( IMAGE::WRAPMODE_REPEAT )
    , m_maxSize( 0 )
    , m_bakedPath()
    , m_width( 0 )
    , m_height( 0 )
    , m_missing( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CAssetTexture::GetFaceName( UInt32 face )
{GUCEF_TRACE;

    static const char* const names[ CubeFaceCount ] = { "right", "left", "up", "down", "forward", "backward" };
    return face < CubeFaceCount ? names[ face ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CAssetTexture::IsCube( void ) const
{GUCEF_TRACE;

    return TEXTURESHAPE_CUBE == m_shape && CubeFaceCount == m_faceFiles.size();
}

/*-------------------------------------------------------------------------*/

IMAGE::TColourSpace
CAssetTexture::GetColourSpace( void ) const
{GUCEF_TRACE;

    for ( size_t i=m_operations.size(); i>0; --i )
    {
        if ( TEXTUREOPERATION_COLOURSPACETAG == m_operations[ i-1 ].type )
            return m_operations[ i-1 ].colourSpace;
    }
    return ( TEXTUREUSAGE_COLOUR == m_usage ) ? IMAGE::COLOURSPACE_SRGB : IMAGE::COLOURSPACE_LINEAR;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTexture::HasTexelOperations( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_operations.size(); ++i )
        if ( m_operations[ i ].ChangesTexels() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetTexture::GetChainKeyText( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<m_operations.size(); ++i )
    {
        if ( !m_operations[ i ].ChangesTexels() )
            continue;
        if ( !text.IsNULLOrEmpty() )
            text += ";";
        text += m_operations[ i ].ToKeyText();
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CAssetTexture::AddGreenFlip( void )
{GUCEF_TRACE;

    m_operations.push_back( CTextureOperation::GreenFlip() );
}

/*-------------------------------------------------------------------------*/

bool
CAssetTexture::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", m_name );
    node.SetValuesOfChildByName( "sources", m_sources );
    CORE::CDataNode* ops = node.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_operations.size(); ++i )
    {
        CORE::CDataNode* op = ops->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        m_operations[ i ].Serialize( *op );
    }
    if ( TEXTURESHAPE_2D != m_shape )
    {
        node.SetAttribute( "shape", ToString( m_shape ) );
        node.SetValuesOfChildByName( "faces", m_faceFiles );
        node.SetAttribute( "faceSize", m_faceSize );
    }
    node.SetAttribute( "usage", ToString( m_usage ) );
    node.SetAttribute( "wrapS", WrapModeName( m_wrapS ) );
    node.SetAttribute( "wrapT", WrapModeName( m_wrapT ) );
    if ( m_maxSize > 0 )
        node.SetAttribute( "maxSize", m_maxSize );
    node.SetAttribute( "colourSpace", IMAGE::ToString( GetColourSpace() ) );
    if ( !m_bakedPath.IsNULLOrEmpty() )
        node.SetAttribute( "baked", m_bakedPath );
    if ( m_missing )
        node.SetAttribute( "missing", true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTexture::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.m_name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    node.GetValuesOfChildByName( "sources", texture.m_sources );
    const CORE::CDataNode* ops = node.FindChild( "operations" );
    if ( GUCEF_NULL != ops )
    {
        CORE::CDataNode::const_iterator i = ops->ConstBegin();
        while ( i != ops->ConstEnd() )
        {
            CTextureOperation op;
            if ( !op.Deserialize( *(*i) ) )
                return false;
            texture.m_operations.push_back( op );
            ++i;
        }
    }
    const CORE::CString shapeText = node.GetAttributeValueOrChildValueByName( "shape" ).AsString();
    if ( !shapeText.IsNULLOrEmpty() && !FromString( shapeText, texture.m_shape ) )
        return false;
    node.GetValuesOfChildByName( "faces", texture.m_faceFiles );
    texture.m_faceSize = node.GetAttributeValueOrChildValueByName( "faceSize" ).AsUInt32( 0 );
    FromString( node.GetAttributeValueOrChildValueByName( "usage" ).AsString(), texture.m_usage );
    IMAGE::FromString( node.GetAttributeValueOrChildValueByName( "wrapS" ).AsString(), texture.m_wrapS );
    IMAGE::FromString( node.GetAttributeValueOrChildValueByName( "wrapT" ).AsString(), texture.m_wrapT );
    texture.m_maxSize = node.GetAttributeValueOrChildValueByName( "maxSize" ).AsUInt32( 0 );
    texture.m_bakedPath = node.GetAttributeValueOrChildValueByName( "baked" ).AsString();
    texture.m_missing = node.GetAttributeValueOrChildValueByName( "missing" ).AsBool( false );
    *this = texture;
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
