/*
 *  AssetConverterLib: what a root name of an index file stands for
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

#include "AssetConverterLib_CPackProjectIndexRoot.h"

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

const CORE::CString CPackProjectIndexRoot::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectIndexRoot";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectIndexRoot::CPackProjectIndexRoot( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_source()
    , m_pack()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectIndexRoot::~CPackProjectIndexRoot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectIndexRoot::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "source", m_source );
    // the root of the pack is the empty folder, which is stated all the same
    domRootNode.SetAttribute( "pack", m_pack );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectIndexRoot::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    // the name of the root is the name of the member that holds it
    m_name = domRootNode.GetName();
    m_source = CPackProject::ReadText( domRootNode, "source" );
    m_pack = CPackProject::ReadText( domRootNode, "pack" );
    CPackProject::ReadUnknown( domRootNode, "source,pack", m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectIndexRoot::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectIndexRoot( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectIndexRoot::GetClassTypeName( void ) const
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
