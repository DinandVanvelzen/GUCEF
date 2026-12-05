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

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductCatalogueChannel.h"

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

CProductCatalogueChannel::CProductCatalogueChannel( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_label()
    , m_pointerPath()
    , m_isDefault( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueChannel::CProductCatalogueChannel( const CORE::CString& name, const CORE::CString& label, bool isDefault )
    : CORE::CIDataNodeSerializable()
    , m_name( name )
    , m_label( label )
    , m_pointerPath()
    , m_isDefault( isDefault )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueChannel::CProductCatalogueChannel( const CProductCatalogueChannel& src )
    : CORE::CIDataNodeSerializable( src )
    , m_name( src.m_name )
    , m_label( src.m_label )
    , m_pointerPath( src.m_pointerPath )
    , m_isDefault( src.m_isDefault )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueChannel::~CProductCatalogueChannel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueChannel&
CProductCatalogueChannel::operator=( const CProductCatalogueChannel& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_name = src.m_name;
        m_label = src.m_label;
        m_pointerPath = src.m_pointerPath;
        m_isDefault = src.m_isDefault;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueChannel::operator==( const CProductCatalogueChannel& other ) const
{GUCEF_TRACE;

    return m_name == other.m_name && m_label == other.m_label && m_pointerPath == other.m_pointerPath && m_isDefault == other.m_isDefault;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueChannel::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueChannel::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueChannel::SetLabel( const CORE::CString& label )
{GUCEF_TRACE;

    m_label = label;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueChannel::GetLabel( void ) const
{GUCEF_TRACE;

    return m_label;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductCatalogueChannel::GetDisplayLabel( void ) const
{GUCEF_TRACE;

    return m_label.IsNULLOrEmpty() ? m_name : m_label;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueChannel::SetPointerPath( const CORE::CString& pointerPath )
{GUCEF_TRACE;

    m_pointerPath = pointerPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueChannel::GetPointerPath( void ) const
{GUCEF_TRACE;

    return m_pointerPath;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueChannel::ResolvePointerPath( const CORE::CString& product, CORE::CString& path ) const
{GUCEF_TRACE;

    if ( !m_pointerPath.IsNULLOrEmpty() )
    {
        path = m_pointerPath;
        return true;
    }
    return PATCHER::CRepositoryLayout::GetPointerPath( product, m_name, path );
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueChannel::SetDefault( bool isDefault )
{GUCEF_TRACE;

    m_isDefault = isDefault;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueChannel::IsDefault( void ) const
{GUCEF_TRACE;

    return m_isDefault;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueChannel::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_name ) )
        CProductDocumentRules::AddProblem( problems, where, "the channel name \"" + m_name + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_label, CProductDocumentRules::MaxTextBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the label of the channel \"" + m_name + "\" is not plain text of at most 256 bytes" );
    if ( !CProductDocumentRules::IsRelativePath( m_pointerPath, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the pointer path of the channel \"" + m_name + "\" is not a relative path" );
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueChannel::Serialize( CORE::CDataNode& domRootNode                        ,
                                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "name", m_name );
    if ( !m_label.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "label", m_label );
    if ( !m_pointerPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "pointer", m_pointerPath );
    domRootNode.SetAttribute( "default", m_isDefault );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueChannel::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                       const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductCatalogueChannel channel;
    channel.m_name = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "name" );
    channel.m_label = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "label" );
    channel.m_pointerPath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "pointer" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "default", false, channel.m_isDefault ) )
        return false;
    *this = channel;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductCatalogueChannel::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductCatalogueChannel( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueChannel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductCatalogueChannel";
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
