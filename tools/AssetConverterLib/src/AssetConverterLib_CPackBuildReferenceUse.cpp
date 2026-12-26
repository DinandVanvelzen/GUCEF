/*
 *  AssetConverterLib: a reference of an index file with the file it leads to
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

#include "AssetConverterLib_CPackBuildReferenceUse.h"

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

CPackBuildReferenceUse::CPackBuildReferenceUse( void )
    : m_indexId()
    , m_place()
    , m_value()
    , m_sourcePath()
    , m_itemId()
    , m_ignored( false )
    , m_newValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceUse::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    return node.SetAttribute( "index", CORE::CVariant( m_indexId ) ) &&
           node.SetAttribute( "place", CORE::CVariant( m_place ) ) &&
           node.SetAttribute( "value", CORE::CVariant( m_value ) ) &&
           node.SetAttribute( "sourcePath", CORE::CVariant( m_sourcePath ) ) &&
           node.SetAttribute( "item", CORE::CVariant( m_itemId ) ) &&
           node.SetAttribute( "ignored", m_ignored ) &&
           node.SetAttribute( "newValue", CORE::CVariant( m_newValue ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceUse::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_indexId = node.GetAttributeValue( "index" ).AsString();
    m_place = node.GetAttributeValue( "place" ).AsString();
    m_value = node.GetAttributeValue( "value" ).AsString();
    m_sourcePath = node.GetAttributeValue( "sourcePath" ).AsString();
    m_itemId = node.GetAttributeValue( "item" ).AsString();
    m_ignored = node.GetAttributeValue( "ignored" ).AsBool();
    m_newValue = node.GetAttributeValue( "newValue" ).AsString();
    return node.IsAttribute( "index" ) && node.IsAttribute( "value" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
