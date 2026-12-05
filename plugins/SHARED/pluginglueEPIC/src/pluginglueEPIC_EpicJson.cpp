/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CJSONSYNTAXVALIDATOR_H
#include "gucefCORE_CJsonSyntaxValidator.h"
#define GUCEF_CORE_CJSONSYNTAXVALIDATOR_H
#endif /* GUCEF_CORE_CJSONSYNTAXVALIDATOR_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "pluginglueEPIC_EpicJson.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The deepest nesting of the files that are read; the files of the launcher are a few levels deep */
static const UInt32 MaxJsonNestingDepth = 32;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
ParseJsonText( const CORE::CString& text, UInt32 maxBytes, CORE::CDataNode& root )
{GUCEF_TRACE;

    root.Clear();
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 0 == bytes || bytes > maxBytes )
        return false;

    // a byte order mark in front of the text is not part of it
    const UInt8* data = (const UInt8*) text.C_String();
    UInt32 size = bytes;
    if ( size >= 3 && 0xEF == data[ 0 ] && 0xBB == data[ 1 ] && 0xBF == data[ 2 ] )
    {
        data += 3;
        size -= 3;
    }

    if ( !CORE::CJsonSyntaxValidator::IsValid( data, size, MaxJsonNestingDepth ) )
        return false;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) || codec.IsNULL() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "EpicJson: There is no json codec to read the files of the Epic launcher with" );
        return false;
    }

    CORE::CDynamicBuffer buffer;
    buffer.LinkTo( data, size );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &root, &access ) )
    {
        root.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
HasMember( const CORE::CDataNode& node, const CORE::CString& name )
{GUCEF_TRACE;

    return GUCEF_NULL != node.FindChild( name ) || !node.GetAttributeValueOrChildValueByName( name, CORE::CVariant::Empty, false ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
FindNodeWithMember( const CORE::CDataNode& root, const CORE::CString& name )
{GUCEF_TRACE;

    if ( HasMember( root, name ) )
        return &root;
    CORE::CDataNode::const_iterator i = root.ConstBegin();
    while ( i != root.ConstEnd() )
    {
        if ( GUCEF_NULL != (*i) && HasMember( *(*i), name ) )
            return (*i);
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetJsonText( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxBytes )
{GUCEF_TRACE;

    return MakeSafeText( node.GetAttributeValueOrChildValueByName( name, CORE::CVariant::Empty, false ).AsString(), maxBytes );
}

/*-------------------------------------------------------------------------*/

bool
GetJsonBool( const CORE::CDataNode& node, const CORE::CString& name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( name, CORE::CVariant::Empty, false );
    if ( value.IsNULLOrEmpty() )
        return defaultValue;
    const CORE::CString text = value.AsString().Lowercase();
    return "true" == text || "1" == text;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
