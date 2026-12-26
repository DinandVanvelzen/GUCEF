/*
 *  AssetConverterLib: an entry of an output of a build plan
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

#include "AssetConverterLib_CPackBuildPlanEntry.h"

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

CPackBuildPlanEntry::CPackBuildPlanEntry( void )
    : m_packPath()
    , m_itemId()
    , m_ownerItemId()
    , m_stepId()
    , m_file()
    , m_format()
    , m_status( PACKITEMSTATUS_OPEN )
    , m_size( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanEntry::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "path", m_packPath );
    CPackProject::WriteText( node, "item", m_itemId );
    CPackProject::WriteText( node, "owner", m_ownerItemId );
    CPackProject::WriteText( node, "step", m_stepId );
    CPackProject::WriteText( node, "file", m_file );
    CPackProject::WriteText( node, "format", m_format );
    node.SetAttribute( "status", PackItemStatusToString( m_status ) );
    if ( m_size > 0 )
        node.SetAttribute( "size", m_size );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanEntry::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_packPath = CPackProject::ReadText( node, "path" );
    m_itemId = CPackProject::ReadText( node, "item" );
    m_ownerItemId = CPackProject::ReadText( node, "owner" );
    m_stepId = CPackProject::ReadText( node, "step" );
    m_file = CPackProject::ReadText( node, "file" );
    m_format = CPackProject::ReadText( node, "format" );
    m_size = CPackProject::ReadNumber( node, "size", 0 );
    return PackItemStatusFromString( CPackProject::ReadText( node, "status" ), m_status ) && !m_packPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
