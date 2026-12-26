/*
 *  AssetConverterLib: the projected workflow of an item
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

#include "AssetConverterLib_CPackProjectWorkflow.h"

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

const CORE::CString CPackProjectWorkflow::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectWorkflow";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectWorkflow::CPackProjectWorkflow( void )
    : CORE::CIDataNodeSerializable()
    , m_plannerVersion( 0 )
    , m_trunk()
    , m_branches()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectWorkflow::~CPackProjectWorkflow()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectWorkflow::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "plannerVersion", m_plannerVersion );
    bool success = CPackProject::WriteArray( domRootNode, "trunk", m_trunk, settings );
    success = CPackProject::WriteArray( domRootNode, "branches", m_branches, settings ) && success;
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectWorkflow::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_plannerVersion = (UInt32) CPackProject::ReadNumber( domRootNode, "plannerVersion", 0 );
    bool success = CPackProject::ReadArray( domRootNode, "trunk", m_trunk, settings );
    success = CPackProject::ReadArray( domRootNode, "branches", m_branches, settings ) && success;
    CPackProject::ReadUnknown( domRootNode, "plannerVersion,trunk,branches", m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectWorkflow::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectWorkflow( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectWorkflow::GetClassTypeName( void ) const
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
