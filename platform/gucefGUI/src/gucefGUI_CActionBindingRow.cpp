/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CActionBindingRow.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CActionBindingRow::SlotCount;

/*-------------------------------------------------------------------------*/

CActionBindingRow::CActionBindingRow( void )
    : m_contextName()
    , m_mappableName()
    , m_actionName()
    , m_displayName()
    , m_remappable( true )
    , m_consequential( false )
    , m_required( false )
    , m_changed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetContextName( const CString& contextName )
{GUCEF_TRACE;

    m_contextName = contextName;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionBindingRow::GetContextName( void ) const
{GUCEF_TRACE;

    return m_contextName;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetMappableName( const CString& mappableName )
{GUCEF_TRACE;

    m_mappableName = mappableName;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionBindingRow::GetMappableName( void ) const
{GUCEF_TRACE;

    return m_mappableName;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetActionName( const CString& actionName )
{GUCEF_TRACE;

    m_actionName = actionName;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionBindingRow::GetActionName( void ) const
{GUCEF_TRACE;

    return m_actionName;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetDisplayName( const CString& displayName )
{GUCEF_TRACE;

    m_displayName = displayName;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionBindingRow::GetDisplayName( void ) const
{GUCEF_TRACE;

    return m_displayName;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetControl( UInt32 slot, const INPUT::CInputControlPath& control )
{GUCEF_TRACE;

    if ( slot < SlotCount )
        m_controls[ slot ] = control;
}

/*-------------------------------------------------------------------------*/

const INPUT::CInputControlPath&
CActionBindingRow::GetControl( UInt32 slot ) const
{GUCEF_TRACE;

    return m_controls[ slot < SlotCount ? slot : 0 ];
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetConflictText( UInt32 slot, const CString& text )
{GUCEF_TRACE;

    if ( slot < SlotCount )
        m_conflictTexts[ slot ] = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionBindingRow::GetConflictText( UInt32 slot ) const
{GUCEF_TRACE;

    return m_conflictTexts[ slot < SlotCount ? slot : 0 ];
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetChordText( UInt32 slot, const CString& text )
{GUCEF_TRACE;

    if ( slot < SlotCount )
        m_chordTexts[ slot ] = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CActionBindingRow::GetChordText( UInt32 slot ) const
{GUCEF_TRACE;

    return m_chordTexts[ slot < SlotCount ? slot : 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CActionBindingRow::HasConflict( void ) const
{GUCEF_TRACE;

    for ( UInt32 s=0; s<SlotCount; ++s )
        if ( !m_conflictTexts[ s ].IsNULLOrEmpty() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetRemappable( bool remappable )
{GUCEF_TRACE;

    m_remappable = remappable;
}

/*-------------------------------------------------------------------------*/

bool
CActionBindingRow::IsRemappable( void ) const
{GUCEF_TRACE;

    return m_remappable;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetConsequential( bool consequential )
{GUCEF_TRACE;

    m_consequential = consequential;
}

/*-------------------------------------------------------------------------*/

bool
CActionBindingRow::IsConsequential( void ) const
{GUCEF_TRACE;

    return m_consequential;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetRequired( bool required )
{GUCEF_TRACE;

    m_required = required;
}

/*-------------------------------------------------------------------------*/

bool
CActionBindingRow::IsRequired( void ) const
{GUCEF_TRACE;

    return m_required;
}

/*-------------------------------------------------------------------------*/

void
CActionBindingRow::SetChanged( bool changed )
{GUCEF_TRACE;

    m_changed = changed;
}

/*-------------------------------------------------------------------------*/

bool
CActionBindingRow::IsChanged( void ) const
{GUCEF_TRACE;

    return m_changed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
