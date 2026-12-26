/*
 *  AssetConverterLib: the interface of the cookers of the intermediate into runtime files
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

#include "AssetConverterLib_CIAssetCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIAssetCooker::CIAssetCooker( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAssetCooker::~CIAssetCooker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CIAssetCooker::GetMaxBonesPerSubMesh( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CIAssetCooker::UsesNormalisedTangentFrame( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAssetCooker::SupportsRule( const CORE::CString& /* ruleName */ ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAssetCooker::BuildInMemory( const CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built, CConversionReport& report )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CIAssetCooker::ReleaseInMemory( const CORE::CDataNode& built )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
