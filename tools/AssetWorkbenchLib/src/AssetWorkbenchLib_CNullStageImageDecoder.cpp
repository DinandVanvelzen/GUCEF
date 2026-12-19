/*
 *  AssetWorkbenchLib: the image decoder that stands in when no stage backend is registered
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

#include "AssetWorkbenchLib_CNullStageImageDecoder.h"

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

CNullStageImageDecoder&
CNullStageImageDecoder::GetInstance( void )
{GUCEF_TRACE;

    static CNullStageImageDecoder instance;
    return instance;
}

/*-------------------------------------------------------------------------*/

CNullStageImageDecoder::CNullStageImageDecoder( void )
    : CIStageImageDecoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNullStageImageDecoder::~CNullStageImageDecoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CNullStageImageDecoder::Read( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "No stage backend is registered, so no image codecs are available";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CNullStageImageDecoder::ReadFirstPicture( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "No stage backend is registered, so no image codecs are available";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
