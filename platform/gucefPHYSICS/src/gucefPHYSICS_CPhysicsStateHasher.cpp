/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CPhysicsStateHasher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsStateHasher::CPhysicsStateHasher( void )
    : m_hash( OffsetBasis )
{
}

/*-------------------------------------------------------------------------*/

CPhysicsStateHasher::~CPhysicsStateHasher()
{
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::Reset( void )
{
    m_hash = OffsetBasis;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateBytes( const void* data, UInt32 byteCount )
{
    if ( GUCEF_NULL == data || 0 == byteCount )
        return;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    UInt64 hash = m_hash;
    for ( UInt32 i = 0; i < byteCount; ++i )
    {
        hash ^= static_cast< UInt64 >( bytes[ i ] );
        hash *= FnvPrime;
    }
    m_hash = hash;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateBool( bool value )
{
    const UInt8 b = value ? 1U : 0U;
    UpdateBytes( &b, 1 );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateUInt8( UInt8 value )
{
    UpdateBytes( &value, 1 );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateUInt32( UInt32 value )
{
    UInt8 buf[ 4 ];
    buf[ 0 ] = static_cast< UInt8 >( value & 0xFFU );
    buf[ 1 ] = static_cast< UInt8 >( ( value >> 8 ) & 0xFFU );
    buf[ 2 ] = static_cast< UInt8 >( ( value >> 16 ) & 0xFFU );
    buf[ 3 ] = static_cast< UInt8 >( ( value >> 24 ) & 0xFFU );
    UpdateBytes( buf, 4 );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateInt32( Int32 value )
{
    UpdateUInt32( static_cast< UInt32 >( value ) );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateUInt64( UInt64 value )
{
    UInt8 buf[ 8 ];
    for ( UInt32 i = 0; i < 8; ++i )
        buf[ i ] = static_cast< UInt8 >( ( value >> ( i * 8 ) ) & 0xFFULL );
    UpdateBytes( buf, 8 );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateInt64( Int64 value )
{
    UpdateUInt64( static_cast< UInt64 >( value ) );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateScalar( Float32 value )
{
    if ( 0.0f == value )
        value = 0.0f; /* normalize -0.0f to +0.0f */
    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    UpdateUInt32( bits );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateScalar( Float64 value )
{
    if ( 0.0 == value )
        value = 0.0; /* normalize -0.0 to +0.0 */
    UInt64 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    UpdateUInt64( bits );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStateHasher::UpdateScalar( const MATH::TFixed32_32& value )
{
    UpdateInt64( value.GetRaw() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
