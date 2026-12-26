/*
 *  AssetConverterLib: a compression rule of a pack configuration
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

#include "AssetConverterLib_CPackBuildCompressionRule.h"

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

CPackBuildCompressionRule::CPackBuildCompressionRule( void )
    : m_types()
    , m_paths()
    , m_codec()
    , m_level( 0 )
    , m_solid( false )
    , m_scope()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCompressionRule::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteTextList( node, "types", m_types );
    CPackProject::WriteTextList( node, "paths", m_paths );
    node.SetAttribute( "codec", m_codec );
    if ( 0 != m_level )
        node.SetAttribute( "level", m_level );
    if ( m_solid )
        node.SetAttribute( "solid", m_solid );
    if ( !m_scope.IsNULLOrEmpty() )
        node.SetAttribute( "scope", m_scope );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCompressionRule::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_types.clear();
    m_paths.clear();
    CPackProject::ReadTextList( node, "types", m_types );
    CPackProject::ReadTextList( node, "paths", m_paths );
    m_codec = CPackProject::ReadText( node, "codec" );
    m_level = node.GetAttributeValueOrChildValueByName( "level" ).AsInt32( 0 );
    m_solid = CPackProject::ReadFlag( node, "solid", false );
    m_scope = CPackProject::ReadText( node, "scope" ).Lowercase();
    return !m_codec.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
