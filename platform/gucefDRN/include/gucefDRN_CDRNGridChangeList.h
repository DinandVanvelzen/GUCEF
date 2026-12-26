/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNGRIDCHANGELIST_H
#define GUCEF_DRN_CDRNGRIDCHANGELIST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A set of key indices as a bitmap, for the keys a subscriber does not have yet: visiting them costs the number of
 *  changes and not the number of keys. A second bitmap tells which words of the first one are not empty, so that also a
 *  few changes among many keys are found at once. Allocates in Resize() only.
 *
 *  Indices given to it are below GetSize().
 */
class GUCEF_DRN_EXPORT_CPP CDRNGridChangeList
{
    public:

    CDRNGridChangeList( void );

    /** Makes room for the indices below count; those that are in stay, new ones are out */
    void Resize( UInt32 count );

    /** Takes the memory for that many indices at once */
    void Reserve( UInt32 count );

    UInt32 GetSize( void ) const { return m_size; }

    /** @return false when it was in already */
    bool Add( UInt32 index )
    {
        UInt64 bit = (UInt64) 1 << ( index & 63 );
        UInt64& bits = m_bits[ index >> 6 ];
        if ( 0 != ( bits & bit ) )
            return false;
        bits |= bit;
        m_words[ index >> 12 ] |= (UInt64) 1 << ( ( index >> 6 ) & 63 );
        ++m_count;
        return true;
    }

    /** @return false when it was not in */
    bool Remove( UInt32 index )
    {
        UInt64 bit = (UInt64) 1 << ( index & 63 );
        UInt64& bits = m_bits[ index >> 6 ];
        if ( 0 == ( bits & bit ) )
            return false;
        bits &= ~bit;
        if ( 0 == bits )
            m_words[ index >> 12 ] &= ~( (UInt64) 1 << ( ( index >> 6 ) & 63 ) );
        --m_count;
        return true;
    }

    void AddAll( void );

    void RemoveAll( void );

    /** Adds the indices from first on */
    void AddRange( UInt32 first, UInt32 length );

    void RemoveRange( UInt32 first, UInt32 length );

    /** Adds what is in the other one, of the same size, and not in except */
    void AddList( const CDRNGridChangeList& other, const CDRNGridChangeList* except );

    /** Leaves only what is in the other one as well, of the same size */
    void KeepList( const CDRNGridChangeList& other );

    /** Whether the same indices are in */
    bool IsSame( const CDRNGridChangeList& other ) const;

    /** Whether something is in that is not in except, of the same size */
    bool HasOther( const CDRNGridChangeList& except ) const;

    bool Contains( UInt32 index ) const { return 0 != ( m_bits[ index >> 6 ] & ( (UInt64) 1 << ( index & 63 ) ) ); }

    /** How many are in */
    UInt32 GetCount( void ) const { return m_count; }

    /** The first index that is in, from this one on; DRN_INVALID_INDEX when there is none */
    UInt32 GetNext( UInt32 from ) const;

    /** The last index that is in, before this one; DRN_INVALID_INDEX when there is none */
    UInt32 GetPrevious( UInt32 before ) const;

    /** The first index from this one on that is not in, GetSize() when there is none */
    UInt32 GetRunEnd( UInt32 from ) const;

    private:

    void AddBits( UInt32 word, UInt64 bits );
    void RemoveBits( UInt32 word, UInt64 bits );

    /** The first word that is not empty, from this one on; the number of words when there is none */
    UInt32 GetNextWord( UInt32 word ) const;

    GUCEF::vector< UInt64 > m_bits;
    GUCEF::vector< UInt64 > m_words;    /**< a bit per word of m_bits, set when that is not 0 */
    UInt32 m_size;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGRIDCHANGELIST_H ? */
