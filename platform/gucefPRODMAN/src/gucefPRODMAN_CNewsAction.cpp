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

#include "gucefPRODMAN_CNewsAction.h"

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

CNewsAction::CNewsAction( void )
    : CORE::CIDataNodeSerializable()
    , m_kind()
    , m_target()
    , m_store()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsAction::CNewsAction( const CNewsAction& src )
    : CORE::CIDataNodeSerializable( src )
    , m_kind( src.m_kind )
    , m_target( src.m_target )
    , m_store( src.m_store )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsAction::~CNewsAction()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsAction&
CNewsAction::operator=( const CNewsAction& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_kind = src.m_kind;
        m_target = src.m_target;
        m_store = src.m_store;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CNewsAction::operator==( const CNewsAction& other ) const
{GUCEF_TRACE;

    return m_kind == other.m_kind &&
           m_target == other.m_target &&
           m_store == other.m_store;
}

/*-------------------------------------------------------------------------*/

bool
CNewsAction::operator!=( const CNewsAction& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CNewsAction::SetKind( const CORE::CString& value )
{GUCEF_TRACE;

    m_kind = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsAction::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CNewsAction::SetTarget( const CORE::CString& value )
{GUCEF_TRACE;

    m_target = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsAction::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CNewsAction::SetStore( const CORE::CString& value )
{GUCEF_TRACE;

    m_store = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsAction::GetStore( void ) const
{GUCEF_TRACE;

    return m_store;
}

/*-------------------------------------------------------------------------*/

const char*
CNewsAction::ActionKindToString( TActionKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case ACTION_SELECT_PRODUCT:         return "select-product";
        case ACTION_INSTALL_PRODUCT:        return "install-product";
        case ACTION_OPEN_URL:               return "open-url";
        case ACTION_OPEN_STORE_PAGE:        return "open-store-page";
        case ACTION_OPEN_RELEASE_NOTES:     return "open-release-notes";
        default:                            return "";
    }
}

/*-------------------------------------------------------------------------*/

bool
CNewsAction::TryParseActionKind( const CORE::CString& text, TActionKind& kind )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
    {
        kind = ACTION_NONE;
        return true;
    }
    static const TActionKind kinds[] = { ACTION_NONE, ACTION_SELECT_PRODUCT, ACTION_INSTALL_PRODUCT, ACTION_OPEN_URL, ACTION_OPEN_STORE_PAGE, ACTION_OPEN_RELEASE_NOTES };
    for ( size_t i=0; i<sizeof( kinds ) / sizeof( kinds[ 0 ] ); ++i )
    {
        if ( text == ActionKindToString( kinds[ i ] ) )
        {
            kind = kinds[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CNewsAction::TActionKind
CNewsAction::GetActionKind( void ) const
{GUCEF_TRACE;

    TActionKind kind = ACTION_NONE;
    TryParseActionKind( m_kind, kind );
    return kind;
}

/*-------------------------------------------------------------------------*/

void
CNewsAction::SetActionKind( TActionKind kind )
{GUCEF_TRACE;

    m_kind = ActionKindToString( kind );
}

/*-------------------------------------------------------------------------*/

bool
CNewsAction::OpensLink( void ) const
{GUCEF_TRACE;

    const TActionKind kind = GetActionKind();
    return ACTION_OPEN_URL == kind || ACTION_OPEN_STORE_PAGE == kind || ACTION_OPEN_RELEASE_NOTES == kind;
}

/*-------------------------------------------------------------------------*/

void
CNewsAction::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    TActionKind kind = ACTION_NONE;
    if ( !TryParseActionKind( m_kind, kind ) )
    {
        CProductDocumentRules::AddProblem( problems, where, "the news action \"" + m_kind + "\" is not one of the actions a news item may have" );
        return;
    }
    switch ( kind )
    {
        case ACTION_NONE:
            if ( !m_target.IsNULLOrEmpty() || !m_store.IsNULLOrEmpty() )
                CProductDocumentRules::AddProblem( problems, where, "a news item without an action has a target" );
            break;
        case ACTION_SELECT_PRODUCT:
        case ACTION_INSTALL_PRODUCT:
            if ( !CProductDocumentRules::IsIdentifier( m_target ) )
                CProductDocumentRules::AddProblem( problems, where, "the target of the action \"" + m_kind + "\" is not a product id" );
            break;
        case ACTION_OPEN_URL:
            if ( !CProductDocumentRules::IsWebUrl( m_target, false ) )
                CProductDocumentRules::AddProblem( problems, where, "the target of the action \"" + m_kind + "\" is not an http or https link" );
            break;
        case ACTION_OPEN_STORE_PAGE:
            if ( !CProductDocumentRules::IsWebUrl( m_target, false ) )
                CProductDocumentRules::AddProblem( problems, where, "the target of the action \"" + m_kind + "\" is not an http or https link" );
            if ( !CProductDocumentRules::IsIdentifier( m_store ) )
                CProductDocumentRules::AddProblem( problems, where, "the action \"" + m_kind + "\" does not name the store the page belongs to" );
            break;
        case ACTION_OPEN_RELEASE_NOTES:
            if ( !CProductDocumentRules::IsWebUrl( m_target, false ) && !CProductDocumentRules::IsIdentifier( m_target ) )
                CProductDocumentRules::AddProblem( problems, where, "the target of the action \"" + m_kind + "\" is neither an http or https link nor a product id" );
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CNewsAction::Serialize( CORE::CDataNode& domRootNode                        ,
               const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_kind.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "kind", m_kind );
    if ( !m_target.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "target", m_target );
    if ( !m_store.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "store", m_store );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNewsAction::Deserialize( const CORE::CDataNode& domRootNode                  ,
               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CNewsAction value;
    value.m_kind = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "kind" );
    value.m_target = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "target" );
    value.m_store = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "store" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CNewsAction::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CNewsAction( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsAction::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CNewsAction";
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
