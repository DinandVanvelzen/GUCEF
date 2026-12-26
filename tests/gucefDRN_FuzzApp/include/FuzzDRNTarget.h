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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H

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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#include "FuzzDRNSeedWriter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  One parser of received data. A target for a new kind of message is a class derived from this one and a line in the
 *  table of CFuzzDRNTargets
 */
class CFuzzDRNTarget
{
    public:

    CFuzzDRNTarget( const char* name, const char* description );
    virtual ~CFuzzDRNTarget();

    const char* GetName( void ) const;
    const char* GetDescription( void ) const;

    /** The same input takes the same path */
    virtual void Run( const UInt8* data, UInt32 size ) = 0;

    /** The first inputs, made from valid messages */
    virtual void MakeSeeds( CFuzzDRNSeedWriter& seeds ) = 0;

    /** Releases what the target keeps between inputs */
    virtual void Release( void );

    private:

    CFuzzDRNTarget( const CFuzzDRNTarget& src );
    CFuzzDRNTarget& operator=( const CFuzzDRNTarget& src );

    const char* m_name;
    const char* m_description;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H ? */
