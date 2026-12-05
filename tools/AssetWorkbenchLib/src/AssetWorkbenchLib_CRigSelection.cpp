/*
 *  AssetWorkbenchLib: the joints of a rig that are selected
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

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#include "AssetWorkbenchLib_CRigSelection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CRigSelection::SelectionChangedEvent = "GUCEF::ASSETWORKBENCH::CRigSelection::SelectionChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigSelection::RegisterEvents( void )
{GUCEF_TRACE;

    SelectionChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigSelection::CRigSelection( void )
    : CORE::CNotifier()
    , m_selected()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigSelection::~CRigSelection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigSelection::SetSelected( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    if ( names == m_selected )
        return;
    m_selected = names;
    NotifyObservers( SelectionChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::Select( const CORE::CString& jointName )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    if ( !jointName.IsNULLOrEmpty() )
        names.push_back( jointName );
    SetSelected( names );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::SelectAll( const CORE::CString::StringVector& jointNames )
{GUCEF_TRACE;

    // each name once, in the order given
    CORE::CString::StringVector names;
    for ( size_t i=0; i<jointNames.size(); ++i )
    {
        bool known = jointNames[ i ].IsNULLOrEmpty();
        for ( size_t j=0; j<names.size() && !known; ++j )
            known = names[ j ] == jointNames[ i ];
        if ( !known )
            names.push_back( jointNames[ i ] );
    }
    SetSelected( names );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::Add( const CORE::CString& jointName )
{GUCEF_TRACE;

    if ( jointName.IsNULLOrEmpty() )
        return;
    // an added joint that was selected already becomes the primary one
    CORE::CString::StringVector names;
    for ( size_t i=0; i<m_selected.size(); ++i )
        if ( m_selected[ i ] != jointName )
            names.push_back( m_selected[ i ] );
    names.push_back( jointName );
    SetSelected( names );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::Toggle( const CORE::CString& jointName )
{GUCEF_TRACE;

    if ( IsSelected( jointName ) )
        Remove( jointName );
    else
        Add( jointName );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::Remove( const CORE::CString& jointName )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    for ( size_t i=0; i<m_selected.size(); ++i )
        if ( m_selected[ i ] != jointName )
            names.push_back( m_selected[ i ] );
    SetSelected( names );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::Clear( void )
{GUCEF_TRACE;

    SetSelected( CORE::CString::StringVector() );
}

/*-------------------------------------------------------------------------*/

void
CRigSelection::Apply( const CORE::CString& jointName, ECombine combine )
{GUCEF_TRACE;

    switch ( combine )
    {
        case COMBINE_ADD:
        {
            Add( jointName );
            break;
        }
        case COMBINE_TOGGLE:
        {
            if ( !jointName.IsNULLOrEmpty() )
                Toggle( jointName );
            break;
        }
        default:
        {
            Select( jointName );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

CRigSelection::ECombine
CRigSelection::GetCombineForModifiers( UInt32 modifiers )
{GUCEF_TRACE;

    if ( 0 != ( modifiers & INPUT::KEYMOD_CTRL ) )
        return COMBINE_TOGGLE;
    if ( 0 != ( modifiers & INPUT::KEYMOD_SHIFT ) )
        return COMBINE_ADD;
    return COMBINE_REPLACE;
}

/*-------------------------------------------------------------------------*/

bool
CRigSelection::IsSelected( const CORE::CString& jointName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_selected.size(); ++i )
        if ( m_selected[ i ] == jointName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigSelection::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_selected.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CRigSelection::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_selected.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigSelection::GetSelected( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigSelection::GetPrimary( void ) const
{GUCEF_TRACE;

    return m_selected.empty() ? CORE::CString::Empty : m_selected[ m_selected.size() - 1 ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigSelection::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CRigSelection";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
