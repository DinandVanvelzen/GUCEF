/*
 *  AssetWorkbenchLib: a photo without a window: --photobooth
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCOMMANDLINE_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCOMMANDLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#include "AssetWorkbenchLib_CPhotoboothLimits.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#include "AssetWorkbenchLib_CWorkbenchPreferences.h"
#define ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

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
 *  What "--photobooth <settings.json> <model> [--photobooth-out <folder>] [--photobooth-result <result.json>]" does: reads the
 *  settings (CPhotoboothFiles, within the limits of the configuration), resolves the light rig (inline, of the preferences or
 *  built in), loads the model of a mount (a model of the disk gets a mount of its folder) into the stage of the capture, takes
 *  the photo and writes the result file (CPhotoboothResult::Save()). The exit code: 0 written, 3 failed, 2 the settings or
 *  their file are not valid.
 */
class CWorkbenchCapturePass;

class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothCommandLine
{
    public:

    static const Int32 ExitWritten = 0;
    static const Int32 ExitInvalid = 2;
    static const Int32 ExitFailed = 3;

    static const CORE::CString ModelMountPoint;     /**< "photobooth-model": the mount of the folder of a model of the disk */

    CORE::CString settingsFile;
    CORE::CString model;                            /**< a path of the mounts, or a file of the disk */
    CORE::CString outputFolder;                     /**< --photobooth-out: replaces "output.folder"; empty to keep it */
    CORE::CString resultFile;                       /**< --photobooth-result; empty for none */

    CPhotoboothCommandLine( void );

    bool IsAsked( void ) const;

    /**
     *  Takes the photo with the capture (initialized) and answers the exit code; 'result' says what came of it. The photo is taken
     *  with the capture when the settings name no cook target or the one of the capture; for another target the pass makes the
     *  hidden window and capture of that target's backend (and gives them back after the photo). Without a pass one is made for the
     *  call, with hidden windows that are no offscreen surface
     */
    Int32 Run( CAssetMounter& mounter, CAssetCapture& capture, const CWorkbenchPreferences& preferences, const CPhotoboothLimits& limits, CPhotoboothResult& result, CWorkbenchCapturePass* pass = GUCEF_NULL ) const;

    private:

    Int32 TakePhoto( CAssetMounter& mounter, CAssetCapture& capture, const CWorkbenchPreferences& preferences, const CPhotoboothLimits& limits, CPhotoboothResult& result, CWorkbenchCapturePass* pass ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCOMMANDLINE_H ? */
