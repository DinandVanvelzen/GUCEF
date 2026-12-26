/*
 *  AssetConverterLib: the steps of a workflow that belong to a group of variants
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

#include "AssetConverterLib_CPackProjectWorkflowBranch.h"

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

const CORE::CString CPackProjectWorkflowBranch::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectWorkflowBranch";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectWorkflowBranch::CPackProjectWorkflowBranch( void )
    : CORE::CIDataNodeSerializable()
    , m_variants()
    , m_steps()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectWorkflowBranch::~CPackProjectWorkflowBranch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectWorkflowBranch::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CPackProject::WriteTextList( domRootNode, "variants", m_variants );
    bool success = CPackProject::WriteArray( domRootNode, "steps", m_steps, settings );
    if ( m_steps.empty() )
        domRootNode.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectWorkflowBranch::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CPackProject::ReadTextList( domRootNode, "variants", m_variants );
    return CPackProject::ReadArray( domRootNode, "steps", m_steps, settings );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectWorkflowBranch::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectWorkflowBranch( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectWorkflowBranch::GetClassTypeName( void ) const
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
