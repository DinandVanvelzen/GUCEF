/*
 *  AssetWorkbenchLib: the names of the files of a photo of the photobooth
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "AssetWorkbenchLib_CPhotoFileNamer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPhotoFileNamer::MinNumberDigits;
const UInt32 CPhotoFileNamer::ReservedNumberDigits;
const UInt32 CPhotoFileNamer::LongestSuffixBytes;
const UInt32 CPhotoFileNamer::MaxRigNameBytes;
const UInt32 CPhotoFileNamer::LongestAnimationSuffixBytes;
const UInt32 CPhotoFileNamer::MaxAnimationNameBytes;

const CORE::CString CPhotoFileNamer::MainSuffix = ".png";
const CORE::CString CPhotoFileNamer::MaskSuffix = "_mask.png";
const CORE::CString CPhotoFileNamer::SidecarSuffix = ".json";
const CORE::CString CPhotoFileNamer::GupImgSuffix = ".gupimg";
const CORE::CString CPhotoFileNamer::DdsSuffix = ".dds";
const CORE::CString CPhotoFileNamer::Ktx2Suffix = ".ktx2";
const CORE::CString CPhotoFileNamer::ContactSuffix = "_contact.png";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline char
Lower( char c )
{
    return c >= 'A' && c <= 'Z' ? (char) ( c - 'A' + 'a' ) : c;
}

/** Whether 'text' starts with 'start', letters without case; 'text' moves past it then */
bool
Consume( const char*& text, const char* start )
{
    const char* t = text;
    while ( '\0' != *start )
    {
        if ( Lower( *t ) != Lower( *start ) )
            return false;
        ++t;
        ++start;
    }
    text = t;
    return true;
}

UInt32
ConsumeDigits( const char*& text, UInt64& value )
{
    UInt32 digits = 0;
    value = 0;
    while ( *text >= '0' && *text <= '9' )
    {
        value = value * 10 + (UInt64) ( *text - '0' );
        ++text;
        ++digits;
    }
    return digits;
}

/** The suffix of a file of an animated photo: its size and what it holds */
bool
IsAnimationSuffix( const char* rest )
{
    const char* t = rest;
    UInt64 value = 0;
    if ( !Consume( t, "_" ) || 0 == ConsumeDigits( t, value ) || !Consume( t, "x" ) || 0 == ConsumeDigits( t, value ) )
        return false;
    if ( Consume( t, "_d" ) )
        return ConsumeDigits( t, value ) > 0 && Consume( t, ".gupimg" ) && '\0' == *t;
    if ( Consume( t, "_sheet" ) )
        return ConsumeDigits( t, value ) > 0 && Consume( t, ".png" ) && '\0' == *t;
    return ( Consume( t, "_contact.png" ) || Consume( t, ".json" ) ) && '\0' == *t;
}

bool
IsShotSuffix( const char* rest )
{
    if ( IsAnimationSuffix( rest ) )
        return true;
    const char* const suffixes[] = { ".png", "_mask.png", ".mips.json", ".json", ".gupimg", ".dds", ".ktx2" };
    for ( UInt32 i=0; i<sizeof( suffixes ) / sizeof( suffixes[ 0 ] ); ++i )
    {
        const char* t = rest;
        if ( Consume( t, suffixes[ i ] ) && '\0' == *t )
            return true;
    }
    const char* t = rest;
    UInt64 level = 0;
    return Consume( t, "_mip" ) && ConsumeDigits( t, level ) > 0 && Consume( t, ".png" ) && '\0' == *t;
}

