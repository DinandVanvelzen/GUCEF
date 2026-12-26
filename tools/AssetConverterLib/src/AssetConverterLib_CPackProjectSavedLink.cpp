/*
 *  AssetConverterLib: a link that is saved for later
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

#include "AssetConverterLib_CPackProjectSavedLink.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectSavedLink::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectSavedLink";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectSavedLink::CPackProjectSavedLink( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_link()
    , m_note()
    , m_types()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectSavedLink::~CPackProjectSavedLink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSavedLink::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    const bool success = m_link.Serialize( *domRootNode.AddChild( "link" ), settings );
    CPackProject::WriteText( domRootNode, "note", m_note );
    CPackProject::WriteTextList( domRootNode, "types", m_types );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSavedLink::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    m_note = CPackProject::ReadText( domRootNode, "note" );
    CPackProject::ReadTextList( domRootNode, "types", m_types );
    m_link = CPackProjectLink();
    bool success = true;
    const CORE::CDataNode* linkNode = domRootNode.FindChild( "link" );
    if ( GUCEF_NULL != linkNode )
        success = m_link.Deserialize( *linkNode, settings );
    CPackProject::ReadUnknown( domRootNode, "id,link,note,types", m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectSavedLink::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectSavedLink( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectSavedLink::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
