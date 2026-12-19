/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "dvcppstringutils.h"

#include "assetpluginUSD_CUsdTextToken.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdTextToken::CUsdTextToken( void )
    : m_type( TYPE_END )
    , m_text()
    , m_line( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUsdTextToken::Set( EType type, const CORE::CString& text, UInt32 line )
{GUCEF_TRACE;

    m_type = type;
    m_text = text;
    m_line = line;
}

/*-------------------------------------------------------------------------*/

CUsdTextToken::EType
CUsdTextToken::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdTextToken::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdTextToken::GetLine( void ) const
{GUCEF_TRACE;

    return m_line;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextToken::IsEnd( void ) const
{GUCEF_TRACE;

    return TYPE_END == m_type;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextToken::IsPunctuation( char character ) const
{GUCEF_TRACE;

    return TYPE_PUNCTUATION == m_type && m_text.ByteSize() > 1 && character == m_text.C_String()[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextToken::IsIdentifier( const char* text ) const
{GUCEF_TRACE;

    return TYPE_IDENTIFIER == m_type && m_text == text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdTextToken::Describe( void ) const
{GUCEF_TRACE;

    switch ( m_type )
    {
        case TYPE_END: return "the end of the file";
        case TYPE_IDENTIFIER: return "'" + m_text + "'";
        case TYPE_NUMBER: return "the number " + m_text;
        case TYPE_STRING: return "a string";
        case TYPE_ASSET: return "an asset reference";
        case TYPE_PATH: return "a scene path";
        default: return "'" + m_text + "'";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
