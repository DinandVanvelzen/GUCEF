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
#include "FuzzDRNTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGET_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

CFuzzDRNTarget::CFuzzDRNTarget( const char* name, const char* description )
    : m_name( name )
    , m_description( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNTarget::~CFuzzDRNTarget()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const char*
CFuzzDRNTarget::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const char*
CFuzzDRNTarget::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNTarget::Release( void )
{GUCEF_TRACE;
}

}; /* namespace DRNFUZZ */
