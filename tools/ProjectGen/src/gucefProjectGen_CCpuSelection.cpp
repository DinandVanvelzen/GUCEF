/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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

#include "gucefProjectGen_CCpuSelection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CCpuSelection::Arm = "arm";
const CORE::CString CCpuSelection::Arm64 = "arm64";
const CORE::CString CCpuSelection::X86 = "x86";
const CORE::CString CCpuSelection::Amd64 = "amd64";
const CORE::CString CCpuSelection::ATmega328P = "atmega328p";
const CORE::CString CCpuSelection::ATmega2560 = "atmega2560";
const CORE::CString CCpuSelection::ATmega4809 = "atmega4809";
const CORE::CString CCpuSelection::Wasm = "wasm";
const CORE::CString CCpuSelection::Mips = "mips";
const CORE::CString CCpuSelection::Mips64 = "mips64";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CCpuSelection::IsKnownCpuName( const CORE::CString& cpuName )
{GUCEF_TRACE;

    return cpuName == Arm        ||
           cpuName == Arm64      ||
           cpuName == X86        ||
           cpuName == Amd64      ||
           cpuName == ATmega328P ||
           cpuName == ATmega2560 ||
           cpuName == ATmega4809 ||
           cpuName == Wasm       ||
           cpuName == Mips       ||
           cpuName == Mips64;
}

/*-------------------------------------------------------------------------*/

CCpuSelection::CCpuSelection( void )
    : m_listedCpuNames()
    , m_allExceptListed( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCpuSelection::CCpuSelection( const CCpuSelection& src )
    : m_listedCpuNames( src.m_listedCpuNames )
    , m_allExceptListed( src.m_allExceptListed )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCpuSelection::~CCpuSelection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCpuSelection&
CCpuSelection::operator=( const CCpuSelection& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_listedCpuNames = src.m_listedCpuNames;
        m_allExceptListed = src.m_allExceptListed;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::operator==( const CCpuSelection& other ) const
{GUCEF_TRACE;

    return m_allExceptListed == other.m_allExceptListed && m_listedCpuNames == other.m_listedCpuNames;
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::operator!=( const CCpuSelection& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::operator<( const CCpuSelection& other ) const
{GUCEF_TRACE;

    if ( m_allExceptListed != other.m_allExceptListed )
        return !m_allExceptListed;
    return m_listedCpuNames < other.m_listedCpuNames;
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::FromString( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString::StringSet listedCpuNames;
    bool hasListed = false;
    bool hasExcepted = false;

    CORE::CString::StringVector elements = text.Lowercase().ParseElements( ';', false );
    if ( elements.empty() || ( 1 == elements.size() && elements[ 0 ].Trim( true ).Trim( false ) == "all" ) )
    {
        m_listedCpuNames.clear();
        m_allExceptListed = true;
        return true;
    }
    if ( 1 == elements.size() && elements[ 0 ].Trim( true ).Trim( false ) == "none" )
    {
        m_listedCpuNames.clear();
        m_allExceptListed = false;
        return true;
    }

    CORE::CString::StringVector::const_iterator i = elements.begin();
    while ( i != elements.end() )
    {
        CORE::CString cpuName = (*i).Trim( true ).Trim( false );
        if ( 0 == cpuName.HasSubstr( "!", true ) )
        {
            hasExcepted = true;
            cpuName = cpuName.CutChars( 1, true ).Trim( true );
        }
        else
        {
            hasListed = true;
        }

        if ( !IsKnownCpuName( cpuName ) )
            return false;
        listedCpuNames.insert( cpuName );
        ++i;
    }
    if ( hasListed && hasExcepted )
        return false;

    m_listedCpuNames = listedCpuNames;
    m_allExceptListed = hasExcepted;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCpuSelection::ToString( void ) const
{GUCEF_TRACE;

    if ( m_listedCpuNames.empty() )
        return m_allExceptListed ? "all" : "none";

    CORE::CString text;
    CORE::CString::StringSet::const_iterator i = m_listedCpuNames.begin();
    while ( i != m_listedCpuNames.end() )
    {
        if ( !text.IsNULLOrEmpty() )
            text += ";";
        if ( m_allExceptListed )
            text += "!";
        text += (*i);
        ++i;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::IsEveryCpu( void ) const
{GUCEF_TRACE;

    return m_allExceptListed && m_listedCpuNames.empty();
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::IsNoCpu( void ) const
{GUCEF_TRACE;

    return !m_allExceptListed && m_listedCpuNames.empty();
}

/*-------------------------------------------------------------------------*/

bool
CCpuSelection::IsAllExceptListed( void ) const
{GUCEF_TRACE;

    return m_allExceptListed;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CCpuSelection::GetListedCpuNames( void ) const
{GUCEF_TRACE;

    return m_listedCpuNames;
}

/*-------------------------------------------------------------------------*/

void
CCpuSelection::Add( const CCpuSelection& other )
{GUCEF_TRACE;

    CORE::CString::StringSet listed;
    CORE::CString::StringSet::const_iterator i;

    if ( !m_allExceptListed && !other.m_allExceptListed )
    {
        listed = m_listedCpuNames;
        listed.insert( other.m_listedCpuNames.begin(), other.m_listedCpuNames.end() );
    }
    else
    {
        // What remains excepted is what neither selection has
        const CCpuSelection& excepting = m_allExceptListed ? *this : other;
        const CCpuSelection& second = m_allExceptListed ? other : *this;
        i = excepting.m_listedCpuNames.begin();
        while ( i != excepting.m_listedCpuNames.end() )
        {
            const bool isListedInSecond = second.m_listedCpuNames.find( (*i) ) != second.m_listedCpuNames.end();
            if ( isListedInSecond == second.m_allExceptListed )
                listed.insert( (*i) );
            ++i;
        }
    }

    m_allExceptListed = m_allExceptListed || other.m_allExceptListed;
    m_listedCpuNames = listed;
}

/*-------------------------------------------------------------------------*/

void
CCpuSelection::Remove( const CCpuSelection& other )
{GUCEF_TRACE;

    // Everything outside this selection, plus the other selection, is what is outside the result
    CCpuSelection outside( *this );
    outside.m_allExceptListed = !outside.m_allExceptListed;
    outside.Add( other );
    m_listedCpuNames = outside.m_listedCpuNames;
    m_allExceptListed = !outside.m_allExceptListed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
