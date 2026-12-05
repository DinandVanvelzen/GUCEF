/*
 *  AssetWorkbenchLib: the machine limits of the photobooth in the application configuration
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#include "AssetWorkbenchLib_CPhotoboothJob.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the application configuration says a photo may take of the machine, as the child "photobooth" of the section
 *  "AssetWorkbench": "maxRenderTile", "maxOutputSide", "maxTilesInFlight" and "stitchBudgetMiB". The choices of the user are in
 *  the preferences (CPhotoboothSettings), not here.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothLimits
{
    public:

    static const CORE::CString ConfigName;      /**< "photobooth" */

    UInt32 maxRenderTile;                       /**< 2048: the render tile size the probe starts with */
    UInt32 maxOutputSide;                       /**< 16384 */
    UInt32 maxTilesInFlight;                    /**< 2 */
    UInt32 stitchBudgetMiB;                     /**< 2048: the memory the picture of a photo may take */

    CPhotoboothLimits( void );

    /** Reads the child of the section; what is not there, or is 0, keeps its value */
    void Load( const CORE::CDataNode& section );

    void Save( CORE::CDataNode& section ) const;

    /** The limits that are part of the settings of a photo */
    void ApplyTo( CPhotoboothSettings& settings ) const;

    void ApplyTo( CPhotoboothJob& job ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H ? */
