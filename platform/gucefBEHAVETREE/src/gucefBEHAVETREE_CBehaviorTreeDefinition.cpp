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


#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"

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

const CString CBehaviorTreeDefinition::FormatName = "gupbt";
const CString CBehaviorTreeDefinition::FileExtension = ".gupbt";
const CString CBehaviorTreeDefinition::DefaultCodecName = "json";
const UInt32 CBehaviorTreeDefinition::FormatVersion = 1;

/*-------------------------------------------------------------------------*/

CBehaviorTreeDefinition::CBehaviorTreeDefinition( void )
    : CORE::CIConfigurable()
    , m_name()
    , m_blackboardName()
    , m_root()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDefinition::CBehaviorTreeDefinition( const CString& name )
    : CORE::CIConfigurable()
    , m_name( name )
    , m_blackboardName()
    , m_root()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDefinition::~CBehaviorTreeDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDefinition::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeDefinition::GetBlackboardName( void ) const
{GUCEF_TRACE;

    return m_blackboardName;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDefinition::SetBlackboardName( const CString& blackboardName )
{GUCEF_TRACE;

    m_blackboardName = blackboardName;
}

/*-------------------------------------------------------------------------*/

const TBehaviorTreeNodeDefinitionNoLockPtr&
CBehaviorTreeDefinition::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDefinition::SetRoot( const TBehaviorTreeNodeDefinitionNoLockPtr& root )
{GUCEF_TRACE;

    m_root = root;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::Validate( CString& problem ) const
{GUCEF_TRACE;

    if ( m_root.IsNULL() )
    {
        problem = "the tree has no root node";
        return false;
    }
    return m_root->Validate( problem );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode& document = CBehaveDocumentFile::FindDocument( config );

    const CString format = CBehaveConfigSupport::ReadString( document, "format", FormatName );
    if ( format != FormatName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeDefinition: the document has the format \"" << format << "\" instead of \"" << FormatName << "\"" );
        return false;
    }
    const UInt32 version = CBehaveConfigSupport::ReadUInt32( document, "version", FormatVersion );
    if ( version > FormatVersion )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeDefinition: the document has version " << version << ", this reader knows version " << FormatVersion << ", members it does not know are ignored" );
    }

    CBehaviorTreeDefinition parsed;
    parsed.m_name = CBehaveConfigSupport::ReadString( document, "name" );
    parsed.m_blackboardName = CBehaveConfigSupport::ReadString( document, "blackboard" );
    const CORE::CDataNode* rootNode = document.FindChild( "root" );
    if ( GUCEF_NULL != rootNode )
    {
        TBehaviorTreeNodeDefinitionNoLockPtr root( GUCEF_NEW CBehaviorTreeNodeDefinition() );
        if ( !root->Deserialize( *rootNode ) )
            return false;
        parsed.m_root = root;
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeDefinition: Cannot write an invalid tree: " << problem );
        return false;
    }

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) )
        return false;
    if ( !CBehaveConfigSupport::WriteString( config, "name", m_name ) || !CBehaveConfigSupport::WriteString( config, "blackboard", m_blackboardName ) )
        return false;

    CORE::CDataNode* rootNode = config.AddChild( "root", GUCEF_DATATYPE_OBJECT );
    return GUCEF_NULL != rootNode && m_root->Serialize( *rootNode );
}

/*-------------------------------------------------------------------------*/

CString
CBehaviorTreeDefinition::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return CBehaveDocumentFile::MakeFileName( name, FileExtension, codecName );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::LoadFromFile( const CString& path )
{GUCEF_TRACE;

    CORE::CDataNode document;
    return CBehaveDocumentFile::LoadTree( path, document ) && LoadConfig( document );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    return SaveConfig( document ) && CBehaveDocumentFile::StoreTree( path, document );
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::BEHAVETREE::CBehaviorTreeDefinition";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::operator==( const CBehaviorTreeDefinition& other ) const
{GUCEF_TRACE;

    if ( m_name != other.m_name || m_blackboardName != other.m_blackboardName || m_root.IsNULL() != other.m_root.IsNULL() )
        return false;
    return m_root.IsNULL() || *m_root.GetPointer() == *other.m_root.GetPointer();
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDefinition::operator!=( const CBehaviorTreeDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
