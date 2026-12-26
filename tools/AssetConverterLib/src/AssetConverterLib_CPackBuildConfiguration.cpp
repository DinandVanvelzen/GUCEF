/*
 *  AssetConverterLib: the resolved configuration of an output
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackBuildConfiguration.h"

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

static void
ReadTextInto( const CORE::CDataNode& node, const CORE::CString& name, CORE::CString& value )
{GUCEF_TRACE;

    const CORE::CString text = CPackProject::ReadText( node, name );
    if ( !text.IsNULLOrEmpty() )
        value = text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildConfiguration::CPackBuildConfiguration( void )
    : m_packName()
    , m_titleId()
    , m_packId()
    , m_generation( 1 )
    , m_creator()
    , m_outputKind( "guppack" )
    , m_maxVolumeSize( 0 )
    , m_blockSizeLog2( 16 )
    , m_alignment( 0 )
    , m_solidSmallEntries( true )
    , m_contentDefinedChunks( false )
    , m_defaultCodec( "zstd" )
    , m_defaultLevel( 19 )
    , m_defaultScope( "block" )
    , m_compressionRules()
    , m_security()
    , m_overlayBase()
    , m_overlayRootDigest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConfiguration::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteText( node, "packName", m_packName );
    CPackProject::WriteText( node, "titleId", m_titleId );
    CPackProject::WriteText( node, "packId", m_packId );
    node.SetAttribute( "generation", m_generation );
    CPackProject::WriteText( node, "creator", m_creator );
    node.SetAttribute( "outputKind", m_outputKind );
    node.SetAttribute( "maxVolumeSize", m_maxVolumeSize );
    node.SetAttribute( "blockSizeLog2", m_blockSizeLog2 );
    node.SetAttribute( "alignment", m_alignment );
    node.SetAttribute( "solidSmallEntries", m_solidSmallEntries );
    node.SetAttribute( "contentDefinedChunks", m_contentDefinedChunks );
    CORE::CDataNode* compression = node.AddChild( "compression", GUCEF_DATATYPE_OBJECT );
    compression->SetAttribute( "codec", m_defaultCodec );
    compression->SetAttribute( "level", m_defaultLevel );
    if ( !m_defaultScope.IsNULLOrEmpty() && "block" != m_defaultScope )
        compression->SetAttribute( "scope", m_defaultScope );
    bool success = true;
    if ( !m_compressionRules.empty() )
    {
        CORE::CDataNode* rules = compression->AddChild( "rules", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_compressionRules.size(); ++i )
            success = m_compressionRules[ i ].Serialize( *rules->AddChild( CORE::CString::Empty ) ) && success;
    }
    success = m_security.Serialize( *node.AddChild( "security", GUCEF_DATATYPE_OBJECT ) ) && success;
    if ( !m_overlayBase.IsNULLOrEmpty() )
    {
        CORE::CDataNode* overlay = node.AddChild( "overlay", GUCEF_DATATYPE_OBJECT );
        overlay->SetAttribute( "base", m_overlayBase );
        CPackProject::WriteText( *overlay, "rootDigest", m_overlayRootDigest );
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildConfiguration::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    bool success = true;
    ReadTextInto( node, "packName", m_packName );
    ReadTextInto( node, "titleId", m_titleId );
    ReadTextInto( node, "packId", m_packId );
    m_generation = CPackProject::ReadNumber( node, "generation", m_generation );
    ReadTextInto( node, "creator", m_creator );
    ReadTextInto( node, "outputKind", m_outputKind );
    m_maxVolumeSize = CPackProject::ReadNumber( node, "maxVolumeSize", m_maxVolumeSize );
    m_blockSizeLog2 = (UInt32) CPackProject::ReadNumber( node, "blockSizeLog2", m_blockSizeLog2 );
    m_alignment = (UInt32) CPackProject::ReadNumber( node, "alignment", m_alignment );
    m_solidSmallEntries = CPackProject::ReadFlag( node, "solidSmallEntries", m_solidSmallEntries );
    m_contentDefinedChunks = CPackProject::ReadFlag( node, "contentDefinedChunks", m_contentDefinedChunks );
    const CORE::CDataNode* compression = node.FindChild( "compression" );
    if ( GUCEF_NULL != compression )
    {
        ReadTextInto( *compression, "codec", m_defaultCodec );
        m_defaultLevel = compression->GetAttributeValueOrChildValueByName( "level" ).AsInt32( m_defaultLevel );
        ReadTextInto( *compression, "scope", m_defaultScope );
        m_defaultScope = m_defaultScope.Lowercase();
        const CORE::CDataNode* rules = compression->FindChild( "rules" );
        if ( GUCEF_NULL != rules )
        {
            CORE::CDataNode::const_iterator i = rules->ConstBegin();
            while ( i != rules->ConstEnd() )
            {
                CPackBuildCompressionRule rule;
                success = rule.Deserialize( *(*i) ) && success;
                m_compressionRules.push_back( rule );
                ++i;
            }
        }
    }
    const CORE::CDataNode* securityNode = node.FindChild( "security" );
    if ( GUCEF_NULL != securityNode )
        success = m_security.Deserialize( *securityNode ) && success;
    const CORE::CDataNode* overlay = node.FindChild( "overlay" );
    if ( GUCEF_NULL != overlay )
    {
        m_overlayBase = CPackProject::ReadText( *overlay, "base" );
        m_overlayRootDigest = CPackProject::ReadText( *overlay, "rootDigest" );
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
