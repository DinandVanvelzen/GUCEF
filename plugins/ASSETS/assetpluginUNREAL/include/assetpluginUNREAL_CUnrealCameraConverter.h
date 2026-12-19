/*
 *  assetpluginUNREAL: Converts camera components to cameras of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a CameraComponent or CineCameraComponent into a CAssetCamera on a child node "<component>.camera" of the node of the
 *  component. The camera of the engine looks along +X of its component, the camera of the scene along its forward axis (-Y): the camera node
 *  is turned a quarter turn about Z, as the node of a light is. Distances stay in the units of the engine (centimetres); the normaliser
 *  scales them.
 *
 *  CameraComponent: FieldOfView is the horizontal field of view in degrees (default 90), AspectRatio (1.777778), bConstrainAspectRatio
 *  (false), ProjectionMode and OrthoWidth (512). CineCameraComponent: the horizontal field of view follows from the focal length
 *  (CurrentFocalLength, default 35) and the width of the filmback, 2 atan( width / ( 2 focal length ) ); a filmback that the package
 *  does not store follows from the horizontal field of view that the component stores (CurrentHorizontalFOV), else from the default of the
 *  release (GetDefaultFilmback); the aspect ratio is constrained by default.
 *  The near clip plane is the engine default of 10; the far plane is infinite.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealCameraConverter
{
    public:

    /** The near clip distance of the engine in its units */
    static const Float32 DefaultNearClip;

    /** The camera and its node are added to the scene; the node of the camera */
    static UInt32 AddCamera( const CUnrealObjectProperties& component, const CORE::CString& className, bool isUe5, Int32 ue4Version, UInt32 componentNode, ASSETCONVERTER::CAssetScene& scene );

    /**
     *  The film back of a cine camera that stores none, in millimetres: 23.76 x 13.365 from package version 518 on and in Unreal Engine 5,
     *  36 x 20.25 for version 517 (both read from stored fields of view of packages of those versions), 24.89 x 18.67 below (no package of
     *  that age was available).
     */
    static void GetDefaultFilmback( bool isUe5, Int32 ue4Version, Float64& width, Float64& height );

    /** Whether the class is a camera component the converter reads */
    static bool IsCameraComponentClass( const CORE::CString& className );

    private:
    CUnrealCameraConverter( void );     /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H ? */
