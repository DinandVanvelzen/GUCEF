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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#include "FuzzDRNSeedWriter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Writes the first inputs of a target as files into a folder */
class CFuzzDRNFolderSeedWriter : public CFuzzDRNSeedWriter
{
    public:

    CFuzzDRNFolderSeedWriter( const CORE::CString& folder );

    using CFuzzDRNSeedWriter::Add;

    virtual bool Add( const CORE::CString& name, const UInt8* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetCount( void ) const;

    private:

    CORE::CString m_folder;
    UInt32 m_count;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H ? */
