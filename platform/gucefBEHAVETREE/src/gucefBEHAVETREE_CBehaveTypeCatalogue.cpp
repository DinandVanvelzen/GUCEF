/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#include "gucefBEHAVETREE_CBehaveDocumentFile.h"
#define GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#include "gucefBEHAVETREE_CBehaveTypeCatalogue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CBehaveTypeCatalogue::FormatName = "gupbtypes";
const CString CBehaveTypeCatalogue::FileExtension = ".gupbtypes";
const CString CBehaveTypeCatalogue::DefaultCodecName = "json";
const UInt32 CBehaveTypeCatalogue::FormatVersion = 1;

/*-------------------------------------------------------------------------*/

CBehaveTypeCatalogue::CBehaveTypeCatalogue( void )
    : CORE::CIConfigurable()
    , m_name()
    , m_types()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveTypeCatalogue::~CBehaveTypeCatalogue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeCatalogue::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeCatalogue::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CBehaveTypeCatalogue::TTypeVector&
CBehaveTypeCatalogue::GetTypes( void ) const
{GUCEF_TRACE;

    return m_types;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeCatalogue::SetType( const CBehaveTypeDescriptor& value )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_types.size(); ++i )
    {
        if ( m_types[ i ].GetRole() == value.GetRole() && m_types[ i ].GetTypeName() == value.GetTypeName() && m_types[ i ].GetClassName() == value.GetClassName() )
        {
            m_types[ i ] = value;
            return;
        }
    }
    m_types.push_back( value );
}

/*-------------------------------------------------------------------------*/

const CBehaveTypeDescriptor*
CBehaveTypeCatalogue::FindType( const CString& role, const CString& typeName, const CString& className ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_types.size(); ++i )
        if ( m_types[ i ].GetRole() == role && m_types[ i ].GetTypeName() == typeName && m_types[ i ].GetClassName() == className )
            return &m_types[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeCatalogue::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode& document = CBehaveDocumentFile::FindDocument( config );
    if ( CBehaveConfigSupport::ReadString( document, "format" ) != FormatName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CBehaveTypeCatalogue: the document does not have the format \"" << FormatName << "\"" );
        return false;
    }
    CBehaveTypeCatalogue parsed;
    parsed.m_name = CBehaveConfigSupport::ReadString( document, "name" );
    const CORE::CDataNode* typesNode = document.FindChild( "types" );
    if ( GUCEF_NULL != typesNode )
    {
        for ( CORE::CDataNode::const_iterator i = typesNode->ConstBegin(); i != typesNode->ConstEnd(); ++i )
        {
            CBehaveTypeDescriptor item;
            if ( !item.Deserialize( *(*i) ) )
                return false;
            parsed.m_types.push_back( item );
        }
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeCatalogue::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) ||
         !CBehaveConfigSupport::WriteString( config, "name", m_name ) )
        return false;
    if ( !m_types.empty() )
    {
        CORE::CDataNode* listNode = config.AddChild( "types", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == listNode )
            return false;
        for ( size_t i=0; i<m_types.size(); ++i )
        {
            CORE::CDataNode* itemNode = listNode->AddChild( "type", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == itemNode || !m_types[ i ].Serialize( *itemNode ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CBehaveTypeCatalogue::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return CBehaveDocumentFile::MakeFileName( name, FileExtension, codecName );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeCatalogue::LoadFromFile( const CString& path )
{GUCEF_TRACE;

    CORE::CDataNode document;
    return CBehaveDocumentFile::LoadTree( path, document ) && LoadConfig( document );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeCatalogue::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    return SaveConfig( document ) && CBehaveDocumentFile::StoreTree( path, document );
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeCatalogue::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::BEHAVETREE::CBehaveTypeCatalogue";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeCatalogue::operator!=( const CBehaveTypeCatalogue& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeCatalogue::operator==( const CBehaveTypeCatalogue& other ) const
{GUCEF_TRACE;

    if ( m_name != other.m_name || m_types.size() != other.m_types.size() )
        return false;
    for ( size_t i=0; i<m_types.size(); ++i )
        if ( m_types[ i ] != other.m_types[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
