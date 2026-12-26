/*
 *  AssetConverterLib: the identity of one output of a pack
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

#include "AssetConverterLib_CPackProjectOutput.h"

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

const CORE::CString CPackProjectOutput::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectOutput";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectOutput::CPackProjectOutput( void )
    : CORE::CIDataNodeSerializable()
    , m_variant()
    , m_packId()
    , m_generation( 1 )
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectOutput::~CPackProjectOutput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOutput::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "packId", m_packId );
    domRootNode.SetAttribute( "generation", m_generation );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOutput::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    // the variant is the name of the member that holds the output
    m_variant = domRootNode.GetName();
    m_packId = CPackProject::ReadText( domRootNode, "packId" );
    m_generation = CPackProject::ReadNumber( domRootNode, "generation", 1 );
    CPackProject::ReadUnknown( domRootNode, "packId,generation", m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectOutput::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectOutput( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectOutput::GetClassTypeName( void ) const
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
