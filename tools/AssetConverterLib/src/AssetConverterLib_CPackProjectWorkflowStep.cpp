/*
 *  AssetConverterLib: a projected step of the workflow of an item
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

#include "AssetConverterLib_CPackProjectWorkflowStep.h"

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

const CORE::CString CPackProjectWorkflowStep::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectWorkflowStep";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectWorkflowStep::CPackProjectWorkflowStep( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_operation()
    , m_inputs()
    , m_settings()
    , m_pinned( false )
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectWorkflowStep::~CPackProjectWorkflowStep()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectWorkflowStep::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    domRootNode.SetAttribute( "op", m_operation );
    CPackProject::WriteTextList( domRootNode, "in", m_inputs );
    if ( m_pinned )
        domRootNode.SetAttribute( "pinned", true );
    CPackProject::WriteUnknown( domRootNode, this->m_settings, "id,op,in,pinned" );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectWorkflowStep::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    m_operation = CPackProject::ReadText( domRootNode, "op" );
    CPackProject::ReadTextList( domRootNode, "in", m_inputs );
    m_pinned = CPackProject::ReadFlag( domRootNode, "pinned", false );
    // every other member is a setting of the operation
    CPackProject::ReadUnknown( domRootNode, "id,op,in,pinned", this->m_settings );
    m_unknownMembers.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectWorkflowStep::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectWorkflowStep( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectWorkflowStep::GetClassTypeName( void ) const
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
