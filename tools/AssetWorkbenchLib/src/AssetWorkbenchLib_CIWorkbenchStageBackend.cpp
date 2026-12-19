/*
 *  AssetWorkbenchLib: what a cook target renders with: the stages, the windows and the frames of one Ogre line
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

#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIWorkbenchStageBackend::CIWorkbenchStageBackend( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend::~CIWorkbenchStageBackend()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIWorkbenchStageBackend::CaptureWindowFrame( GUI::TWindowContextPtr window, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    pixels.Unlink();
    return false;
}

/*-------------------------------------------------------------------------*/

CIStageCaptureEffects*
CIWorkbenchStageBackend::CreateCaptureEffects( CIWorkbenchStage& stage )
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CIWorkbenchStageBackend::DestroyCaptureEffects( CIStageCaptureEffects* effects )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIWorkbenchStageBackend::SetBloomDefaults( bool /*enabled*/, Float32 /*exposureEv*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIWorkbenchStageBackend::DescribeSkeleton( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& title, CORE::CDataNode& data, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "The stage backend reads no skeleton files";
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
