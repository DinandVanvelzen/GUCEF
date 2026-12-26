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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** One resource of a small size, made in memory */
class CFuzzDRNResourceProvider : public DRN::CIDRNResourceProvider
{
    public:

    static const UInt32 Size = 70000;

    virtual DRN::TDRNResourceStatus Resolve( const CORE::CString& name, DRN::CDRNResourceInfo& info ) GUCEF_VIRTUAL_OVERRIDE;
    virtual DRN::TDRNResourceStatus Read( const CORE::CString& name, const DRN::CDRNResourceInfo& resolved, UInt64 offset, UInt32 size, void* destination, UInt32& bytesRead ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRESOURCEPROVIDER_H ? */
