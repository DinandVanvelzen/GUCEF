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

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#include "gucefPATCHER_CReleaseComponent.h"
#define GUCEF_PATCHER_CRELEASECOMPONENT_H
#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */

#include "gucefPRODMAN_CProductCatalogueComponent.h"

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

CProductCatalogueComponent::CProductCatalogueComponent( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_ownership()
    , m_optional( false )
    , m_description()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueComponent::CProductCatalogueComponent( const CProductCatalogueComponent& src )
    : CORE::CIDataNodeSerializable( src )
    , m_name( src.m_name )
    , m_ownership( src.m_ownership )
    , m_optional( src.m_optional )
    , m_description( src.m_description )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueComponent::~CProductCatalogueComponent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogueComponent&
CProductCatalogueComponent::operator=( const CProductCatalogueComponent& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_name = src.m_name;
        m_ownership = src.m_ownership;
        m_optional = src.m_optional;
        m_description = src.m_description;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::operator==( const CProductCatalogueComponent& other ) const
{GUCEF_TRACE;

    return m_name == other.m_name &&
           m_ownership == other.m_ownership &&
           m_optional == other.m_optional &&
           m_description == other.m_description;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::operator!=( const CProductCatalogueComponent& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueComponent::SetName( const CORE::CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueComponent::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueComponent::SetOwnership( const CORE::CString& value )
{GUCEF_TRACE;

    m_ownership = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueComponent::GetOwnership( void ) const
{GUCEF_TRACE;

    return m_ownership;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueComponent::SetOptional( bool value )
{GUCEF_TRACE;

    m_optional = value;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::GetOptional( void ) const
{GUCEF_TRACE;

    return m_optional;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueComponent::SetDescription( const CORE::CString& value )
{GUCEF_TRACE;

    m_description = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueComponent::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::IsStoreOwned( void ) const
{GUCEF_TRACE;

    return m_ownership == PATCHER::CReleaseComponent::OwnershipStore;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::IsLauncherOwned( void ) const
{GUCEF_TRACE;

    return m_ownership == PATCHER::CReleaseComponent::OwnershipLauncher;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogueComponent::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_name ) )
        CProductDocumentRules::AddProblem( problems, where, "the component name \"" + m_name + "\" is not an identifier" );
    if ( !IsStoreOwned() && !IsLauncherOwned() )
        CProductDocumentRules::AddProblem( problems, where, "the ownership of the component \"" + m_name + "\" is \"" + m_ownership + "\", not \"store\" or \"launcher\"" );
    if ( !CProductDocumentRules::IsMultilineText( m_description, CProductDocumentRules::MaxDescriptionBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the description of the component \"" + m_name + "\" is not valid text" );
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_name.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "name", m_name );
    if ( !m_ownership.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "ownership", m_ownership );
    domRootNode.SetAttribute( "optional", m_optional );
    if ( !m_description.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "description", m_description );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogueComponent::Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductCatalogueComponent value;
    value.m_name = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "name" );
    value.m_ownership = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "ownership" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "optional", false, value.m_optional ) )
        return false;
    value.m_description = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "description" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductCatalogueComponent::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductCatalogueComponent( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogueComponent::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductCatalogueComponent";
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
