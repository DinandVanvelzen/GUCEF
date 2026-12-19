/*
 *  AssetConverterLib: A camera of a scene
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

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#define ASSETCONVERTERLIB_CASSETCAMERA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A camera of a scene. A camera looks along the forward axis of the scene with the up axis of the scene as up, as a light does.
 *  The horizontal field of view is the primary value; the vertical one follows from the aspect of the viewport unless the aspect
 *  ratio is constrained. Physical values (focal length, sensor size, aperture, focus distance) are kept when the source has them.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetCamera
{
    public:

    enum EProjection
    {
        PROJECTION_PERSPECTIVE = 0,
        PROJECTION_ORTHOGRAPHIC
    };

    CORE::CString name;
    EProjection projection;
    Float32 horizontalFov;              /**< radians; the vertical one follows from the viewport aspect unless constrained */
    Float32 aspectRatio;                /**< width / height; used when constrainAspectRatio */
    bool constrainAspectRatio;
    Float32 nearClip;                   /**< scene units */
    Float32 farClip;                    /**< scene units; 0 = infinite */
    Float32 orthoWidth;                 /**< scene units */
    Float32 focalLength;                /**< millimetres; 0 = not a physical camera */
    Float32 sensorWidth;                /**< millimetres */
    Float32 sensorHeight;               /**< millimetres */
    Float32 aperture;                   /**< f-stop, 0 = none */
    Float32 focusDistance;              /**< scene units, 0 = none */
    CORE::CDataNode extras;             /**< the data of the source that has no field of its own */

    CAssetCamera( void );

    /** The vertical field of view in radians for a viewport aspect: 2 atan( tan( horizontalFov / 2 ) / aspect ); the horizontal value for an aspect that is not above 0 */
    Float32 GetVerticalFov( Float32 viewportAspect ) const;

    /** The horizontal field of view in radians for a vertical one at an aspect (width / height): 2 atan( tan( v / 2 ) * aspect ) */
    static Float32 GetHorizontalFovFromVertical( Float32 verticalFov, Float32 aspect );

    /** The field of view in radians over a film or sensor extent for a focal length (same unit): 2 atan( extent / ( 2 focalLength ) ); 0 for a focal length that is not above 0 */
    static Float32 GetFovFromFocalLength( Float32 focalLength, Float32 extent );

    /** Multiplies the distance valued fields (clip distances, ortho width, focus distance) */
    void ScaleDistances( Float32 scale );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */
