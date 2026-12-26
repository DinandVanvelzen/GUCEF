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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#include "FuzzDRNCorpus.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Changes inputs at random. The same seed gives the same changes */
class CFuzzDRNMutator
{
    public:

    static const UInt32 MaxInputSize = 8192;

    CFuzzDRNMutator( UInt64 seed );

    /** A value below the limit, which is not 0 */
    UInt32 Next( UInt32 limit );

    /** An input of the corpus with a few changes */
    void Make( const CFuzzDRNCorpus& corpus, CORE::CDynamicBuffer& input );

    private:

    void Change( const CFuzzDRNCorpus& corpus );

    UInt64 m_state;
    UInt32 m_size;
    UInt8 m_data[ MaxInputSize ];
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H ? */
