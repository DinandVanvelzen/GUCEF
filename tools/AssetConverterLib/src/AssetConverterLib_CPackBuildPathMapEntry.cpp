/*
 *  AssetConverterLib: where a source file is in the packs of a variant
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

#include "AssetConverterLib_CPackBuildPathMapEntry.h"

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

CPackBuildPathMapEntry::CPackBuildPathMapEntry( void )
    : m_sourcePath()
    , m_itemId()
    , m_packId()
    , m_packPath()
    , m_required( true )
    , m_primary( false )
    , m_size( 0 )
    , m_sha256()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPathMapEntry::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    return node.SetAttribute( "sourcePath", CORE::CVariant( m_sourcePath ) ) &&
           node.SetAttribute( "item", CORE::CVariant( m_itemId ) ) &&
           node.SetAttribute( "pack", CORE::CVariant( m_packId ) ) &&
           node.SetAttribute( "packPath", CORE::CVariant( m_packPath ) ) &&
           node.SetAttribute( "required", m_required ) &&
           node.SetAttribute( "primary", m_primary ) &&
           node.SetAttribute( "size", m_size ) &&
           node.SetAttribute( "sha256", CORE::CVariant( m_sha256 ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPathMapEntry::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_sourcePath = node.GetAttributeValue( "sourcePath" ).AsString();
    m_itemId = node.GetAttributeValue( "item" ).AsString();
    m_packId = node.GetAttributeValue( "pack" ).AsString();
    m_packPath = node.GetAttributeValue( "packPath" ).AsString();
    m_required = node.GetAttributeValue( "required" ).AsBool();
    m_primary = node.GetAttributeValue( "primary" ).AsBool();
    m_size = node.GetAttributeValue( "size" ).AsUInt64();
    m_sha256 = node.GetAttributeValue( "sha256" ).AsString();
    return node.IsAttribute( "sourcePath" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
