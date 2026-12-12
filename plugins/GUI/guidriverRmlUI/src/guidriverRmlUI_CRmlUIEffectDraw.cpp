/*
 *  guidriverRmlUI: GUI backend using RmlUi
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

#include "guidriverRmlUI_CRmlUIEffectDraw.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace guidriverRmlUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRmlUIEffectDraw::CRmlUIEffectDraw( void )
    : m_context( GUCEF_NULL )
    , m_effect(  )
    , m_parameters(  )
    , m_width( 0.0f )
    , m_height( 0.0f )
    , m_scale( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRmlUIEffectDraw::SetContext( GUI::CGUIContext* context )
{GUCEF_TRACE;

    m_context = context;
}

/*-------------------------------------------------------------------------*/

GUI::CGUIContext*
CRmlUIEffectDraw::GetContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIEffectDraw::SetEffect( const CORE::CString& effect )
{GUCEF_TRACE;

    m_effect = effect;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRmlUIEffectDraw::GetEffect( void ) const
{GUCEF_TRACE;

    return m_effect;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIEffectDraw::SetParameters( const GUI::CEffectParameters& parameters )
{GUCEF_TRACE;

    m_parameters = parameters;
}

/*-------------------------------------------------------------------------*/

const GUI::CEffectParameters&
CRmlUIEffectDraw::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIEffectDraw::SetWidth( Float32 width )
{GUCEF_TRACE;

    m_width = width;
}

/*-------------------------------------------------------------------------*/

Float32
CRmlUIEffectDraw::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIEffectDraw::SetHeight( Float32 height )
{GUCEF_TRACE;

    m_height = height;
}

/*-------------------------------------------------------------------------*/

Float32
CRmlUIEffectDraw::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIEffectDraw::SetScale( Float32 scale )
{GUCEF_TRACE;

    m_scale = scale;
}

/*-------------------------------------------------------------------------*/

Float32
CRmlUIEffectDraw::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace guidriverRmlUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
