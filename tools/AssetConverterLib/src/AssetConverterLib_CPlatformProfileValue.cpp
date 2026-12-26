/*
 *  AssetConverterLib: an effective value of a platform profile with its origin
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

#include "AssetConverterLib_CPlatformProfileValue.h"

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

CPlatformProfileValue::CPlatformProfileValue( void )
    : m_path()
    , m_value()
    , m_layer( PACKVALUELAYER_PROFILE )
    , m_origin()
    , m_source( PLATFORMVALUESOURCE_ESTIMATE )
    , m_reference()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileValue::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "path", m_path );
    node.SetAttribute( "value", m_value );
    node.SetAttribute( "layer", PackValueLayerToString( m_layer ) );
    CPackProject::WriteText( node, "origin", m_origin );
    node.SetAttribute( "source", PlatformValueSourceToString( m_source ) );
    CPackProject::WriteText( node, "ref", m_reference );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileValue::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_path = CPackProject::ReadText( node, "path" );
    m_value = node.GetAttributeValueOrChildValueByName( "value" );
    m_origin = CPackProject::ReadText( node, "origin" );
    m_reference = CPackProject::ReadText( node, "ref" );
    return !m_path.IsNULLOrEmpty() &&
           PackValueLayerFromString( CPackProject::ReadText( node, "layer" ), m_layer ) &&
           PlatformValueSourceFromString( CPackProject::ReadText( node, "source" ), m_source );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
