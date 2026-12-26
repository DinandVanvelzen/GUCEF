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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Reads the fields a target takes from its input. Beyond the end every number is 0 and every block is empty */
class CFuzzDRNInput
{
    public:

    CFuzzDRNInput( const UInt8* data, UInt32 size );

    bool IsAtEnd( void ) const;

    UInt8 ReadByte( void );
    UInt16 ReadUInt16( void );
    UInt32 ReadUInt32( void );

    /** A UInt16 length and that many bytes, fewer when the input ends before them */
    const UInt8* ReadBlock( UInt32& size );

    /** Everything that is left */
    const UInt8* ReadRest( UInt32& size );

    private:

    const UInt8* m_data;
    UInt32 m_size;
    UInt32 m_pos;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H ? */
