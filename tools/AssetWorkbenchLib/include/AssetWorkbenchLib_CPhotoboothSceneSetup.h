/*
 *  AssetWorkbenchLib: brings a stage into the state the settings of a photo describe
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#include "AssetWorkbenchLib_CWorkbenchPreferences.h"
#define ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H ? */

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
 *  CPhotoboothCapture photographs the stage as it is: these bring the camera, the model transform, the light rig and the
 *  projection of the stage into the state of settings, for the photobooth of the window, the console and the command line,
 *  and read the camera back into settings so that a shot can be repeated.
 *
 *  The camera of settings: degrees, yaw as COrbitController turns, a negative pitch looks down on the model.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothSceneSetup
{
    public:

    /**
     *  The rig of the settings: the inline one, else the rig of the name in the preferences (may be NULL), else the built-in rig
     *  of that name. False with the reason
     */
    static bool ResolveLightRig( const CPhotoboothSettings& settings, const CWorkbenchPreferences* preferences, CStageLightRig& rig, CORE::CString& problem );

    /**
     *  Applies "camera" to the controller: the field of view and the angles, and with "keep" the target and the distance, with
     *  "auto" the framing of the bounds of the controller for the aspect of the photo. The aspect of the controller is that of
     *  the photo afterwards
     */
    static void ApplyCamera( const CPhotoboothSettings& settings, COrbitController& controller );

    /** Writes the camera of the controller into the settings, as "keep" */
    static void StoreCamera( const COrbitController& controller, CPhotoboothSettings& settings );

    /** Applies "model" to the content of the stage: about the centre of the bounds of the controller, the offset in bounds radii */
    static void ApplyModelTransform( const CPhotoboothSettings& settings, CIWorkbenchStage& stage, const COrbitController& controller );

    /** The height of the window of the orthographic projection at the distance of the controller */
    static Float32 GetOrthoHeight( const COrbitController& controller );

    /** The distance at which the orthographic window has this height */
    static Float32 GetDistanceForOrthoHeight( const COrbitController& controller, Float32 orthoHeight );

    private:

    CPhotoboothSceneSetup( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H ? */
