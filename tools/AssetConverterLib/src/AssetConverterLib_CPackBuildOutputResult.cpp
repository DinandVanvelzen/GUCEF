/*
 *  AssetConverterLib: what became of an output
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

#include "AssetConverterLib_CPackBuildOutputResult.h"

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

CPackBuildOutputResult::CPackBuildOutputResult( void )
    : m_success( false )
    , m_kind()
    , m_files()
    , m_mountDescriptionVfsPath()
    , m_rootDigest()
    , m_packId()
    , m_entryCount( 0 )
    , m_contentSize( 0 )
    , m_packedSize( 0 )
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildOutputResult::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "success", m_success );
    node.SetAttribute( "kind", m_kind );
    CPackProject::WriteTextList( node, "files", m_files );
    CPackProject::WriteText( node, "mountDescription", m_mountDescriptionVfsPath );
    CPackProject::WriteText( node, "rootDigest", m_rootDigest );
    CPackProject::WriteText( node, "packId", m_packId );
    node.SetAttribute( "entryCount", m_entryCount );
    node.SetAttribute( "contentSize", m_contentSize );
    node.SetAttribute( "packedSize", m_packedSize );
    if ( m_problems.empty() )
        return true;
    bool serialized = true;
    CORE::CDataNode* list = node.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_problems.size(); ++i )
        serialized = m_problems[ i ].Serialize( *list->AddChild( CORE::CString::Empty ) ) && serialized;
    return serialized;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildOutputResult::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_success = CPackProject::ReadFlag( node, "success", false );
    m_kind = CPackProject::ReadText( node, "kind" );
    m_files.clear();
    CPackProject::ReadTextList( node, "files", m_files );
    m_mountDescriptionVfsPath = CPackProject::ReadText( node, "mountDescription" );
    m_rootDigest = CPackProject::ReadText( node, "rootDigest" );
    m_packId = CPackProject::ReadText( node, "packId" );
    m_entryCount = (UInt32) CPackProject::ReadNumber( node, "entryCount", 0 );
    m_contentSize = CPackProject::ReadNumber( node, "contentSize", 0 );
    m_packedSize = CPackProject::ReadNumber( node, "packedSize", 0 );
    m_problems.clear();
    const CORE::CDataNode* list = node.FindChild( "problems" );
    if ( GUCEF_NULL == list )
        return true;
    bool deserialized = true;
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        m_problems.push_back( CPackProjectProblem() );
        deserialized = m_problems.back().Deserialize( *(*i) ) && deserialized;
        ++i;
    }
    return deserialized;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
