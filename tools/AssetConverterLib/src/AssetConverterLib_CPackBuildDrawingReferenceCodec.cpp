/*
 *  AssetConverterLib: the references of vector drawings, which name fonts and other drawings relative to their own folder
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

#include "AssetConverterLib_CPackBuildDrawingReferenceCodec.h"

#ifndef ASSETCONVERTERLIB_CPACKBUILDJSONREFERENCECODEC_H
#include "AssetConverterLib_CPackBuildJsonReferenceCodec.h"
#define ASSETCONVERTERLIB_CPACKBUILDJSONREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDJSONREFERENCECODEC_H ? */

/*-------------------------------------------------------------------------//

//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxDrawingNodeDepth = 64;   /**< of groups within groups */

}

/*-------------------------------------------------------------------------*/

CPackBuildDrawingReferenceCodec::CPackBuildDrawingReferenceCodec( void )
    : CIPackBuildReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildDrawingReferenceCodec::~CPackBuildDrawingReferenceCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildDrawingReferenceCodec::GetName( void ) const
{GUCEF_TRACE;

    return "gupvgfx";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildDrawingReferenceCodec::FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const
{GUCEF_TRACE;

    // the places of the format: the fonts and the drawing of every node that uses one
    TPackProjectIndexReferenceVector places( 1 );
    places[ 0 ].SetSelect( "fonts/*" );
    CORE::CString nodes( "nodes/*" );
    for ( UInt32 depth=0; depth<MaxDrawingNodeDepth; ++depth )
    {
        CPackProjectIndexReference place;
        place.SetSelect( nodes + "/drawing" );
        places.push_back( place );
        nodes += "/nodes/*";
    }

    CPackBuildJsonReferenceCodec json;
    if ( !json.FindReferences( file, places, references, reason ) )
        return false;
    for ( size_t i=0; i<references.size(); ++i )
    {
        references[ i ].SetDeclaration( 0 );
        references[ i ].SetEntryOffset( 0 );
        references[ i ].SetEntryLength( 0 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildDrawingReferenceCodec::EncodeValue( const CORE::CString& value ) const
{GUCEF_TRACE;

    return CPackBuildJsonReferenceCodec().EncodeValue( value );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildDrawingReferenceCodec::MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( removed.empty() )
        return true;
    reason = "A part of a drawing cannot be left out";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildDrawingReferenceCodec::MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( 0 == values.GetAttCount() )
        return true;
    reason = "A drawing has no members that follow from a file";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
