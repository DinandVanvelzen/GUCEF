/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#define GUCEF_GUPPACK_CGUPPACKCHUNKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Content defined chunking (FastCDC, normalised level 2) as the guppack format defines it in section 5.2: the cut
 *  points follow the content, so bytes that are inserted into or removed from an entry move only the cuts near them.
 *  The cut points depend only on the bytes and on the three sizes, never on how the bytes are delivered.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackChunker
{
    public:

    /** the smallest, the average (a power of two is expected) and the largest chunk, in bytes. See IsValid() */
    CGupPackChunker( UInt32 minSize, UInt32 avgSize, UInt32 maxSize );

    /** the minimum that is used when none is given: a quarter of the average */
    static UInt32 DefaultMinSize( UInt32 avgSize );

    /** the maximum that is used when none is given: four times the average, at most 4 MiB */
    static UInt32 DefaultMaxSize( UInt32 avgSize );

    /** the sizes are usable: 64 <= min < avg < max <= 4 MiB */
    bool IsValid( void ) const;

    UInt32 GetMinSize( void ) const;
    UInt32 GetAvgSize( void ) const;
    UInt32 GetMaxSize( void ) const;

    /**
     *  The length of the chunk that starts at the first byte given. 'size' is the number of bytes that are available
     *  from there on; the caller makes sure that it is at least the maximum, or that all the bytes that are left of
     *  the entry are given. Returns 0 only when size is 0.
     */
    UInt32 NextCut( const UInt8* data, UInt32 size ) const;

    /** an entry of the gear table: the table is fixed by the specification */
    UInt64 GetGear( UInt32 index ) const;

    private:

    UInt32 m_min;
    UInt32 m_avg;
    UInt32 m_max;
    UInt64 m_maskSmall;     /**< applied until the average size is reached */
    UInt64 m_maskLarge;     /**< applied after it */
    UInt64 m_gear[ 256 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKCHUNKER_H ? */
