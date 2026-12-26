/*
 *  AssetConverterLib: a file of the staged content of an output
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

#include "AssetConverterLib_CPackBuildStagedFile.h"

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

CPackBuildStagedFile::CPackBuildStagedFile( void )
    : m_packPath()
    , m_vfsPath()
    , m_size( 0 )
    , m_sha256()
    , m_contentClass()
    , m_itemType()
    , m_itemId()
    , m_codec()
    , m_archiveType()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStagedFile::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "path", m_packPath );
    node.SetAttribute( "file", m_vfsPath );
    node.SetAttribute( "size", m_size );
    node.SetAttribute( "sha256", m_sha256 );
    CPackProject::WriteText( node, "contentClass", m_contentClass );
    CPackProject::WriteText( node, "type", m_itemType );
    CPackProject::WriteText( node, "item", m_itemId );
    CPackProject::WriteText( node, "codec", m_codec );
    CPackProject::WriteText( node, "archiveType", m_archiveType );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStagedFile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_packPath = CPackProject::ReadText( node, "path" );
    m_vfsPath = CPackProject::ReadText( node, "file" );
    m_size = CPackProject::ReadNumber( node, "size", 0 );
    m_sha256 = CPackProject::ReadText( node, "sha256" );
    m_contentClass = CPackProject::ReadText( node, "contentClass" );
    m_itemType = CPackProject::ReadText( node, "type" );
    m_itemId = CPackProject::ReadText( node, "item" );
    m_codec = CPackProject::ReadText( node, "codec" );
    m_archiveType = CPackProject::ReadText( node, "archiveType" );
    return !m_packPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
