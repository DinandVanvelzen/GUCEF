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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#include "FuzzDRNTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  What arrives as binary data with RPC and grid values: variants, documents (CDataNode), RPC frames and RPC messages of
 *  a contract
 */
class CFuzzDRNDocumentTarget : public CFuzzDRNTarget
{
    public:

    CFuzzDRNDocumentTarget( void );

    virtual void Run( const UInt8* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void MakeSeeds( CFuzzDRNSeedWriter& seeds ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void RunVariant( const UInt8* data, UInt32 size );
    void RunNode( const UInt8* data, UInt32 size, bool isContainer );
    void RunGridVariants( const UInt8* data, UInt32 size );
    void RunFrame( const UInt8* data, UInt32 size );
    void RunMessage( const UInt8* data, UInt32 size );

    /** A document of as many levels as the input says, which no random change of bytes comes to */
    void RunNesting( const UInt8* data, UInt32 size );
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H ? */
