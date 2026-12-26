/*
 *  gucefVECTORGFX: what a view of a board remembers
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

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#include "gucefVECTORGFX_CBoardViewState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The key of the application, or the id for an element that has none */
void
WriteIds( const CSceneDocument& document, const GUCEF::set< UInt64 >& ids, const char* name, CORE::CDataNode& node )
{
    CORE::CString::StringVector texts;
    for ( GUCEF::set< UInt64 >::const_iterator i = ids.begin(); i != ids.end(); ++i )
    {
        const CSceneElement* element = document.FindElement( *i );
        if ( GUCEF_NULL == element )
            continue;
        const CSceneValue* key = element->FindProperty( CSceneProperties::ApplicationKey );
        if ( GUCEF_NULL != key && !key->GetText().IsNULLOrEmpty() )
            texts.push_back( "key:" + key->GetText() );
        else
            texts.push_back( "id:" + CSceneId::ToText( *i ) );
    }
    node.SetValuesOfChildByName( name, texts );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** What is no longer there is left out */
void
ReadIds( const CSceneDocument& document, const CORE::CDataNode& node, const char* name, GUCEF::vector< UInt64 >& ids )
{
    CORE::CString::StringVector texts;
    node.GetValuesOfChildByName( name, texts );
    for ( size_t i=0; i<texts.size(); ++i )
    {
        const CSceneElement* element = GUCEF_NULL;
        UInt64 id = 0;
        if ( 0 == texts[ i ].HasSubstr( "key:" ) )
            element = document.FindElementByKey( texts[ i ].CutChars( 4, true ) );
        else
        if ( 0 == texts[ i ].HasSubstr( "id:" ) && CSceneId::FromText( texts[ i ].CutChars( 3, true ), id ) )
            element = document.FindElement( id );
        if ( GUCEF_NULL != element )
            ids.push_back( element->GetId() );
    }
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardViewState::CBoardViewState( void )
    : m_viewport()
    , m_selection()
    , m_folding()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardViewState::Serialize( const CSceneDocument& document, CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNode* view = node.AddChild( "viewport" );
    if ( GUCEF_NULL == view || !m_viewport.Serialize( *view ) )
        return false;
    WriteIds( document, m_selection.GetIds(), "selection", node );
    WriteIds( document, m_folding.GetFolded(), "folded", node );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardViewState::Deserialize( const CSceneDocument& document, const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* view = node.FindChild( "viewport" );
    if ( GUCEF_NULL == view || !m_viewport.Deserialize( *view ) )
        return false;
    GUCEF::vector< UInt64 > ids;
    ReadIds( document, node, "selection", ids );
    m_selection.Clear();
    for ( size_t i=0; i<ids.size(); ++i )
        m_selection.Add( ids[ i ] );
    ids.clear();
    ReadIds( document, node, "folded", ids );
    const GUCEF::set< UInt64 > before( m_folding.GetFolded() );
    for ( GUCEF::set< UInt64 >::const_iterator i = before.begin(); i != before.end(); ++i )
        m_folding.SetFolded( *i, false );
    for ( size_t i=0; i<ids.size(); ++i )
        m_folding.SetFolded( ids[ i ], true );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
