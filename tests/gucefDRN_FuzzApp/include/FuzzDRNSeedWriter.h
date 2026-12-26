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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H
#include "FuzzDRNInput.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#include "FuzzDRNOutput.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Takes the first inputs of a target: into files of a folder, or back to the target to run them */
class CFuzzDRNSeedWriter
{
    public:

    CFuzzDRNSeedWriter( void );
    virtual ~CFuzzDRNSeedWriter();

    virtual bool Add( const CORE::CString& name, const UInt8* data, UInt32 size ) = 0;

    bool Add( const CORE::CString& name, const CFuzzDRNOutput& output );
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H ? */
