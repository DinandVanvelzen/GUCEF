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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#include "FuzzDRNTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDLINE_H
#include "FuzzDRNRecordLine.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDLINE_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDLINE_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  The records that messages of membership, leader election, member votes, lockstep and relays are made of, each with its
 *  own reader. A record of a later protocol version is a line in the table
 */
class CFuzzDRNRecordTarget : public CFuzzDRNTarget
{
    public:

    CFuzzDRNRecordTarget( void );

    virtual void Run( const UInt8* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void MakeSeeds( CFuzzDRNSeedWriter& seeds ) GUCEF_VIRTUAL_OVERRIDE;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H ? */
