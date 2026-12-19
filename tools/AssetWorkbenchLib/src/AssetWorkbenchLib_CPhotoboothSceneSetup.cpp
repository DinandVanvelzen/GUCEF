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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "AssetWorkbenchLib_CPhotoboothSceneSetup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 DegreesToRadians = 0.017453292519943295f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPhotoboothSceneSetup::ResolveLightRig( const CPhotoboothSettings& settings, const CWorkbenchPreferences* preferences, CStageLightRig& rig, CORE::CString& problem )
{GUCEF_TRACE;

    if ( settings.hasInlineLightRig )
    {
        rig = settings.inlineLightRig;
        return true;
    }
    const CStageLightRig* kept = GUCEF_NULL != preferences ? preferences->FindLightRig( settings.lightRigName ) : GUCEF_NULL;
    if ( GUCEF_NULL != kept )
    {
        rig = *kept;
        return true;
    }
    const Int32 seeded = CStageLightRig::FindSeededRig( settings.lightRigName );
    if ( seeded >= 0 && CStageLightRig::MakeSeeded( (UInt32) seeded, rig ) )
        return true;
    problem = "There is no light rig of the name \"" + settings.lightRigName + "\"";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothSceneSetup::ApplyCamera( const CPhotoboothSettings& settings, COrbitController& controller )
{GUCEF_TRACE;

    controller.SetFieldOfView( settings.cameraFieldOfView );
    controller.SetAspectRatio( (Float32) settings.width / (Float32) ( settings.height > 0 ? settings.height : 1 ) );
    controller.SetAngles( settings.cameraYaw * DegreesToRadians, -settings.cameraPitch * DegreesToRadians );
    if ( CPhotoboothSettings::CAMERAFRAME_KEEP == settings.cameraFrame )
    {
        controller.SetTarget( COrbitController::SVector3( settings.cameraTarget[ 0 ], settings.cameraTarget[ 1 ], settings.cameraTarget[ 2 ] ) );
        controller.SetDistance( settings.cameraDistance );
    }
    else
        controller.Frame();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothSceneSetup::StoreCamera( const COrbitController& controller, CPhotoboothSettings& settings )
{GUCEF_TRACE;

    settings.cameraFrame = CPhotoboothSettings::CAMERAFRAME_KEEP;
    settings.cameraTarget[ 0 ] = controller.GetTarget().x;
    settings.cameraTarget[ 1 ] = controller.GetTarget().y;
    settings.cameraTarget[ 2 ] = controller.GetTarget().z;
    settings.cameraYaw = controller.GetYaw() / DegreesToRadians;
    settings.cameraPitch = -controller.GetPitch() / DegreesToRadians;
    settings.cameraDistance = controller.GetDistance();
    settings.cameraFieldOfView = controller.GetFieldOfView();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothSceneSetup::ApplyModelTransform( const CPhotoboothSettings& settings, CIWorkbenchStage& stage, const COrbitController& controller )
{GUCEF_TRACE;

    const Float32 radius = controller.GetBoundsRadius();
    const Float32 offset[ 3 ] = { settings.modelOffset[ 0 ] * radius, settings.modelOffset[ 1 ] * radius, settings.modelOffset[ 2 ] * radius };
    const COrbitController::SVector3& centre = controller.GetBoundsCenter();
    const Float32 pivot[ 3 ] = { centre.x, centre.y, centre.z };
    stage.SetContentTransform( settings.modelRotation, offset, settings.modelScale, pivot );
}

/*-------------------------------------------------------------------------*/

Float32
CPhotoboothSceneSetup::GetOrthoHeight( const COrbitController& controller )
{GUCEF_TRACE;

    return 2.0f * controller.GetDistance() * tanf( 0.5f * controller.GetFieldOfView() * DegreesToRadians );
}

/*-------------------------------------------------------------------------*/

Float32
CPhotoboothSceneSetup::GetDistanceForOrthoHeight( const COrbitController& controller, Float32 orthoHeight )
{GUCEF_TRACE;

    const Float32 scale = 2.0f * tanf( 0.5f * controller.GetFieldOfView() * DegreesToRadians );
    return scale > 1e-6f ? orthoHeight / scale : controller.GetDistance();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
