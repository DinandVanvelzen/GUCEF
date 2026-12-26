/*
 *  AssetConverterLib: an output of a build plan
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackBuildPlanOutput.h"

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

CPackBuildPlanOutput::CPackBuildPlanOutput( void )
    : m_packId()
    , m_variant()
    , m_fileName()
    , m_profileId()
    , m_profileDigest()
    , m_configuration()
    , m_entries()
    , m_dependenciesKnown( true )
    , m_knownSize( 0 )
    , m_unknownSizeCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanOutput::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "pack", m_packId );
    node.SetAttribute( "variant", m_variant );
    node.SetAttribute( "fileName", m_fileName );
    node.SetAttribute( "profile", m_profileId );
    CPackProject::WriteText( node, "profileDigest", m_profileDigest );
    node.SetAttribute( "dependenciesKnown", m_dependenciesKnown );
    node.SetAttribute( "knownSize", m_knownSize );
    node.SetAttribute( "unknownSizeCount", m_unknownSizeCount );
    bool written = m_configuration.Serialize( *node.AddChild( "configuration", GUCEF_DATATYPE_OBJECT ) );
    CORE::CDataNode* array = node.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_entries.size(); ++i )
        written = m_entries[ i ].Serialize( *array->AddChild( CORE::CString::Empty ) ) && written;
    return written;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanOutput::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackBuildPlanOutput();
    m_packId = CPackProject::ReadText( node, "pack" );
    m_variant = CPackProject::ReadText( node, "variant" );
    m_fileName = CPackProject::ReadText( node, "fileName" );
    m_profileId = CPackProject::ReadText( node, "profile" );
    m_profileDigest = CPackProject::ReadText( node, "profileDigest" );
    m_dependenciesKnown = CPackProject::ReadFlag( node, "dependenciesKnown", true );
    m_knownSize = CPackProject::ReadNumber( node, "knownSize", 0 );
    m_unknownSizeCount = (UInt32) CPackProject::ReadNumber( node, "unknownSizeCount", 0 );
    const CORE::CDataNode* settings = node.FindChild( "configuration" );
    bool read = GUCEF_NULL == settings || m_configuration.Deserialize( *settings );
    const CORE::CDataNode* array = node.FindChild( "entries" );
    if ( GUCEF_NULL == array )
        return read;
    CORE::CDataNode::const_iterator i = array->ConstBegin();
    while ( i != array->ConstEnd() )
    {
        m_entries.push_back( CPackBuildPlanEntry() );
        read = m_entries.back().Deserialize( *(*i) ) && read;
        ++i;
    }
    return read;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
