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
#include "FuzzDRNSeedWriter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSEEDWRITER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

CFuzzDRNSeedWriter::CFuzzDRNSeedWriter( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNSeedWriter::~CFuzzDRNSeedWriter()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNSeedWriter::Add( const CORE::CString& name, const CFuzzDRNOutput& output )
{GUCEF_TRACE;

    return Add( name, output.GetData(), output.GetSize() );
}

}; /* namespace DRNFUZZ */
