/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#include "gucefIMAGE_CSpriteSheetSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Moves back over the digits before 'end'; false when there are none */
bool
SkipDigitsBack( const char* text, UInt32& end )
{
    const UInt32 start = end;
    while ( end > 0 && text[ end - 1 ] >= '0' && text[ end - 1 ] <= '9' )
        --end;
    return end < start;
}

/** For "<base>_<width>x<height>.json" the base; false for another name */
bool
GetBaseOfSize( const CORE::CString& fileName, CORE::CString& base )
{
    const CORE::CString suffix = ".json";
    const UInt32 length = fileName.IsNULLOrEmpty() ? 0 : fileName.ByteSize() - 1;
    if ( length <= 5 )
        return false;
    const char* text = fileName.C_String();
    UInt32 end = length - 5;
    if ( CORE::CString( text + end, 5 ).Lowercase() != suffix )
        return false;
    if ( !SkipDigitsBack( text, end ) || 0 == end || 'x' != text[ end - 1 ] )
        return false;
    --end;
    if ( !SkipDigitsBack( text, end ) || end < 2 || '_' != text[ end - 1 ] )
        return false;
    base = CORE::CString( text, end - 1 );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteSheetSet::CSpriteSheetSet( void )
    : m_tiers()
    , m_animation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteSheetSet::~CSpriteSheetSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetSet::Load( const CORE::CString& path, CISpriteSheetSource& source, CORE::CString& reason )
{GUCEF_TRACE;

    CSpriteSheet named;
    if ( !named.Load( path, source, reason ) )
        return false;
    m_tiers.clear();
    if ( !AddTier( named, reason ) )
        return false;

    const CORE::CString folder = CSpriteSheet::GetFolderOfPath( path );
    const CORE::CString file = CSpriteSheet::GetFileNameOfPath( path );
    CORE::CString base, otherBase;
    if ( !GetBaseOfSize( file, base ) )
        return true;
    CORE::CString::StringVector names;
    source.GetFileNames( folder, names );
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( names[ i ] == file || !GetBaseOfSize( names[ i ], otherBase ) || otherBase != base )
            continue;
        CSpriteSheet other;
        CORE::CString problem;
        if ( !other.Load( folder + names[ i ], source, problem ) || !AddTier( other, problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SpriteSheetSet: a size of \"" << path << "\" is left out: " << problem );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheetSet::AddTier( const CSpriteSheet& sheet, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( 0 == sheet.GetPageCount() )
    {
        reason = "the sheet is empty";
        return false;
    }
    TSheetVector::iterator place = m_tiers.begin();
    if ( !m_tiers.empty() )
    {
        const CSpriteSheet& first = m_tiers.front();
        if ( !m_animation.IsSameCourse( sheet.GetAnimation() ) )
        {
            reason = "\"" + sheet.GetPath() + "\" is another animation than \"" + first.GetPath() + "\"";
            return false;
        }
        // the sides are whole pixels: every one of the four can be half a pixel off
        const Int64 difference = 2 * ( (Int64) sheet.GetWidth() * first.GetHeight() - (Int64) first.GetWidth() * sheet.GetHeight() );
        const Int64 tolerance = (Int64) sheet.GetWidth() + sheet.GetHeight() + first.GetWidth() + first.GetHeight();
        if ( difference > tolerance || -difference > tolerance )
        {
            reason = "\"" + sheet.GetPath() + "\" has other proportions than \"" + first.GetPath() + "\"";
            return false;
        }
        while ( place != m_tiers.end() && ( (*place).GetWidth() < sheet.GetWidth() || ( (*place).GetWidth() == sheet.GetWidth() && (*place).GetHeight() < sheet.GetHeight() ) ) )
            ++place;
        if ( place != m_tiers.end() && (*place).GetWidth() == sheet.GetWidth() && (*place).GetHeight() == sheet.GetHeight() )
        {
            reason = "\"" + sheet.GetPath() + "\" has the size of \"" + (*place).GetPath() + "\"";
            return false;
        }
    }
    else
    {
        m_animation = sheet.GetAnimation();
    }
    m_tiers.insert( place, sheet );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheetSet::GetTierCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_tiers.size();
}

/*-------------------------------------------------------------------------*/

const CSpriteSheet*
CSpriteSheetSet::GetTier( UInt32 tier ) const
{GUCEF_TRACE;

    return tier < (UInt32) m_tiers.size() ? &m_tiers[ tier ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheetSet::GetTierForSize( UInt32 width, UInt32 height ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_tiers.size(); ++i )
    {
        if ( m_tiers[ i ].GetWidth() >= width && m_tiers[ i ].GetHeight() >= height )
            return i;
    }
    return m_tiers.empty() ? 0 : (UInt32) m_tiers.size() - 1;
}

/*-------------------------------------------------------------------------*/

CSpriteAnimation&
CSpriteSheetSet::GetAnimation( void )
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

const CSpriteAnimation&
CSpriteSheetSet::GetAnimation( void ) const
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
