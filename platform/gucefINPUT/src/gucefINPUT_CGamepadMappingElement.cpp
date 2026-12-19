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

#include "gucefINPUT_CGamepadMappingElement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGamepadMappingElement::CGamepadMappingElement( void )
    : m_targetKind( TARGETKIND_BUTTON )
    , m_targetIndex( 0 )
    , m_targetRange( RANGE_FULL )
    , m_sourceKind( SOURCEKIND_BUTTON )
    , m_sourceIndex( 0 )
    , m_sourceRange( RANGE_FULL )
    , m_sourceInverted( false )
    , m_hatMask( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGamepadMappingElement::SetTarget( ETargetKind kind, UInt32 index, ERange range )
{GUCEF_TRACE;

    m_targetKind = kind;
    m_targetIndex = index;
    m_targetRange = range;
}

/*-------------------------------------------------------------------------*/

void
CGamepadMappingElement::SetSource( ESourceKind kind, UInt32 index, ERange range, bool inverted, UInt32 hatMask )
{GUCEF_TRACE;

    m_sourceKind = kind;
    m_sourceIndex = index;
    m_sourceRange = range;
    m_sourceInverted = inverted;
    m_hatMask = hatMask;
}

/*-------------------------------------------------------------------------*/

CGamepadMappingElement::ETargetKind CGamepadMappingElement::GetTargetKind( void ) const {GUCEF_TRACE; return m_targetKind; }
UInt32 CGamepadMappingElement::GetTargetIndex( void ) const {GUCEF_TRACE; return m_targetIndex; }
CGamepadMappingElement::ERange CGamepadMappingElement::GetTargetRange( void ) const {GUCEF_TRACE; return m_targetRange; }
CGamepadMappingElement::ESourceKind CGamepadMappingElement::GetSourceKind( void ) const {GUCEF_TRACE; return m_sourceKind; }
UInt32 CGamepadMappingElement::GetSourceIndex( void ) const {GUCEF_TRACE; return m_sourceIndex; }
CGamepadMappingElement::ERange CGamepadMappingElement::GetSourceRange( void ) const {GUCEF_TRACE; return m_sourceRange; }
bool CGamepadMappingElement::IsSourceInverted( void ) const {GUCEF_TRACE; return m_sourceInverted; }
UInt32 CGamepadMappingElement::GetHatMask( void ) const {GUCEF_TRACE; return m_hatMask; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
