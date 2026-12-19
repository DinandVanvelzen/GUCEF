/*
 *  assetpluginMAYA: CMayaIffChunk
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

#include "assetpluginMAYA_CMayaIffChunk.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaIffChunk::CMayaIffChunk( void )
    : m_tag( 0 )
    , m_formType( 0 )
    , m_isForm( false )
    , m_parent( -1 )
    , m_dataOffset( 0 )
    , m_dataSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaIffChunk::CMayaIffChunk( UInt32 tag, UInt32 formType, bool isForm, Int32 parent, UInt64 dataOffset, UInt64 dataSize )
    : m_tag( tag )
    , m_formType( formType )
    , m_isForm( isForm )
    , m_parent( parent )
    , m_dataOffset( dataOffset )
    , m_dataSize( dataSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaIffChunk::~CMayaIffChunk()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString CMayaIffChunk::GetTag( void ) const {GUCEF_TRACE; return CodeToString( m_tag ); }
UInt32 CMayaIffChunk::GetTagCode( void ) const {GUCEF_TRACE; return m_tag; }
CORE::CString CMayaIffChunk::GetFormType( void ) const {GUCEF_TRACE; return 0 == m_formType ? CORE::CString::Empty : CodeToString( m_formType ); }
UInt32 CMayaIffChunk::GetFormTypeCode( void ) const {GUCEF_TRACE; return m_formType; }

/*-------------------------------------------------------------------------*/

UInt32
CMayaIffChunk::MakeCode( const char* text )
{GUCEF_TRACE;

    return ( (UInt32) (UInt8) text[ 0 ] << 24 ) | ( (UInt32) (UInt8) text[ 1 ] << 16 ) | ( (UInt32) (UInt8) text[ 2 ] << 8 ) | (UInt32) (UInt8) text[ 3 ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMayaIffChunk::CodeToString( UInt32 code )
{GUCEF_TRACE;

    const char text[ 4 ] = { (char) ( code >> 24 ), (char) ( code >> 16 ), (char) ( code >> 8 ), (char) code };
    return CORE::CString( text, 4 );
}

/*-------------------------------------------------------------------------*/

bool CMayaIffChunk::IsForm( void ) const {GUCEF_TRACE; return m_isForm; }
Int32 CMayaIffChunk::GetParent( void ) const {GUCEF_TRACE; return m_parent; }
UInt64 CMayaIffChunk::GetDataOffset( void ) const {GUCEF_TRACE; return m_dataOffset; }
UInt64 CMayaIffChunk::GetDataSize( void ) const {GUCEF_TRACE; return m_dataSize; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
