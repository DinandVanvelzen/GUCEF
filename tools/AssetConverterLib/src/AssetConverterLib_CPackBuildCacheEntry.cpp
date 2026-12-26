/*
 *  AssetConverterLib: an entry of the build cache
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackBuildCacheEntry.h"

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

CPackBuildCacheEntry::CPackBuildCacheEntry( void )
    : m_key()
    , m_vfsFolder()
    , m_files()
    , m_keyParts()
    , m_result()
    , m_sizeInBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCacheEntry::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    // the folder is where the entry was found and is not written: a cache can move
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "key", m_key );
    node.SetAttribute( "size", m_sizeInBytes );
    CPackProject::WriteObject( node, "files", m_files );
    CPackProject::WriteObject( node, "keyParts", m_keyParts );
    return m_result.Serialize( *node.AddChild( "result", GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCacheEntry::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_key = CPackProject::ReadText( node, "key" );
    m_sizeInBytes = CPackProject::ReadNumber( node, "size", 0 );
    CPackProject::ReadObject( node, "files", m_files );
    CPackProject::ReadObject( node, "keyParts", m_keyParts );
    const CORE::CDataNode* stored = node.FindChild( "result" );
    return !m_key.IsNULLOrEmpty() && GUCEF_NULL != stored && m_result.Deserialize( *stored );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
