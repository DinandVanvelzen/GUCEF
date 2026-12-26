/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Writes what CFuzzDRNInput reads: how the first inputs of a target are made */
class CFuzzDRNOutput
{
    public:

    CFuzzDRNOutput( void );

    void Clear( void );

    void WriteByte( UInt8 value );
    void WriteUInt16( UInt16 value );
    void WriteUInt32( UInt32 value );
    void WriteBlock( const void* data, UInt32 size );
    void WriteRest( const void* data, UInt32 size );

    const UInt8* GetData( void ) const;
    UInt32 GetSize( void ) const;

    private:

    GUCEF::vector< UInt8 > m_bytes;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H ? */
