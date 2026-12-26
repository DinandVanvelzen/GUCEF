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

#ifndef GUCEF_DRN_CDRNPATHMEMORY_H
#define GUCEF_DRN_CDRNPATHMEMORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What a node remembers of the paths it used: bandwidth and base delay per remote address, for a limited time, so that a
 *  link that is made again does not have to find out everything from the start. One per node.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPathMemory
{
    public:

    static const UInt32 DefaultMaxEntries = 256;
    static const UInt32 DefaultMaxAgeMs = 600000;

    CDRNPathMemory( void );

    ~CDRNPathMemory();

    void SetLimits( UInt32 maxEntries, UInt32 maxAgeMs );

    void Clear( void );

    /**
     *  @param address of the other end, without the port: it often changes with a new link
     *  @param bytesPerSecond the bandwidth measured, 0 = nothing to remember
     *  @param baseDelayUs the round trip time with empty queues
     */
    void Remember( UInt64 now, const CORE::CString& address, UInt64 bytesPerSecond, UInt32 baseDelayUs );

    /**
     *  @param startBytesPerSecond what a new link begins with: half of the bandwidth remembered
     *  @return false when nothing is known, or what is known is too old
     */
    bool Recall( UInt64 now, const CORE::CString& address, UInt64& startBytesPerSecond, UInt32& baseDelayUs ) const;

    UInt32 GetEntryCount( void ) const;

    private:

    class CEntry
    {
        public:
        UInt64 time;
        UInt64 bytesPerSecond;
        UInt32 baseDelayUs;

        CEntry( void );
    };

    typedef GUCEF::map< CORE::CString, CEntry > TEntryMap;

    CDRNPathMemory( const CDRNPathMemory& src );
    CDRNPathMemory& operator=( const CDRNPathMemory& src );

    void MakeRoom( UInt32 entries );

    TEntryMap m_entries;
    UInt32 m_maxEntries;
    UInt32 m_maxAgeMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPATHMEMORY_H ? */
