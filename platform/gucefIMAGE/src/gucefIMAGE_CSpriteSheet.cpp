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

#include <math.h>

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#include "gucefIMAGE_CSpriteSheet.h"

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

/** A whole number from 'smallest' to 'largest'; false with the reason, also for a text and for a number with a fraction */
bool
ReadUInt( const CORE::CDataNode& node, const char* name, UInt32 smallest, UInt32 largest, UInt32& value, CORE::CString& reason )
{
    const CORE::CVariant& stored = node.GetAttributeValueOrChildValueByName( name );
    if ( stored.IsInteger() || stored.IsFloat() )
    {
        // a Float64 has every whole number an UInt32 has, and the comparison is false for what is not a number
        const Float64 number = stored.IsFloat() ? stored.AsFloat64( -1.0 ) : (Float64) stored.AsInt64( -1 );
        if ( number >= (Float64) smallest && number <= (Float64) largest && number == floor( number ) )
        {
            value = (UInt32) number;
            return true;
        }
    }
    reason = CORE::CString( "\"" ) + name + "\" is \"" + stored.AsString( CORE::CString::Empty ) + "\", not a whole number from " + CORE::UInt32ToString( smallest ) + " to " + CORE::UInt32ToString( largest );
    return false;
}

/** A place in pixels, which can lie outside of the picture; false for what is no number and for one no picture can have */
bool
ReadPlace( const CORE::CDataNode& node, const char* name, Float32& value, CORE::CString& reason )
{
    const CORE::CVariant& stored = node.GetAttributeValueOrChildValueByName( name );
    const Float64 limit = 64.0 * CSpriteSheet::MAX_SIDE;
    const Float64 number = stored.IsInteger() ? (Float64) stored.AsInt64( 0 ) : stored.AsFloat64( 0.0 );
    if ( !( stored.IsInteger() || stored.IsFloat() ) || !( number >= -limit && number <= limit ) )
    {
        reason = CORE::CString( "the \"" ) + name + "\" of the pivot is \"" + stored.AsString( CORE::CString::Empty ) + "\", which is no place";
        return false;
    }
    value = (Float32) number;
    return true;
}

/** The pivot of a node, when it has one */
bool
ReadPivot( const CORE::CDataNode& node, bool& hasPivot, Float32& x, Float32& y, CORE::CString& reason )
{
    const CORE::CDataNode* pivot = node.FindChild( "pivot" );
    hasPivot = GUCEF_NULL != pivot;
    return !hasPivot || ( ReadPlace( *pivot, "x", x, reason ) && ReadPlace( *pivot, "y", y, reason ) );
}

