/*
 *  assetpluginBLEND: One field of a struct of the SDNA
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

#include "assetpluginBLEND_CBlendField.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendField::CBlendField( void )
    : m_name()
    , m_typeName()
    , m_structIndex( -1 )
    , m_offset( 0 )
    , m_size( 0 )
    , m_elementSize( 0 )
    , m_pointerDepth( 0 )
    , m_isFunctionPointer( false )
    , m_dimensions()
    , m_elementCount( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendField::CBlendField( const CORE::CString& name, const CORE::CString& typeName, Int32 structIndex, UInt32 offset, UInt32 size, UInt32 elementSize, UInt32 pointerDepth, bool isFunctionPointer, const TDimensionVector& dimensions )
    : m_name( name )
    , m_typeName( typeName )
    , m_structIndex( structIndex )
    , m_offset( offset )
    , m_size( size )
    , m_elementSize( elementSize )
    , m_pointerDepth( pointerDepth )
    , m_isFunctionPointer( isFunctionPointer )
    , m_dimensions( dimensions )
    , m_elementCount( 1 )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_dimensions.size(); ++i )
        m_elementCount *= m_dimensions[ i ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CBlendField::GetName( void ) const { GUCEF_TRACE; return m_name; }
const CORE::CString& CBlendField::GetTypeName( void ) const { GUCEF_TRACE; return m_typeName; }
Int32 CBlendField::GetStructIndex( void ) const { GUCEF_TRACE; return m_structIndex; }
UInt32 CBlendField::GetOffset( void ) const { GUCEF_TRACE; return m_offset; }
UInt32 CBlendField::GetSize( void ) const { GUCEF_TRACE; return m_size; }
UInt32 CBlendField::GetElementSize( void ) const { GUCEF_TRACE; return m_elementSize; }
bool CBlendField::IsPointer( void ) const { GUCEF_TRACE; return m_pointerDepth > 0 || m_isFunctionPointer; }
UInt32 CBlendField::GetPointerDepth( void ) const { GUCEF_TRACE; return m_pointerDepth; }
bool CBlendField::IsFunctionPointer( void ) const { GUCEF_TRACE; return m_isFunctionPointer; }
bool CBlendField::IsArray( void ) const { GUCEF_TRACE; return !m_dimensions.empty(); }
UInt32 CBlendField::GetDimensionCount( void ) const { GUCEF_TRACE; return (UInt32) m_dimensions.size(); }

/*-------------------------------------------------------------------------*/

UInt32
CBlendField::GetElementCount( void ) const
{GUCEF_TRACE;

    return m_elementCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendField::GetDimension( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_dimensions.size() ? m_dimensions[ index ] : 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
