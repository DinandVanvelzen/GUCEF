/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductRepositoryRef.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductRepositoryRef::CProductRepositoryRef( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_source()
    , m_uri()
    , m_priority( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductRepositoryRef::CProductRepositoryRef( const CProductRepositoryRef& src )
    : CORE::CIDataNodeSerializable( src )
    , m_id( src.m_id )
    , m_source( src.m_source )
    , m_uri( src.m_uri )
    , m_priority( src.m_priority )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductRepositoryRef::~CProductRepositoryRef()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductRepositoryRef&
CProductRepositoryRef::operator=( const CProductRepositoryRef& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_id = src.m_id;
        m_source = src.m_source;
        m_uri = src.m_uri;
        m_priority = src.m_priority;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductRepositoryRef::operator==( const CProductRepositoryRef& other ) const
{GUCEF_TRACE;

    return m_id == other.m_id &&
           m_source == other.m_source &&
           m_uri == other.m_uri &&
           m_priority == other.m_priority;
}

/*-------------------------------------------------------------------------*/

bool
CProductRepositoryRef::operator!=( const CProductRepositoryRef& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductRepositoryRef::SetId( const CORE::CString& value )
{GUCEF_TRACE;

    m_id = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRepositoryRef::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CProductRepositoryRef::SetSource( const CORE::CString& value )
{GUCEF_TRACE;

    m_source = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRepositoryRef::GetSource( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

void
CProductRepositoryRef::SetUri( const CORE::CString& value )
{GUCEF_TRACE;

    m_uri = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRepositoryRef::GetUri( void ) const
{GUCEF_TRACE;

    return m_uri;
}

/*-------------------------------------------------------------------------*/

void
CProductRepositoryRef::SetPriority( UInt32 value )
{GUCEF_TRACE;

    m_priority = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductRepositoryRef::GetPriority( void ) const
{GUCEF_TRACE;

    return m_priority;
}

/*-------------------------------------------------------------------------*/

void
CProductRepositoryRef::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_id ) )
        CProductDocumentRules::AddProblem( problems, where, "the repository id \"" + m_id + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsRelativePath( m_source, false ) )
        CProductDocumentRules::AddProblem( problems, where, "the source of the repository \"" + m_id + "\" is not a relative VFS path" );
    if ( !CProductDocumentRules::IsText( m_uri, CProductDocumentRules::MaxUrlBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the URI of the repository \"" + m_id + "\" is not plain text of at most 2048 bytes" );
}

/*-------------------------------------------------------------------------*/

bool
CProductRepositoryRef::Serialize( CORE::CDataNode& domRootNode                        ,
                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_id.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "id", m_id );
    if ( !m_source.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "source", m_source );
    if ( !m_uri.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "uri", m_uri );
    domRootNode.SetAttribute( "priority", m_priority );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductRepositoryRef::Deserialize( const CORE::CDataNode& domRootNode                  ,
                         const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductRepositoryRef value;
    value.m_id = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "id" );
    value.m_source = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "source" );
    value.m_uri = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "uri" );
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "priority", 0, 0xFFFFFFFFu, value.m_priority ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductRepositoryRef::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductRepositoryRef( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRepositoryRef::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductRepositoryRef";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
