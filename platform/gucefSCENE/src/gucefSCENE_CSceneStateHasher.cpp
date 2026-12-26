/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#include "gucefSCENE_CSceneStateHasher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneStateHasher::CSceneStateHasher( void )
    : m_hash( 14695981039346656037ULL )
{
}

void
CSceneStateHasher::Reset( void )
{
    m_hash = 14695981039346656037ULL;
}

void
CSceneStateHasher::UpdateBytes( const void* data, UInt32 byteCount )
{
    if ( GUCEF_NULL == data || 0U == byteCount )
        return;
    const UInt8* bytes = static_cast< const UInt8* >( data );
    for ( UInt32 i = 0U; i < byteCount; ++i )
    {
        m_hash ^= static_cast< UInt64 >( bytes[ i ] );
        m_hash *= 1099511628211ULL;
    }
}

void CSceneStateHasher::UpdateUInt8( UInt8 v )   { UpdateBytes( &v, sizeof( v ) ); }
void CSceneStateHasher::UpdateUInt32( UInt32 v ) { UpdateBytes( &v, sizeof( v ) ); }
void CSceneStateHasher::UpdateUInt64( UInt64 v ) { UpdateBytes( &v, sizeof( v ) ); }
void CSceneStateHasher::UpdateInt32( Int32 v )   { UpdateBytes( &v, sizeof( v ) ); }
void CSceneStateHasher::UpdateInt64( Int64 v )   { UpdateBytes( &v, sizeof( v ) ); }
void CSceneStateHasher::UpdateBool( bool v )     { const UInt8 b = v ? 1U : 0U; UpdateBytes( &b, 1U ); }

void
CSceneStateHasher::UpdateFloat32( Float32 v )
{
    if ( v == 0.0f ) v = 0.0f; /* normalize -0.0f */
    UInt32 bits = 0U;
    memcpy( &bits, &v, sizeof( bits ) );
    UpdateUInt32( bits );
}

void
CSceneStateHasher::UpdateFloat64( Float64 v )
{
    if ( v == 0.0 ) v = 0.0; /* normalize -0.0 */
    UInt64 bits = 0ULL;
    memcpy( &bits, &v, sizeof( bits ) );
    UpdateUInt64( bits );
}

void
CSceneStateHasher::UpdateFixed32_32( const MATH::TFixed32_32& v )
{
    UpdateInt64( v.GetRaw() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
