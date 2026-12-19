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
    : m_tag()
    , m_formType()
    , m_isForm( false )
    , m_parent( -1 )
    , m_dataOffset( 0 )
    , m_dataSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaIffChunk::CMayaIffChunk( const CORE::CString& tag, const CORE::CString& formType, bool isForm, Int32 parent, UInt64 dataOffset, UInt64 dataSize )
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

const CORE::CString& CMayaIffChunk::GetTag( void ) const {GUCEF_TRACE; return m_tag; }
const CORE::CString& CMayaIffChunk::GetFormType( void ) const {GUCEF_TRACE; return m_formType; }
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
