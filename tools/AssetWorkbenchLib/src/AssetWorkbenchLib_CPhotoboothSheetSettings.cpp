/*
 *  AssetWorkbenchLib: the sizes and the files of an animated photo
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetWorkbenchLib_CPhotoboothSheetSettings.h"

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

const UInt32 CPhotoboothSheetSettings::MaxSizes;
const UInt32 CPhotoboothSheetSettings::MaxGutter;
const UInt32 CPhotoboothSheetSettings::LargestSheetSide;

const CORE::CString CPhotoboothSheetSettings::ConfigSectionName = "sheet";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
ReadBool( const CORE::CDataNode& node, const char* name, bool fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsBool( fallback, true );
}

UInt32
ReadUInt( const CORE::CDataNode& node, const char* name, UInt32 fallback )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( fallback, true );
}

/** The digits at 'text', which moves past them; false without one or for a number above the limit */
bool
ConsumeSide( const char*& text, UInt32& value )
{
    value = 0;
    const char* start = text;
    while ( *text >= '0' && *text <= '9' )
    {
        value = value * 10 + (UInt32) ( *text - '0' );
        if ( value > 1000000 )
            return false;
        ++text;
    }
    return text != start && value > 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothSheetSettings::CPhotoboothSheetSettings( void )
    : CORE::CIConfigurable()
    , sizes()
    , gupimg( true )
    , atlas( true )
    , contactSheet( false )
    , trim( true )
    , gutter( 2 )
    , powerOfTwo( false )
    , maxSide( 4096 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothSheetSettings::~CPhotoboothSheetSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSheetSettings::IsValid( UInt32 renderWidth, UInt32 renderHeight, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( !gupimg && !atlas && !contactSheet )
    {
        reason = "an animated photo needs a file: gupimg, the sheets or the contact sheet";
        return false;
    }
    if ( gutter > MaxGutter || maxSide < 1 || maxSide > LargestSheetSide )
    {
        reason = "a sheet has a gutter of at most " + CORE::UInt32ToString( MaxGutter ) + " pixels and sides of at most " + CORE::UInt32ToString( LargestSheetSide );
        return false;
    }
    if ( powerOfTwo && 0 != ( maxSide & ( maxSide - 1 ) ) )
    {
        reason = "the largest side of sheets with powers of two is " + CORE::UInt32ToString( maxSide ) + ", which is none";
        return false;
    }
    if ( sizes.size() > (size_t) MaxSizes )
    {
        reason = "an animated photo has at most " + CORE::UInt32ToString( MaxSizes ) + " sizes";
        return false;
    }
    TSizeVector made;
    GetSizes( renderWidth, renderHeight, made );
    for ( size_t i=0; i<made.size(); ++i )
    {
        if ( made[ i ].width < 1 || made[ i ].height < 1 || made[ i ].width > renderWidth || made[ i ].height > renderHeight )
        {
            reason = "the size " + GetSizeText( made[ i ] ) + " does not fit in the render of " + GetSizeText( SSize( renderWidth, renderHeight ) ) + " that all sizes are made from";
            return false;
        }
        if ( atlas && ( made[ i ].width + 2 * gutter > maxSide || made[ i ].height + 2 * gutter > maxSide ) )
        {
            reason = "a frame of " + GetSizeText( made[ i ] ) + " with its gutter does not fit on a sheet of at most " + CORE::UInt32ToString( maxSide ) + " pixels";
            return false;
        }
        for ( size_t j=0; j<i; ++j )
        {
            if ( made[ j ] == made[ i ] )
            {
                reason = "the size " + GetSizeText( made[ i ] ) + " is there twice";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothSheetSettings::GetSizes( UInt32 renderWidth, UInt32 renderHeight, TSizeVector& result ) const
{GUCEF_TRACE;

    result = sizes;
    if ( result.empty() )
        result.push_back( SSize( renderWidth, renderHeight ) );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSheetSettings::TryParseSize( const CORE::CString& text, SSize& size )
{GUCEF_TRACE;

    const CORE::CString trimmed = text.Trim( true ).Trim( false );
    if ( trimmed.IsNULLOrEmpty() )
        return false;
    const char* t = trimmed.C_String();
    SSize parsed;
    if ( !ConsumeSide( t, parsed.width ) )
        return false;
    parsed.height = parsed.width;
    if ( 'x' == *t || 'X' == *t )
    {
        ++t;
        if ( !ConsumeSide( t, parsed.height ) )
            return false;
    }
    if ( '\0' != *t )
        return false;
    size = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothSheetSettings::GetSizeText( const SSize& size )
{GUCEF_TRACE;

    CORE::CString text = CORE::UInt32ToString( size.width );
    text += "x";
    text += CORE::UInt32ToString( size.height );
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSheetSettings::TryParseSizes( const CORE::CString& text, TSizeVector& sizes )
{GUCEF_TRACE;

    TSizeVector parsed;
    if ( !text.Trim( true ).Trim( false ).IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector parts = text.ParseElements( ',', true );
        for ( size_t i=0; i<parts.size(); ++i )
        {
            SSize size;
            if ( !TryParseSize( parts[ i ], size ) )
                return false;
            parsed.push_back( size );
        }
    }
    sizes = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothSheetSettings::GetSizesText( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<sizes.size(); ++i )
    {
        if ( i > 0 )
            text += ",";
        text += GetSizeText( sizes[ i ] );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSheetSettings::SaveConfig( CORE::CDataNode& tree ) const
{GUCEF_TRACE;

    tree.DelChild( ConfigSectionName );
    CORE::CDataNode* node = tree.AddChild( ConfigSectionName, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "sizes", GetSizesText() );
    node->SetAttribute( "gupimg", gupimg );
    node->SetAttribute( "atlas", atlas );
    node->SetAttribute( "contactSheet", contactSheet );
    node->SetAttribute( "trim", trim );
    node->SetAttribute( "gutter", gutter );
    node->SetAttribute( "powerOfTwo", powerOfTwo );
    node->SetAttribute( "maxSide", maxSide );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSheetSettings::Load( const CORE::CDataNode& tree, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CPhotoboothSheetSettings loaded;
    const CORE::CDataNode* node = tree.FindChild( ConfigSectionName );
    if ( GUCEF_NULL != node )
    {
        CORE::CString text = node->GetAttributeValueOrChildValueByName( "sizes" ).AsString( CORE::CString::Empty, true );
        const CORE::CDataNode* list = node->FindChild( "sizes" );
        if ( GUCEF_NULL != list && list->GetNrOfDirectChildNodes() > 0 )
        {
            text.Clear();
            for ( CORE::CDataNode::const_iterator entry = list->ConstBegin(); entry != list->ConstEnd(); ++entry )
            {
                if ( !text.IsNULLOrEmpty() )
                    text += ",";
                text += (*entry)->GetValue().AsString( CORE::CString::Empty, true );
            }
        }
        if ( !TryParseSizes( text, loaded.sizes ) )
        {
            reason = "the sizes \"" + text + "\" are not a list like 256x256,128x128";
            return false;
        }
        loaded.gupimg = ReadBool( *node, "gupimg", loaded.gupimg );
        loaded.atlas = ReadBool( *node, "atlas", loaded.atlas );
        loaded.contactSheet = ReadBool( *node, "contactSheet", loaded.contactSheet );
        loaded.trim = ReadBool( *node, "trim", loaded.trim );
        loaded.gutter = ReadUInt( *node, "gutter", loaded.gutter );
        loaded.powerOfTwo = ReadBool( *node, "powerOfTwo", loaded.powerOfTwo );
        loaded.maxSide = ReadUInt( *node, "maxSide", loaded.maxSide );
    }
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothSheetSettings::LoadConfig( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( Load( tree, reason ) )
        return true;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothSheetSettings: The files of the animated photo are not read: " << reason );
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoboothSheetSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPhotoboothSheetSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
