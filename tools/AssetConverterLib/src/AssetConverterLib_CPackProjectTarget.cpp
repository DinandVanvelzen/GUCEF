/*
 *  AssetConverterLib: a target of a pack project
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

#include "AssetConverterLib_CPackProjectTarget.h"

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

const CORE::CString CPackProjectTarget::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectTarget";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectTarget::CPackProjectTarget( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_variants()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectTarget::~CPackProjectTarget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CPackProjectVariant*
CPackProjectTarget::FindVariant( const CORE::CString& variantId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_variants.size(); ++i )
        if ( m_variants[ i ].GetId() == variantId )
            return &m_variants[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectTarget::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    bool success = CPackProject::WriteArray( domRootNode, "variants", m_variants, settings );
    if ( m_variants.empty() )
        domRootNode.AddChild( "variants", GUCEF_DATATYPE_ARRAY );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectTarget::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    CPackProject::ReadUnknown( domRootNode, "id,variants", m_unknownMembers );
    return CPackProject::ReadArray( domRootNode, "variants", m_variants, settings );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectTarget::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectTarget( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectTarget::GetClassTypeName( void ) const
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
