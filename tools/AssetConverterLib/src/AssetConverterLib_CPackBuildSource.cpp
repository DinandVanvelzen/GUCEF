/*
 *  AssetConverterLib: a resolved source of an item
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

#include "AssetConverterLib_CPackBuildSource.h"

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

CPackBuildSource::CPackBuildSource( void )
    : m_link()
    , m_availability( PACKSOURCEAVAILABILITY_UNAVAILABLE )
    , m_originalVfsPath()
    , m_originalSha256()
    , m_originalSize( 0 )
    , m_intermediateVfsPath()
    , m_intermediateVfsFolder()
    , m_intermediateStale( false )
    , m_cooked()
    , m_licence()
    , m_restrictions()
    , m_isLicenceKnown( false )
    , m_reason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSource::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    m_link.Serialize( *node.AddChild( "link" ), CORE::CDataNodeSerializableSettings() );
    node.SetAttribute( "availability", CORE::CString( PackSourceAvailabilityToString( m_availability ) ) );
    CPackProject::WriteText( node, "originalVfsPath", m_originalVfsPath );
    CPackProject::WriteText( node, "originalSha256", m_originalSha256 );
    node.SetAttribute( "originalSize", m_originalSize );
    CPackProject::WriteText( node, "intermediateVfsPath", m_intermediateVfsPath );
    CPackProject::WriteText( node, "intermediateVfsFolder", m_intermediateVfsFolder );
    if ( m_intermediateStale )
        node.SetAttribute( "intermediateStale", true );
    if ( CPackProject::HasMembers( m_cooked ) )
    {
        CORE::CDataNode* cookedNode = node.AddChild( m_cooked );
        cookedNode->SetName( "cooked" );
    }
    CPackProject::WriteText( node, "licence", m_licence );
    CPackProject::WriteText( node, "reason", m_reason );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSource::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackBuildSource();
    const CORE::CDataNode* linkNode = node.FindChild( "link" );
    if ( GUCEF_NULL == linkNode || !m_link.Deserialize( *linkNode, CORE::CDataNodeSerializableSettings() ) )
        return false;
    if ( !PackSourceAvailabilityFromString( CPackProject::ReadText( node, "availability" ), m_availability ) )
        return false;
    m_originalVfsPath = CPackProject::ReadText( node, "originalVfsPath" );
    m_originalSha256 = CPackProject::ReadText( node, "originalSha256" );
    m_originalSize = CPackProject::ReadNumber( node, "originalSize", 0 );
    m_intermediateVfsPath = CPackProject::ReadText( node, "intermediateVfsPath" );
    m_intermediateVfsFolder = CPackProject::ReadText( node, "intermediateVfsFolder" );
    m_intermediateStale = CPackProject::ReadFlag( node, "intermediateStale", false );
    const CORE::CDataNode* cookedNode = node.FindChild( "cooked" );
    if ( GUCEF_NULL != cookedNode )
        m_cooked = *cookedNode;
    m_licence = CPackProject::ReadText( node, "licence" );
    m_reason = CPackProject::ReadText( node, "reason" );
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
