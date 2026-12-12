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

#include "gucefGUI_CGraphicsQualityOption.h"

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

CGraphicsQualityOption::CGraphicsQualityOption( void )
    : m_name()
    , m_label()
    , m_choices()
    , m_presetValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOption::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CGraphicsQualityOption::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOption::SetLabel( const CString& label )
{GUCEF_TRACE;

    m_label = label;
}

/*-------------------------------------------------------------------------*/

const CString&
CGraphicsQualityOption::GetLabel( void ) const
{GUCEF_TRACE;

    return m_label;
}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOption::SetChoices( const TStringVector& choices )
{GUCEF_TRACE;

    m_choices = choices;
}

/*-------------------------------------------------------------------------*/

const CGraphicsQualityOption::TStringVector&
CGraphicsQualityOption::GetChoices( void ) const
{GUCEF_TRACE;

    return m_choices;
}

/*-------------------------------------------------------------------------*/

void
CGraphicsQualityOption::SetPresetValues( const TStringVector& presetValues )
{GUCEF_TRACE;

    m_presetValues = presetValues;
}

/*-------------------------------------------------------------------------*/

const CGraphicsQualityOption::TStringVector&
CGraphicsQualityOption::GetPresetValues( void ) const
{GUCEF_TRACE;

    return m_presetValues;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
