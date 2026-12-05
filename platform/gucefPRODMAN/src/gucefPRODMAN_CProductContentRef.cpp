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

#include "gucefPRODMAN_CProductContentRef.h"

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

CProductContentRef::CProductContentRef( void )
    : CORE::CIDataNodeSerializable()
    , m_packProduct()
    , m_packPath( "launcher-content.json" )
    , m_artMount()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductContentRef::CProductContentRef( const CProductContentRef& src )
    : CORE::CIDataNodeSerializable( src )
    , m_packProduct( src.m_packProduct )
    , m_packPath( src.m_packPath )
    , m_artMount( src.m_artMount )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductContentRef::~CProductContentRef()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductContentRef&
CProductContentRef::operator=( const CProductContentRef& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_packProduct = src.m_packProduct;
        m_packPath = src.m_packPath;
        m_artMount = src.m_artMount;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductContentRef::operator==( const CProductContentRef& other ) const
{GUCEF_TRACE;

    return m_packProduct == other.m_packProduct &&
           m_packPath == other.m_packPath &&
           m_artMount == other.m_artMount;
}

/*-------------------------------------------------------------------------*/

bool
CProductContentRef::operator!=( const CProductContentRef& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductContentRef::SetPackProduct( const CORE::CString& value )
{GUCEF_TRACE;

    m_packProduct = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductContentRef::GetPackProduct( void ) const
{GUCEF_TRACE;

    return m_packProduct;
}

/*-------------------------------------------------------------------------*/

void
CProductContentRef::SetPackPath( const CORE::CString& value )
{GUCEF_TRACE;

    m_packPath = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductContentRef::GetPackPath( void ) const
{GUCEF_TRACE;

    return m_packPath;
}

/*-------------------------------------------------------------------------*/

void
CProductContentRef::SetArtMount( const CORE::CString& value )
{GUCEF_TRACE;

    m_artMount = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductContentRef::GetArtMount( void ) const
{GUCEF_TRACE;

    return m_artMount;
}

/*-------------------------------------------------------------------------*/

void
CProductContentRef::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !m_packProduct.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_packProduct ) )
        CProductDocumentRules::AddProblem( problems, where, "the content pack product \"" + m_packProduct + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsRelativePath( m_packPath, false ) )
        CProductDocumentRules::AddProblem( problems, where, "the content pack path is not a relative path" );
    if ( !CProductDocumentRules::IsRelativePath( m_artMount, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the art mount is not a relative VFS path" );
}

/*-------------------------------------------------------------------------*/

bool
CProductContentRef::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_packProduct.IsNULLOrEmpty() && m_artMount.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CProductContentRef::Serialize( CORE::CDataNode& domRootNode                        ,
                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_packProduct.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "packProduct", m_packProduct );
    if ( !m_packPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "packPath", m_packPath );
    if ( !m_artMount.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "artMount", m_artMount );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductContentRef::Deserialize( const CORE::CDataNode& domRootNode                  ,
                      const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductContentRef value;
    value.m_packProduct = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "packProduct" );
    value.m_packPath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "packPath" );
    value.m_artMount = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "artMount" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductContentRef::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductContentRef( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductContentRef::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductContentRef";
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
