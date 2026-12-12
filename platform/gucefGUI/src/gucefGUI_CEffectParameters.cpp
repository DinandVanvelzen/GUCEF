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

#include "gucefGUI_CEffectParameters.h"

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

CEffectParameters::CEffectParameters( void )
    : m_textures()
    , m_values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectParameters::TTextureAliasVector&
CEffectParameters::GetTextures( void )
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

const CEffectParameters::TTextureAliasVector&
CEffectParameters::GetTextures( void ) const
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

CEffectParameters::TValueVector&
CEffectParameters::GetValues( void )
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

const CEffectParameters::TValueVector&
CEffectParameters::GetValues( void ) const
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

bool
CEffectParameters::operator==( const CEffectParameters& other ) const
{GUCEF_TRACE;

    return m_textures == other.m_textures && m_values == other.m_values;
}

/*-------------------------------------------------------------------------*/

bool
CEffectParameters::operator!=( const CEffectParameters& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
