/*
 *  AssetConverterLib: a suggested source for an item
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

#include "AssetConverterLib_CPackBuildSourceCandidate.h"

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

CPackBuildSourceCandidate::CPackBuildSourceCandidate( void )
    : m_link()
    , m_name()
    , m_kind()
    , m_score( 0.0 )
    , m_text()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceCandidate::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    m_link.Serialize( *node.AddChild( "link" ), CORE::CDataNodeSerializableSettings() );
    CPackProject::WriteText( node, "name", m_name );
    CPackProject::WriteText( node, "kind", m_kind );
    node.SetAttribute( "score", CORE::CVariant( m_score ) );
    CPackProject::WriteText( node, "text", m_text );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSourceCandidate::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackBuildSourceCandidate();
    const CORE::CDataNode* linkNode = node.FindChild( "link" );
    if ( GUCEF_NULL == linkNode || !m_link.Deserialize( *linkNode, CORE::CDataNodeSerializableSettings() ) )
        return false;
    m_name = CPackProject::ReadText( node, "name" );
    m_kind = CPackProject::ReadText( node, "kind" );
    m_score = node.GetAttributeValueOrChildValueByName( "score" ).AsFloat64( 0.0, true );
    m_text = CPackProject::ReadText( node, "text" );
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
