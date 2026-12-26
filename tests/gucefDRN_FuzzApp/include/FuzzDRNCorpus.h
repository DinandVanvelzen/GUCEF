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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#include "FuzzDRNSeedWriter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** The inputs that a run of the program's own main() starts from */
class CFuzzDRNCorpus : public CFuzzDRNSeedWriter
{
    public:

    CFuzzDRNCorpus( void );

    using CFuzzDRNSeedWriter::Add;

    virtual bool Add( const CORE::CString& name, const UInt8* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    /** Adds a file, or every file below a folder, in the order of their names */
    bool AddPath( const CORE::CString& path );

    UInt32 GetCount( void ) const;
    const CORE::CString& GetName( UInt32 index ) const;
    const CORE::CDynamicBuffer& GetInput( UInt32 index ) const;

    private:

    GUCEF::vector< CORE::CString > m_names;
    GUCEF::vector< CORE::CDynamicBuffer > m_inputs;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H ? */
