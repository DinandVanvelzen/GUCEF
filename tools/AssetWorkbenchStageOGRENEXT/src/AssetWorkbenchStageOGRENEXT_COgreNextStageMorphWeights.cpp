/*
 *  AssetWorkbenchStageOGRENEXT: the morph weights of the cook target "ogrenext"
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageMorphWeights.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageMorphWeights::COgreNextStageMorphWeights( void )
    : CIStageMorphWeights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageMorphWeights::~COgreNextStageMorphWeights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::Attach( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMorphWeights::Detach( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::IsAttached( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageMorphWeights::GetWeightCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageMorphWeights::GetWeightName( UInt32 index ) const
{GUCEF_TRACE;

    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextStageMorphWeights::FindWeight( const CORE::CString& name ) const
{GUCEF_TRACE;

    return -1;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::SetWeight( UInt32 index, Float32 weight )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextStageMorphWeights::GetWeight( UInt32 index ) const
{GUCEF_TRACE;

    return 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMorphWeights::SampleMeshAnimation( const CORE::CString& clipName, Float32 time )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMorphWeights::Apply( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMorphWeights::GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const
{GUCEF_TRACE;

    names.clear();
    lengthsInMs.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
