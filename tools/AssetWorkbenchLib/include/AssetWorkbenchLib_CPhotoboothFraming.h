/*
 *  AssetWorkbenchLib: the camera that holds a whole motion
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFRAMING_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFRAMING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  Finds the one camera that shows everything that moves through an animated photo: AddPoint() is given the points of the content
 *  in every pose of every direction, Solve() places the camera, with the angles and the lens it was made with, as near as it can
 *  be with all points in the given part of the picture, and with what they cover in the middle of it. The camera is exact, not
 *  searched for: with the angles fixed, each side of the view gives one bound for its place.
 *
 *  Only what decides is kept of the points, there can be any number of them.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothFraming
{
    public:

    typedef COrbitController::SVector3 TVector;

    /** The angles in radians as COrbitController has them, the vertical field of view in degrees, width over height, and the part of the picture to fill */
    CPhotoboothFraming( Float32 yaw, Float32 pitch, Float32 fieldOfViewDegrees, Float32 aspect, bool orthographic, Float32 fill );

    void AddPoint( const TVector& point );

    UInt32 GetPointCount( void ) const;

    /** The box along the axes of the world around all points; false without a point */
    bool GetBounds( TVector& minimum, TVector& maximum ) const;

    /**
     *  The target and the distance of the camera (for COrbitController). False without a point. For the orthographic projection
     *  the distance is the one that gives the height of the view, 2 * distance * tan( field of view / 2 )
     */
    bool Solve( TVector& target, Float32& distance ) const;

    /**
     *  Where a point falls in the picture of a camera with these angles: 0 to 1 from the left and from the top, inside the
     *  picture. False for a point that is not before the camera
     */
    bool Project( const TVector& point, const TVector& target, Float32 distance, Float32& x, Float32& y ) const;

    private:

    /** The coordinates of a point along the axes of the view: to the right, up and away from the viewer */
    void ToView( const TVector& point, Float64& x, Float64& y, Float64& z ) const;

    private:

    Float64 m_right[ 3 ];
    Float64 m_up[ 3 ];
    Float64 m_forward[ 3 ];
    Float64 m_tangentX;             /**< of half of the field of view, for the whole picture */
    Float64 m_tangentY;
    bool m_orthographic;
    Float64 m_fill;
    UInt32 m_pointCount;
    TVector m_minimum;
    TVector m_maximum;
    Float64 m_viewMinimum[ 3 ];
    Float64 m_viewMaximum[ 3 ];
    Float64 m_left;                 /**< the smallest x + z * tangent: the plane of the left side is behind it */
    Float64 m_rightSide;            /**< the largest x - z * tangent */
    Float64 m_bottom;
    Float64 m_top;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFRAMING_H ? */
