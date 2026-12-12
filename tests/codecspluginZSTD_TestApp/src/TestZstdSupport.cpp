/*
 *  codecspluginZSTD_TestApp: tests of the Zstd codec plugin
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

#include <string.h>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#include "TestZstdSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace ZSTDTEST {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* CodecPluginGroup = "codecspluginZSTD_TestApp_plugins";

/*-------------------------------------------------------------------------*/

CPartialWriteBufferAccess::CPartialWriteBufferAccess( CORE::CDynamicBuffer& buffer, UInt32 maxBytesPerWrite )
    : CORE::CDynamicBufferAccess( buffer )
    , m_maxBytesPerWrite( maxBytesPerWrite )
    , m_partialWriteCount( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CPartialWriteBufferAccess::Write( const void* srcdata ,
                                  UInt32 esize        ,
                                  UInt32 elements     )
{GUCEF_TRACE;

    if ( 1 == esize && elements > m_maxBytesPerWrite )
    {
        ++m_partialWriteCount;
        elements = m_maxBytesPerWrite;
    }
    return CORE::CDynamicBufferAccess::Write( srcdata, esize, elements );
}

/*-------------------------------------------------------------------------*/

UInt32
CPartialWriteBufferAccess::GetPartialWriteCount( void ) const
{GUCEF_TRACE;

    return m_partialWriteCount;
}

/*-------------------------------------------------------------------------*/

bool
LoadCodecPlugin( void )
{GUCEF_TRACE;

    // The debug build of a plugin has the suffix _d, the order of the two paths follows the build of this application
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/codecspluginZSTD_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/codecspluginZSTD";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/codecspluginZSTD";
    CORE::CString secondPluginPath = "$MODULEDIR$/codecspluginZSTD_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( firstPluginPath, CodecPluginGroup, true ) )
        return true;
    return pluginControl.AddPluginFromDir( secondPluginPath, CodecPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

bool
GetCodec( const CORE::CString& codecType, CORE::CCodecRegistry::TICodecPtr& codec )
{GUCEF_TRACE;

    CORE::CCodecRegistry& codecRegistry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
    CORE::CCodecRegistry::TCodecFamilyRegistryPtr codecFamilyRegistry;
    if ( codecRegistry.TryLookup( CORE::CoreCodecTypes::CompressionCodec, codecFamilyRegistry, false ) && codecFamilyRegistry )
        return codecFamilyRegistry->TryLookup( codecType, codec, false ) && codec;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CreateCompressibleTestData( CORE::CDynamicBuffer& data, UInt32 size, UInt32 seed )
{GUCEF_TRACE;

    data.SetDataSize( size );
    if ( 0 == size )
        return;
    UInt8* bytes = data.AsTypePtr< UInt8 >();
    UInt32 state = 12345 + seed * 7919;
    for ( UInt32 i=0; i<size; ++i )
    {
        state = state * 1103515245 + 12345;
        bytes[ i ] = ( 0 == ( i / 4096 ) % 2 ) ? (UInt8) ( 'a' + ( ( i + seed ) % 26 ) ) : (UInt8) ( state >> 16 );
    }
}

/*-------------------------------------------------------------------------*/

void
CreateRandomTestData( CORE::CDynamicBuffer& data, UInt32 size, UInt32 seed )
{GUCEF_TRACE;

    data.SetDataSize( size );
    if ( 0 == size )
        return;
    UInt8* bytes = data.AsTypePtr< UInt8 >();
    UInt32 state = 987654321 + seed * 104729;
    for ( UInt32 i=0; i<size; ++i )
    {
        state = state * 1664525 + 1013904223;
        bytes[ i ] = (UInt8) ( state >> 24 );
    }
}

/*-------------------------------------------------------------------------*/

bool
BuffersAreEqual( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{GUCEF_TRACE;

    if ( a.GetDataSize() != b.GetDataSize() )
        return false;
    if ( 0 == a.GetDataSize() )
        return true;
    return 0 == memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
RunCodec( CORE::CCodecRegistry::TICodecPtr& codec ,
          bool encode                             ,
          const CORE::CDynamicBuffer& input       ,
          const CORE::CValueList& params          ,
          CORE::CDynamicBuffer& output            )
{GUCEF_TRACE;

    CORE::CDynamicBuffer inputCopy( input );
    CORE::CDynamicBufferAccess inputAccess( inputCopy );
    output.Clear( true );
    CORE::CDynamicBufferAccess outputAccess( output );
    return encode ? codec->Encode( inputAccess, outputAccess, params ) : codec->Decode( inputAccess, outputAccess, params );
}

/*-------------------------------------------------------------------------*/

void
AppendUInt8( CORE::CDynamicBuffer& buffer, UInt8 value )
{GUCEF_TRACE;

    buffer.Append( &value, 1 );
}

/*-------------------------------------------------------------------------*/

void
AppendUInt16( CORE::CDynamicBuffer& buffer, UInt16 value )
{GUCEF_TRACE;

    AppendUInt8( buffer, (UInt8) ( value & 0xFF ) );
    AppendUInt8( buffer, (UInt8) ( ( value >> 8 ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

void
AppendUInt32( CORE::CDynamicBuffer& buffer, UInt32 value )
{GUCEF_TRACE;

    AppendUInt16( buffer, (UInt16) ( value & 0xFFFF ) );
    AppendUInt16( buffer, (UInt16) ( ( value >> 16 ) & 0xFFFF ) );
}

/*-------------------------------------------------------------------------*/

void
AppendText( CORE::CDynamicBuffer& buffer, const char* text )
{GUCEF_TRACE;

    buffer.Append( text, (UInt32) strlen( text ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ZSTDTEST */

/*-------------------------------------------------------------------------*/