/** The first 'bytes' bytes of a sanitised (ASCII) name, without a '_' at the end; "_" when nothing else stays */
CORE::CString
Shorten( const CORE::CString& name, UInt32 bytes )
{
    if ( name.ByteSize() <= bytes + 1 )
        return name;
    CORE::CString shorter( name.C_String(), bytes );
    while ( shorter.ByteSize() > 2 && '_' == shorter.C_String()[ shorter.ByteSize()-2 ] )
        shorter = shorter.CutChars( 1, false );
    return shorter;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::Sanitise( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString result;
    if ( text.IsNULLOrEmpty() )
        return result;
    const char* bytes = text.C_String();
    const UInt32 count = text.ByteSize() - 1;
    bool underscore = false;
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt8 byte = (UInt8) bytes[ i ];
        if ( CORE::CUtf8String::IsContinuationByte( (char) byte ) )
            continue;   // a continuation byte: its code point is replaced by the first byte
        const bool keep = ( byte >= 'A' && byte <= 'Z' ) || ( byte >= 'a' && byte <= 'z' ) || ( byte >= '0' && byte <= '9' ) || '-' == byte;
        if ( keep )
            result += (char) byte;
        else
        if ( !underscore )
            result += '_';
        underscore = !keep;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::GetModelStem( const CORE::CString& modelPath )
{GUCEF_TRACE;

    if ( modelPath.IsNULLOrEmpty() )
        return CORE::CString();
    const char* path = modelPath.C_String();
    UInt32 end = modelPath.ByteSize() - 1;
    UInt32 start = end;
    while ( start > 0 && '/' != path[ start-1 ] && '\\' != path[ start-1 ] )
        --start;
    for ( UInt32 i=end; i>start+1; --i )
    {
        if ( '.' == path[ i-1 ] )
        {
            end = i-1;
            break;
        }
    }
    return CORE::CString( path + start, end - start );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::MakePrefix( const CORE::CString& modelPath, const CORE::CString& rigName )
{GUCEF_TRACE;

    CORE::CString model = Sanitise( GetModelStem( modelPath ) );
    if ( model.IsNULLOrEmpty() )
        model = "model";
    CORE::CString rig = Sanitise( rigName );
    if ( rig.IsNULLOrEmpty() )
        rig = "rig";
    rig = Shorten( rig, MaxRigNameBytes );

    // two separators, the number and the longest suffix come on top of the names
    const UInt32 room = CAssetCapture::MaxSheetFileNameBytes - LongestSuffixBytes - ReservedNumberDigits - 2;
    model = Shorten( model, room - ( rig.ByteSize() - 1 ) );

    CORE::CString prefix = model;
    prefix += "_";
    prefix += rig;
    prefix += "_";
    return prefix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::MakeAnimationPrefix( const CORE::CString& modelPath, const CORE::CString& rigName, const CORE::CString& animationName )
{GUCEF_TRACE;

    CORE::CString model = Sanitise( GetModelStem( modelPath ) );
    if ( model.IsNULLOrEmpty() )
        model = "model";
    CORE::CString rig = Sanitise( rigName );
    if ( rig.IsNULLOrEmpty() )
        rig = "rig";
    rig = Shorten( rig, MaxRigNameBytes );
    CORE::CString animation = Sanitise( animationName );
    if ( animation.IsNULLOrEmpty() )
        animation = "animation";
    animation = Shorten( animation, MaxAnimationNameBytes );

    // three separators, the number and the longest suffix come on top of the names
    const UInt32 room = CAssetCapture::MaxSheetFileNameBytes - LongestAnimationSuffixBytes - ReservedNumberDigits - 3;
    model = Shorten( model, room - ( rig.ByteSize() - 1 ) - ( animation.ByteSize() - 1 ) );

    CORE::CString prefix = model;
    prefix += "_";
    prefix += rig;
    prefix += "_";
    prefix += animation;
    prefix += "_";
    return prefix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::MakeSizeSuffix( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    CORE::CString suffix = "_";
    suffix += CORE::UInt32ToString( width );
    suffix += "x";
    suffix += CORE::UInt32ToString( height );
    return suffix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::MakeDirectionSuffix( UInt32 direction )
{GUCEF_TRACE;

    CORE::CString suffix = direction < 10 ? "_d0" : "_d";
    suffix += CORE::UInt32ToString( direction );
    suffix += GupImgSuffix;
    return suffix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::MakeSheetSuffix( UInt32 sheet )
{GUCEF_TRACE;

    CORE::CString suffix = "_sheet";
    suffix += CORE::UInt32ToString( sheet );
    suffix += MainSuffix;
    return suffix;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoFileNamer::MakeBaseName( const CORE::CString& prefix, UInt64 number )
{GUCEF_TRACE;

    CORE::CString digits = CORE::UInt64ToString( number );
    CORE::CString base = prefix;
    for ( UInt32 i=digits.ByteSize()-1; i<MinNumberDigits; ++i )
        base += "0";
    base += digits;
    return base;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoFileNamer::TryGetNumber( const CORE::CString& fileName, const CORE::CString& prefix, UInt64& number )
{GUCEF_TRACE;

    if ( fileName.IsNULLOrEmpty() || prefix.IsNULLOrEmpty() )
        return false;
    const char* rest = fileName.C_String();
    if ( !Consume( rest, prefix.C_String() ) )
        return false;
    UInt64 value = 0;
    const UInt32 digits = ConsumeDigits( rest, value );
    if ( 0 == digits || digits > ReservedNumberDigits || !IsShotSuffix( rest ) )
        return false;
    number = value;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CPhotoFileNamer::GetNextNumber( const CORE::CString::StringVector& fileNames, const CORE::CString& prefix )
{GUCEF_TRACE;

    UInt64 highest = 0;
    for ( size_t i=0; i<fileNames.size(); ++i )
    {
        UInt64 number = 0;
        if ( TryGetNumber( fileNames[ i ], prefix, number ) && number > highest )
            highest = number;
    }
    return highest + 1;
}

/*-------------------------------------------------------------------------*/

UInt64
CPhotoFileNamer::GetNextNumberInFolder( const CORE::CString& vfsFolder, const CORE::CString& prefix )
{GUCEF_TRACE;

    VFS::CVFS::TStringVector names;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( names, vfsFolder, false, false, CORE::CString::Empty );
    return GetNextNumber( names, prefix );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
