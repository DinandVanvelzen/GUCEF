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

#ifndef GUCEF_SCENE_SENTITYID_H
#define GUCEF_SCENE_SENTITYID_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SCENE_MACROS_H
#include "gucefSCENE_macros.h"
#define GUCEF_SCENE_MACROS_H
#endif /* GUCEF_SCENE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: trivial two-integer generational handle value type passed by value across scene APIs
struct SEntityId
{
    UInt32 index;
    UInt32 generation;

    static GUCEF_SCENE_FORCE_INLINE SEntityId Invalid( void )
    {
        SEntityId id;
        id.index = GUCEF_UINT32MAX;
        id.generation = 0U;
        return id;
    }

    static GUCEF_SCENE_FORCE_INLINE SEntityId Make( UInt32 idx, UInt32 gen )
    {
        SEntityId id;
        id.index = idx;
        id.generation = gen;
        return id;
    }

    GUCEF_SCENE_FORCE_INLINE bool IsValid( void ) const
    {
        return GUCEF_UINT32MAX != index;
    }

    GUCEF_SCENE_FORCE_INLINE UInt64 ToPackedUInt64( void ) const
    {
        return ( static_cast< UInt64 >( generation ) << 32 ) | static_cast< UInt64 >( index );
    }

    static GUCEF_SCENE_FORCE_INLINE SEntityId FromPackedUInt64( UInt64 packed )
    {
        return Make( static_cast< UInt32 >( packed & 0xFFFFFFFFULL ),
                     static_cast< UInt32 >( packed >> 32 ) );
    }

    GUCEF_SCENE_FORCE_INLINE bool operator==( const SEntityId& other ) const
    {
        return index == other.index && generation == other.generation;
    }

    GUCEF_SCENE_FORCE_INLINE bool operator!=( const SEntityId& other ) const
    {
        return !( *this == other );
    }

    GUCEF_SCENE_FORCE_INLINE bool operator<( const SEntityId& other ) const
    {
        return index != other.index ? ( index < other.index ) : ( generation < other.generation );
    }
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: persistent 128-bit identifier for serialization, prefabs, and undo/redo
struct SEntityGuid
{
    UInt64 high;
    UInt64 low;

    SEntityGuid( void ) : high( 0ULL ), low( 0ULL ) {}
    SEntityGuid( UInt64 h, UInt64 l ) : high( h ), low( l ) {}

    static GUCEF_SCENE_FORCE_INLINE SEntityGuid Invalid( void )
    {
        return SEntityGuid( 0ULL, 0ULL );
    }

    GUCEF_SCENE_FORCE_INLINE bool IsValid( void ) const
    {
        return ( 0ULL != high ) || ( 0ULL != low );
    }

    static GUCEF_SCENE_FORCE_INLINE UInt64 SplitMix64( UInt64& state )
    {
        state += 0x9E3779B97F4A7C15ULL;
        UInt64 z = state;
        z = ( z ^ ( z >> 30 ) ) * 0xBF58476D1CE4E5B9ULL;
        z = ( z ^ ( z >> 27 ) ) * 0x94D049BB133111EBULL;
        return z ^ ( z >> 31 );
    }

    static GUCEF_SCENE_FORCE_INLINE SEntityGuid GenerateFromSeed( UInt64 seed )
    {
        UInt64 s = seed;
        const UInt64 h = SplitMix64( s );
        const UInt64 l = SplitMix64( s );
        return SEntityGuid( ( 0ULL == h && 0ULL == l ) ? 1ULL : h, l );
    }

    GUCEF_SCENE_FORCE_INLINE bool operator==( const SEntityGuid& other ) const
    {
        return high == other.high && low == other.low;
    }

    GUCEF_SCENE_FORCE_INLINE bool operator!=( const SEntityGuid& other ) const
    {
        return !( *this == other );
    }

    GUCEF_SCENE_FORCE_INLINE bool operator<( const SEntityGuid& other ) const
    {
        return high != other.high ? ( high < other.high ) : ( low < other.low );
    }

    GUCEF_SCENE_PUBLIC_CPP CORE::CString ToHexString( void ) const;
    GUCEF_SCENE_PUBLIC_CPP bool FromHexString( const CORE::CString& hex );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_SENTITYID_H ? */
