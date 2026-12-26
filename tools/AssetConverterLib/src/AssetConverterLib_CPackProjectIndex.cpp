/*
 *  AssetConverterLib: the declaration of an index file of a pack project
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

#include "AssetConverterLib_CPackProjectIndex.h"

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

const CORE::CString CPackProjectIndex::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectIndex";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectIndex::CPackProjectIndex( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_itemId()
    , m_codec()
    , m_references()
    , m_roots()
    , m_ignoreRoots()
    , m_onMissing( PACKMISSINGACTION_ERROR )
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectIndex::~CPackProjectIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectIndex::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    domRootNode.SetAttribute( "item", m_itemId );
    domRootNode.SetAttribute( "codec", m_codec );
    bool success = CPackProject::WriteArray( domRootNode, "references", m_references, settings );
    if ( !m_roots.empty() )
    {
        CORE::CDataNode* object = domRootNode.AddChild( "roots", GUCEF_DATATYPE_OBJECT );
        for ( size_t i=0; i<m_roots.size(); ++i )
            success = m_roots[ i ].Serialize( *object->AddChild( m_roots[ i ].GetName() ), settings ) && success;
    }
    CPackProject::WriteTextList( domRootNode, "ignoreRoots", m_ignoreRoots );
    domRootNode.SetAttribute( "onMissing", CORE::CString( PackMissingActionToString( m_onMissing ) ) );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectIndex::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    m_itemId = CPackProject::ReadText( domRootNode, "item" );
    m_codec = CPackProject::ReadText( domRootNode, "codec" );
    bool success = CPackProject::ReadArray( domRootNode, "references", m_references, settings );
    m_roots.clear();
    const CORE::CDataNode* object = domRootNode.FindChild( "roots" );
    if ( GUCEF_NULL != object )
    {
        CORE::CDataNode::const_iterator i = object->ConstBegin();
        while ( i != object->ConstEnd() )
        {
            m_roots.push_back( CPackProjectIndexRoot() );
            success = m_roots.back().Deserialize( *(*i), settings ) && success;
            ++i;
        }
    }
    CPackProject::ReadTextList( domRootNode, "ignoreRoots", m_ignoreRoots );
    m_onMissing = PACKMISSINGACTION_ERROR;
    const CORE::CString action = CPackProject::ReadText( domRootNode, "onMissing" );
    if ( !action.IsNULLOrEmpty() )
        success = PackMissingActionFromString( action, m_onMissing ) && success;
    CPackProject::ReadUnknown( domRootNode, "id,item,codec,references,roots,ignoreRoots,onMissing", m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectIndex::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectIndex( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectIndex::GetClassTypeName( void ) const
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
