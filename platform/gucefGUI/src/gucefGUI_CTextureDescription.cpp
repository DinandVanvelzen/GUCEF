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

#include "gucefGUI_CTextureDescription.h"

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

CTextureDescription::CTextureDescription( void )
    : m_type( TEXTURETYPE_2D )
    , m_linear( true )
    , m_mipmaps( false )
    , m_repeat( false )
    , m_levels( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTextureDescription::SetType( TTextureType type )
{GUCEF_TRACE;

    m_type = type;
}

/*-------------------------------------------------------------------------*/

CTextureDescription::TTextureType
CTextureDescription::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CTextureDescription::SetLinear( bool linear )
{GUCEF_TRACE;

    m_linear = linear;
}

/*-------------------------------------------------------------------------*/

bool
CTextureDescription::GetLinear( void ) const
{GUCEF_TRACE;

    return m_linear;
}

/*-------------------------------------------------------------------------*/

void
CTextureDescription::SetMipmaps( bool mipmaps )
{GUCEF_TRACE;

    m_mipmaps = mipmaps;
}

/*-------------------------------------------------------------------------*/

bool
CTextureDescription::GetMipmaps( void ) const
{GUCEF_TRACE;

    return m_mipmaps;
}

/*-------------------------------------------------------------------------*/

void
CTextureDescription::SetRepeat( bool repeat )
{GUCEF_TRACE;

    m_repeat = repeat;
}

/*-------------------------------------------------------------------------*/

bool
CTextureDescription::GetRepeat( void ) const
{GUCEF_TRACE;

    return m_repeat;
}

/*-------------------------------------------------------------------------*/

void
CTextureDescription::SetLevels( UInt32 levels )
{GUCEF_TRACE;

    m_levels = levels;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextureDescription::GetLevels( void ) const
{GUCEF_TRACE;

    return m_levels;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
