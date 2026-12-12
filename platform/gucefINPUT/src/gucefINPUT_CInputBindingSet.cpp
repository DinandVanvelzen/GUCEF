/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputBindingSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CInputBindingSet::FormatName = "gupinput";
const CString CInputBindingSet::FileExtension = ".gupinput";
const CString CInputBindingSet::DefaultCodecName = "json";
const UInt32 CInputBindingSet::FormatVersion = 1;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputBindingSet::CInputBindingSet( void )
    : CORE::CIConfigurable()
    , m_actions()
    , m_contexts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputBindingSet::~CInputBindingSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInputBindingSet::Clear( void )
{GUCEF_TRACE;

    m_actions.clear();
    m_contexts.clear();
}

/*-------------------------------------------------------------------------*/

void
CInputBindingSet::AddAction( const CInputActionDefinition& action )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_actions.size(); ++i )
        if ( m_actions[ i ].name == action.name )
        {
            m_actions[ i ] = action;
            return;
        }
    m_actions.push_back( action );
}

/*-------------------------------------------------------------------------*/

void
CInputBindingSet::AddContext( const CInputMappingContext& context )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_contexts.size(); ++i )
        if ( m_contexts[ i ].name == context.name )
        {
            m_contexts[ i ] = context;
            return;
        }
    m_contexts.push_back( context );
}

/*-------------------------------------------------------------------------*/

const CInputActionDefinition*
CInputBindingSet::FindAction( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_actions.size(); ++i )
        if ( m_actions[ i ].name == name )
            return &m_actions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CInputMappingContext*