/** A name of a file beside the sidecar: not empty, no path */
bool
IsPlainFileName( const CORE::CString& name )
{
    return !name.IsNULLOrEmpty() && name != "." && name != ".." && name.HasChar( '/' ) < 0 && name.HasChar( '\\' ) < 0 && name.HasChar( ':' ) < 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpriteSheet::CSpriteSheet( void )
    : m_path()
    , m_animation()
    , m_width( 0 )
    , m_height( 0 )
    , m_hasPivot( false )
    , m_pivotX( 0.0f )
    , m_pivotY( 0.0f )
    , m_pages()
    , m_frames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteSheet::CSpriteSheet( const CSpriteSheet& src )
    : m_path( src.m_path )
    , m_animation( src.m_animation )
    , m_width( src.m_width )
    , m_height( src.m_height )
    , m_hasPivot( src.m_hasPivot )
    , m_pivotX( src.m_pivotX )
    , m_pivotY( src.m_pivotY )
    , m_pages( src.m_pages )
    , m_frames( src.m_frames )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteSheet::~CSpriteSheet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpriteSheet&
CSpriteSheet::operator=( const CSpriteSheet& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_path = src.m_path;
        m_animation = src.m_animation;
        m_width = src.m_width;
        m_height = src.m_height;
        m_hasPivot = src.m_hasPivot;
        m_pivotX = src.m_pivotX;
        m_pivotY = src.m_pivotY;
        m_pages = src.m_pages;
        m_frames = src.m_frames;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheet::Load( const CORE::CString& path, CISpriteSheetSource& source, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !source.GetFile( path, bytes ) || 0 == bytes.GetDataSize() )
    {
        reason = "there is no file \"" + path + "\"";
        return false;
    }
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
    {
        reason = "there is no codec for JSON to read \"" + path + "\" with";
        return false;
    }
    CORE::CDataNode sidecar;
    CORE::CDynamicBufferAccess access( &bytes, false );
    if ( !codec->BuildDataTree( &sidecar, &access ) )
    {
        reason = "\"" + path + "\" is not JSON";
        return false;
    }
    return Load( sidecar, path, source, reason );
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheet::Load( const CORE::CDataNode& sidecar, const CORE::CString& path, CISpriteSheetSource& source, CORE::CString& reason )
{GUCEF_TRACE;

    CSpriteSheet loaded;
    loaded.m_path = path;

    CORE::CString problem;
    UInt32 version = 0;
    if ( !sidecar.GetAttributeValueOrChildValueByName( "photobooth" ).IsNumber() )
        problem = "it is not a sidecar of the photobooth";
    else
    if ( ReadUInt( sidecar, "photobooth", 1, GUCEF_UINT32MAX, version, problem ) && version > (UInt32) SIDECAR_VERSION )
        problem = "it has version " + CORE::UInt32ToString( version ) + ", which is newer than the " + CORE::UInt32ToString( SIDECAR_VERSION ) + " that is understood";

    const CORE::CDataNode* image = sidecar.FindChild( "image" );
    if ( problem.IsNULLOrEmpty() && GUCEF_NULL == image )
        problem = "it does not say how large a frame is (\"image\")";
    if ( problem.IsNULLOrEmpty() && ReadUInt( *image, "width", 1, MAX_SIDE, loaded.m_width, problem ) && ReadUInt( *image, "height", 1, MAX_SIDE, loaded.m_height, problem ) )
    {
        const CORE::CString alphaMode = image->GetAttributeValueOrChildValueByName( "alphaMode" ).AsString( "straight", true );
        if ( alphaMode != "straight" && alphaMode != "opaque" )
            problem = "its alpha is \"" + alphaMode + "\", not straight or opaque";
    }
    if ( !problem.IsNULLOrEmpty() || !ReadPivot( sidecar, loaded.m_hasPivot, loaded.m_pivotX, loaded.m_pivotY, problem ) ||
         !loaded.ReadPages( sidecar, source, problem ) || !loaded.ReadFrames( sidecar, problem ) )
    {
        reason = "the sprite sheet \"" + path + "\" is refused: " + problem;
        return false;
    }
    reason.Clear();
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheet::ReadPages( const CORE::CDataNode& sidecar, CISpriteSheetSource& source, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNode* list = sidecar.FindChild( "sheets" );
    const UInt32 count = GUCEF_NULL == list ? 0 : list->GetNrOfDirectChildNodes();
    if ( 0 == count || count > (UInt32) CSpriteAnimation::MAX_PICTURES )
    {
        reason = 0 == count ? CORE::CString( GUCEF_NULL != sidecar.FindChild( "clips" ) ? "it has no sheets, only a clip per direction" : "it has no sheets" ) : "it has " + CORE::UInt32ToString( count ) + " sheets, more than there can be frames";
        return false;
    }
    const CORE::CString folder = GetFolderOfPath( m_path );
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        const CORE::CDataNode& entry = *(*i);
        const CORE::CString what = "sheet " + CORE::UInt32ToString( (UInt32) m_pages.size() ) + ": ";
        const CORE::CString file = entry.GetAttributeValueOrChildValueByName( "file" ).AsString( CORE::CString::Empty, true );
        SPage page;
        if ( !IsPlainFileName( file ) )
        {
            reason = what + "\"" + file + "\" is not the name of a file beside the sidecar";
            return false;
        }
        if ( !ReadUInt( entry, "width", 1, MAX_SIDE, page.width, reason ) || !ReadUInt( entry, "height", 1, MAX_SIDE, page.height, reason ) )
        {
            reason = what + reason;
            return false;
        }
        page.path = folder + file;
        if ( !source.HasFile( page.path ) )
        {
            reason = what + "the file \"" + page.path + "\" is missing";
            return false;
        }
        m_pages.push_back( page );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheet::ReadFrames( const CORE::CDataNode& sidecar, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNode* animation = sidecar.FindChild( "animation" );
    const CORE::CDataNode* list = sidecar.FindChild( "frames" );
    if ( GUCEF_NULL == animation || GUCEF_NULL == list )
    {
        reason = "it is a still: it has no \"animation\" with \"frames\"";
        return false;
    }
    UInt32 frames = 0, directions = 0, total = 0;
    const CORE::CVariant& loop = animation->GetAttributeValueOrChildValueByName( "loop" );
    if ( !ReadUInt( *animation, "frames", 1, CSpriteAnimation::MAX_FRAMES, frames, reason ) ||
         !ReadUInt( *animation, "directions", 1, CSpriteAnimation::MAX_DIRECTIONS, directions, reason ) ||
         !ReadUInt( *animation, "durationMs", 1, GUCEF_UINT32MAX, total, reason ) )
        return false;
    if ( !loop.IsBoolean() )
    {
        reason = "it does not say whether the animation loops";
        return false;
    }
    const UInt32 pictures = frames * directions;
    if ( pictures > (UInt32) CSpriteAnimation::MAX_PICTURES || list->GetNrOfDirectChildNodes() != pictures )
    {
        reason = "it lists " + CORE::UInt32ToString( list->GetNrOfDirectChildNodes() ) + " frames where " + CORE::UInt32ToString( frames ) + " frames in " + CORE::UInt32ToString( directions ) +
                 " directions are " + CORE::UInt32ToString( pictures ) + ", of at most " + CORE::UInt32ToString( CSpriteAnimation::MAX_PICTURES );
        return false;
    }

    // a duration of 0 marks a frame that was not read, in any direction
    CSpriteAnimation::TUInt32Vector durations( frames, 0 );
    GUCEF::vector< bool > seen( pictures, false );
    m_frames.resize( pictures );
    UInt32 index = 0;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i, ++index )
    {
        const CORE::CDataNode& entry = *(*i);
        const CORE::CString what = "entry " + CORE::UInt32ToString( index ) + " of the frames: ";
        SFrame read;
        UInt32 direction = 0, frame = 0, duration = 0, sourceWidth = 0, sourceHeight = 0;
        bool hasPivot = false;
        if ( !ReadUInt( entry, "direction", 0, directions - 1, direction, reason ) ||
             !ReadUInt( entry, "frame", 0, frames - 1, frame, reason ) ||
             !ReadUInt( entry, "durationMs", 1, CSpriteAnimation::MAX_FRAME_DURATION_MS, duration, reason ) ||
             !ReadUInt( entry, "sheet", 0, (UInt32) m_pages.size() - 1, read.page, reason ) ||
             !ReadUInt( entry, "sourceWidth", m_width, m_width, sourceWidth, reason ) ||
             !ReadUInt( entry, "sourceHeight", m_height, m_height, sourceHeight, reason ) ||
             !ReadUInt( entry, "width", 1, m_width, read.width, reason ) ||
             !ReadUInt( entry, "height", 1, m_height, read.height, reason ) ||
             !ReadUInt( entry, "trimX", 0, m_width - read.width, read.trimX, reason ) ||
             !ReadUInt( entry, "trimY", 0, m_height - read.height, read.trimY, reason ) ||
             !ReadPivot( entry, hasPivot, read.pivotX, read.pivotY, reason ) )
        {
            reason = what + reason;
            return false;
        }
        const SPage& page = m_pages[ read.page ];
        if ( read.width > page.width || read.height > page.height )
        {
            reason = what + "it is larger than its sheet";
            return false;
        }
        if ( !ReadUInt( entry, "x", 0, page.width - read.width, read.x, reason ) || !ReadUInt( entry, "y", 0, page.height - read.height, read.y, reason ) )
        {
            reason = what + reason;
            return false;
        }
        if ( hasPivot != m_hasPivot )
        {
            reason = what + ( hasPivot ? "it has a pivot and the sheet has none" : "it has no pivot and the sheet has one" );
            return false;
        }
        if ( GetFolderOfPath( m_path ) + entry.GetAttributeValueOrChildValueByName( "file" ).AsString( CORE::CString::Empty, true ) != page.path )
        {
            reason = what + "its file is not that of its sheet";
            return false;
        }
        const UInt32 place = direction * frames + frame;
        if ( seen[ place ] )
        {
            reason = what + "frame " + CORE::UInt32ToString( frame ) + " of direction " + CORE::UInt32ToString( direction ) + " is there twice";
            return false;
        }
        if ( 0 != durations[ frame ] && durations[ frame ] != duration )
        {
            reason = what + "frame " + CORE::UInt32ToString( frame ) + " does not last as long in every direction";
            return false;
        }
        seen[ place ] = true;
        durations[ frame ] = duration;
        m_frames[ place ] = read;
    }
    // as many entries as pictures and none of them twice: all are there
    if ( !m_animation.Set( animation->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true ), durations, directions, loop.AsBool( false, true ), reason ) )
        return false;
    if ( m_animation.GetTotalDurationInMs() != total )
    {
        reason = "its frames last " + CORE::UInt32ToString( m_animation.GetTotalDurationInMs() ) + " ms together, not the " + CORE::UInt32ToString( total ) + " it says";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSpriteSheet::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

const CSpriteAnimation&
CSpriteSheet::GetAnimation( void ) const
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheet::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheet::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteSheet::GetPivot( Float32& x, Float32& y ) const
{GUCEF_TRACE;

    x = m_pivotX;
    y = m_pivotY;
    return m_hasPivot;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpriteSheet::GetPageCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_pages.size();
}

/*-------------------------------------------------------------------------*/

const CSpriteSheet::SPage*
CSpriteSheet::GetPage( UInt32 page ) const
{GUCEF_TRACE;

    return page < (UInt32) m_pages.size() ? &m_pages[ page ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt64
CSpriteSheet::GetPageSizeInBytes( UInt32 page ) const
{GUCEF_TRACE;

    return page < (UInt32) m_pages.size() ? (UInt64) m_pages[ page ].width * m_pages[ page ].height * 4 : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CSpriteSheet::GetSizeInBytes( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( UInt32 i=0; i<(UInt32) m_pages.size(); ++i )
        total += GetPageSizeInBytes( i );
    return total;
}

/*-------------------------------------------------------------------------*/

const CSpriteSheet::SFrame*
CSpriteSheet::GetFrame( UInt32 direction, UInt32 frame ) const
{GUCEF_TRACE;

    const UInt32 frames = m_animation.GetFrameCount();
    if ( frame >= frames || direction >= m_animation.GetDirectionCount() )
        return GUCEF_NULL;
    return &m_frames[ direction * frames + frame ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSpriteSheet::GetFolderOfPath( const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return CORE::CString();
    const char* text = path.C_String();
    UInt32 length = path.ByteSize() - 1;
    while ( length > 0 && '/' != text[ length - 1 ] )
        --length;
    return 0 == length ? CORE::CString() : CORE::CString( text, length );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSpriteSheet::GetFileNameOfPath( const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return CORE::CString();
    const char* text = path.C_String();
    const UInt32 end = path.ByteSize() - 1;
    UInt32 start = end;
    while ( start > 0 && '/' != text[ start - 1 ] )
        --start;
    return start == end ? CORE::CString() : CORE::CString( text + start, end - start );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
