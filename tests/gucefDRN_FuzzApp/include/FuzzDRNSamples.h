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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H
#include "FuzzDRNMessageRecord.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Messages that a running session does not send by itself, for the first inputs of the message targets */
class CFuzzDRNSamples
{
    public:

    static void AddSession( TFuzzDRNMessageRecordVector& records );
    static void AddLeader( TFuzzDRNMessageRecordVector& records );
    static void AddBulk( TFuzzDRNMessageRecordVector& records );
    static void AddResource( TFuzzDRNMessageRecordVector& records );
    static void AddLockstep( TFuzzDRNMessageRecordVector& records );
    static void AddLinkControl( TFuzzDRNMessageRecordVector& records );

    private:

    CFuzzDRNSamples( void );
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H ? */
