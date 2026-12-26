/*
 *  gucefVECTORGFX: the history of a scene document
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

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#include "gucefVECTORGFX_CSceneUndoStack.h"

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

typedef std::pair< UInt64, CORE::CString > TPropertyKey;
typedef GUCEF::map< TPropertyKey, CSceneValue > TPropertyValueMap;

/*-------------------------------------------------------------------------*/

/** Takes out what no longer applies, since another author changed or deleted it in the meantime */
void
KeepApplicable( const CSceneDocument& document, const CSceneOperation& inverse, GUCEF::set< UInt64 >& made, GUCEF::set< UInt64 >& gone, TPropertyValueMap& values, CSceneOperation& kept )
{
    switch ( inverse.GetType() )
    {
        case SCENEOPERATIONTYPE_CREATE:
        {
            CSceneOperation create = inverse;
            create.GetElements().clear();
            for ( size_t i=0; i<inverse.GetElements().size(); ++i )
            {
                const CSceneElement& element = inverse.GetElements()[ i ];
                const UInt64 id = element.GetId();
                if ( made.end() != made.find( id ) || ( gone.end() == gone.find( id ) && GUCEF_NULL != document.FindElement( id ) ) )
                    continue;
                CSceneElement again( element );
                const UInt64 parentId = element.GetParentId();
                if ( 0 != parentId && made.end() == made.find( parentId ) && ( GUCEF_NULL == document.FindElement( parentId ) || gone.end() != gone.find( parentId ) ) )
                    again.SetProperty( CSceneProperties::Parent, CSceneValue() );
                made.insert( id );
                gone.erase( id );
                create.GetElements().push_back( again );
            }
            if ( !create.GetElements().empty() )
            {
                create.SetElementId( create.GetElements()[ 0 ].GetId() );
                kept.GetOperations().push_back( create );
            }
            break;
        }
        case SCENEOPERATIONTYPE_SET:
        {
            const UInt64 id = inverse.GetElementId();
            if ( made.end() == made.find( id ) )
            {
                const CSceneElement* element = document.FindElement( id );
                if ( GUCEF_NULL == element || gone.end() != gone.find( id ) )
                    break;
                const TPropertyKey key( id, inverse.GetProperty() );
                TPropertyValueMap::iterator known = values.find( key );
                const CSceneValue* current = known != values.end() ? &(*known).second : element->FindProperty( inverse.GetProperty() );
                if ( ( GUCEF_NULL != current ? *current : CSceneValue() ) != inverse.GetPreviousValue() )
                    break;
                values[ key ] = inverse.GetValue();
            }
            if ( inverse.GetProperty() == CSceneProperties::Parent && !inverse.GetValue().GetText().IsNULLOrEmpty() )
            {
                // the old parent can be gone, or be below the element by now
                CSceneDocument trial;
                CSceneOperation applied;
                CORE::CString reason;
                trial.CopyFrom( document );
                CSceneOperation batch( kept );
                batch.GetOperations().push_back( inverse );
                if ( !trial.Apply( batch, applied, reason ) )
                    break;
            }
            kept.GetOperations().push_back( inverse );
            break;
        }
        case SCENEOPERATIONTYPE_DELETE:
        {
            if ( made.end() == made.find( inverse.GetElementId() ) &&
                 ( GUCEF_NULL == document.FindElement( inverse.GetElementId() ) || gone.end() != gone.find( inverse.GetElementId() ) ) )
                break;
            made.erase( inverse.GetElementId() );
            gone.insert( inverse.GetElementId() );
            GUCEF::vector< UInt64 > below;
            document.GetDescendants( inverse.GetElementId(), below );
            for ( size_t i=0; i<below.size(); ++i )
                if ( made.end() == made.find( below[ i ] ) )
                    gone.insert( below[ i ] );
            kept.GetOperations().push_back( inverse );
            break;
        }
        default:
        {
            for ( size_t i=0; i<inverse.GetOperations().size(); ++i )
                KeepApplicable( document, inverse.GetOperations()[ i ], made, gone, values, kept );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Takes the top of one stack back and puts what was done for it on the other one */
bool
Revert( CSceneDocument& document, TSceneOperationVector& from, TSceneOperationVector& to )
{
    while ( !from.empty() )
    {
        CSceneOperation inverse;
        const bool hasInverse = CSceneDocument::MakeInverse( from.back(), inverse );
        const CORE::CString label = from.back().GetLabel();
        from.pop_back();
        if ( !hasInverse )
            continue;
        GUCEF::set< UInt64 > made;
        GUCEF::set< UInt64 > gone;
        TPropertyValueMap values;
        CSceneOperation kept = CSceneOperation::MakeBatch( label );
        KeepApplicable( document, inverse, made, gone, values, kept );
        if ( kept.GetOperations().empty() )
            continue;
        CSceneOperation applied;
        CORE::CString reason;
        if ( !document.Apply( kept, applied, reason, true ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SceneUndoStack: A step cannot be taken back: " << reason );
            continue;
        }
        to.push_back( applied );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CSceneUndoStack::CSceneUndoStack( void )
    : m_undo()
    , m_redo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneUndoStack::~CSceneUndoStack()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneUndoStack::Record( const CSceneOperation& applied )
{GUCEF_TRACE;

    m_undo.push_back( applied );
    m_redo.clear();
    if ( m_undo.size() > MaxSteps )
        m_undo.erase( m_undo.begin() );
}

/*-------------------------------------------------------------------------*/

bool
CSceneUndoStack::Undo( CSceneDocument& document )
{GUCEF_TRACE;

    return Revert( document, m_undo, m_redo );
}

/*-------------------------------------------------------------------------*/

bool
CSceneUndoStack::Redo( CSceneDocument& document )
{GUCEF_TRACE;

    return Revert( document, m_redo, m_undo );
}

/*-------------------------------------------------------------------------*/

bool
CSceneUndoStack::CanUndo( void ) const
{GUCEF_TRACE;

    return !m_undo.empty();
}

/*-------------------------------------------------------------------------*/

bool
CSceneUndoStack::CanRedo( void ) const
{GUCEF_TRACE;

    return !m_redo.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneUndoStack::GetUndoLabel( void ) const
{GUCEF_TRACE;

    return m_undo.empty() ? CORE::CString() : m_undo.back().GetLabel();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneUndoStack::GetRedoLabel( void ) const
{GUCEF_TRACE;

    return m_redo.empty() ? CORE::CString() : m_redo.back().GetLabel();
}

/*-------------------------------------------------------------------------*/

void
CSceneUndoStack::Clear( void )
{GUCEF_TRACE;

    m_undo.clear();
    m_redo.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