CInputBindingSet::FindContext( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_contexts.size(); ++i )
        if ( m_contexts[ i ].name == name )
            return &m_contexts[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CInputBindingSet::TActionVector&
CInputBindingSet::GetActions( void ) const
{GUCEF_TRACE;

    return m_actions;
}

/*-------------------------------------------------------------------------*/

const CInputBindingSet::TContextVector&
CInputBindingSet::GetContexts( void ) const
{GUCEF_TRACE;

    return m_contexts;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::Validate( CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_actions.size(); ++i )
    {
        if ( m_actions[ i ].name.IsNULLOrEmpty() )
        {
            problem = "an action has no name";
            return false;
        }
        for ( size_t j=i+1; j<m_actions.size(); ++j )
            if ( m_actions[ j ].name == m_actions[ i ].name )
            {
                problem = "the action name \"" + m_actions[ i ].name + "\" is used more than once";
                return false;
            }
    }

    for ( size_t i=0; i<m_contexts.size(); ++i )
    {
        const CInputMappingContext& context = m_contexts[ i ];
        if ( context.name.IsNULLOrEmpty() )
        {
            problem = "a context has no name";
            return false;
        }
        for ( size_t j=i+1; j<m_contexts.size(); ++j )
            if ( m_contexts[ j ].name == context.name )
            {
                problem = "the context name \"" + context.name + "\" is used more than once";
                return false;
            }
        for ( size_t m=0; m<context.mappings.size(); ++m )
        {
            if ( !context.mappings[ m ].control.IsValid() )
            {
                problem = "context \"" + context.name + "\": a mapping of action \"" + context.mappings[ m ].actionName + "\" has no valid control path";
                return false;
            }
            if ( GUCEF_NULL == FindAction( context.mappings[ m ].actionName ) )
            {
                problem = "context \"" + context.name + "\": the mapping of control \"" + context.mappings[ m ].control.GetPath() + "\" names the action \"" + context.mappings[ m ].actionName + "\" which is not defined";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode* document = &config;
    if ( GUCEF_NULL == config.FindChild( "actions" ) && GUCEF_NULL == config.FindChild( "contexts" ) && !config.IsAttribute( "format" ) &&
         1 == config.GetNrOfDirectChildNodes() )
    {
        document = config.GetFirstChild();
    }

    const CString format = CInputConfigSupport::ReadString( *document, "format", FormatName );
    if ( format != FormatName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: the document has the format \"" << format << "\" instead of \"" << FormatName << "\"" );
        return false;
    }
    const UInt32 version = CInputConfigSupport::ReadUInt32( *document, "version", FormatVersion );
    if ( version > FormatVersion )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: the document has version " << version << ", this reader knows version " << FormatVersion << ", members it does not know are ignored" );
    }

    CInputBindingSet parsed;
    const CORE::CDataNode* actionsNode = document->FindChild( "actions" );
    if ( GUCEF_NULL != actionsNode )
    {
        for ( CORE::CDataNode::const_iterator i = actionsNode->ConstBegin(); i != actionsNode->ConstEnd(); ++i )
        {
            CInputActionDefinition action;
            if ( !action.Deserialize( *(*i) ) )
                return false;
            if ( GUCEF_NULL != parsed.FindAction( action.name ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: the action name \"" << action.name << "\" is used more than once" );
                return false;
            }
            parsed.m_actions.push_back( action );
        }
    }
    const CORE::CDataNode* contextsNode = document->FindChild( "contexts" );
    if ( GUCEF_NULL != contextsNode )
    {
        for ( CORE::CDataNode::const_iterator i = contextsNode->ConstBegin(); i != contextsNode->ConstEnd(); ++i )
        {
            CInputMappingContext context;
            if ( !context.Deserialize( *(*i) ) )
                return false;
            if ( GUCEF_NULL != parsed.FindContext( context.name ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: the context name \"" << context.name << "\" is used more than once" );
                return false;
            }
            parsed.m_contexts.push_back( context );
        }
    }

    m_actions = parsed.m_actions;
    m_contexts = parsed.m_contexts;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: Cannot write an invalid set: " << problem );
        return false;
    }

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) )
        return false;

    CORE::CDataNode* actionsNode = config.AddChild( "actions", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* contextsNode = config.AddChild( "contexts", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == actionsNode || GUCEF_NULL == contextsNode )
        return false;

    for ( size_t i=0; i<m_actions.size(); ++i )
    {
        CORE::CDataNode* node = actionsNode->AddChild( "action", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_actions[ i ].Serialize( *node ) )
            return false;
    }
    for ( size_t i=0; i<m_contexts.size(); ++i )
    {
        CORE::CDataNode* node = contextsNode->AddChild( "context", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_contexts[ i ].Serialize( *node ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::GetCodecForFileName( const CString& path, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    CString extension = CORE::ExtractFileExtention( path ).Lowercase();
    if ( !extension.IsNULLOrEmpty() && '.' == extension[ 0 ] )
        extension = extension.CutChars( 1, true );
    if ( extension.IsNULLOrEmpty() )
        return false;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( extension, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

CString
CInputBindingSet::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return name + FileExtension + '.' + codecName;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::LoadFromFile( const CString& path )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetCodecForFileName( path, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: no data store codec is registered for the extension of \"" << path << "\"" );
        return false;
    }

    CORE::CDataNode document;
    if ( !codec->BuildDataTree( &document, path ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: cannot read the document \"" << path << "\"" );
        return false;
    }
    return LoadConfig( document );
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !GetCodecForFileName( path, codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputBindingSet: no data store codec is registered for the extension of \"" << path << "\"" );
        return false;
    }

    CORE::CDataNode document;
    if ( !SaveConfig( document ) )
        return false;
    return codec->StoreDataTree( &document, path );
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingSet::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CInputBindingSet";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::operator==( const CInputBindingSet& other ) const
{GUCEF_TRACE;

    if ( m_actions.size() != other.m_actions.size() || m_contexts.size() != other.m_contexts.size() )
        return false;
    for ( size_t i=0; i<m_actions.size(); ++i )
        if ( m_actions[ i ] != other.m_actions[ i ] )
            return false;
    for ( size_t i=0; i<m_contexts.size(); ++i )
        if ( m_contexts[ i ] != other.m_contexts[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingSet::operator!=( const CInputBindingSet& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
