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

#include <string.h>

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H
#include "FuzzDRNResourceProvider.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

DRN::TDRNResourceStatus
CFuzzDRNResourceProvider::Resolve( const CORE::CString& name, DRN::CDRNResourceInfo& info )
{GUCEF_TRACE;

    if ( name != "some.bin" )
        return DRN::DRN_RESSTATUS_NOT_FOUND;
    info.name = name;
    info.size = Size;
    info.modifiedUtcMs = 1;
    info.revision = DRN::CDRNResourceInfo::MakeRevision( Size, 1 );
    return DRN::DRN_RESSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

DRN::TDRNResourceStatus
CFuzzDRNResourceProvider::Read( const CORE::CString& /* name */, const DRN::CDRNResourceInfo& /* resolved */, UInt64 offset, UInt32 size, void* destination, UInt32& bytesRead )
{GUCEF_TRACE;

    bytesRead = 0;
    if ( offset > Size )
        return DRN::DRN_RESSTATUS_OUT_OF_RANGE;
    bytesRead = Size - (UInt32) offset < size ? Size - (UInt32) offset : size;
    memset( destination, 0x35, bytesRead );
    return DRN::DRN_RESSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFuzzDRNResourceProvider::GetDescription( void ) const
{GUCEF_TRACE;

    return "fuzz";
}

}; /* namespace DRNFUZZ */
