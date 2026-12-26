/*
 *  AssetWorkbenchLib: brings a stage into the frames of a motion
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMOTIONSTAGE_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMOTIONSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFRAMING_H
#include "AssetWorkbenchLib_CPhotoboothFraming.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFRAMING_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFRAMING_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#include "AssetWorkbenchLib_CPhotoboothMotion.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#include "AssetWorkbenchLib_CStageLightRig.h"
#define ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H
#endif /* ASSETWORKBENCHLIB_CSTAGELIGHTRIG_H ? */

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

class CIWorkbenchStage;
class CModelView;
class CPhotoboothSettings;

/**
 *  Shows the frames of a motion (CPhotoboothMotion) in a stage: the content turns and moves about one pivot, the clip of the model is
 *  put at its times and the lights go round. Begin() finds the camera that sees every frame of every direction and puts it in
 *  the stage; it does not move after that, so that the pivot is at the same place of every picture. Apply() shows a frame, in any
 *  order and as often as wanted. End() gives the content, the clip and the lights back as they were; the camera is that of who
 *  uses the stage. On the thread of the renderer.
 *
 *  The framing takes the vertices of the model with the poses of its skeleton, or the bounds of the content when there is no model
 *  view. What morph targets push out of that is not looked at: the free border of the framing (CPhotoboothMotion::fill) has room
 *  for it.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothMotionStage
{
    public:

    /** The stage has to outlive this */
    explicit CPhotoboothMotionStage( CIWorkbenchStage& stage );

    ~CPhotoboothMotionStage();

    /**
     *  The content of the stage as it is now is the content at rest. 'model' is the view of the model that the stage shows, which has to
     *  outlive the motion, or NULL for other content (a clip needs it). Fills in the frames of the motion of the settings
     *  and the camera that was found: with an automatic camera the target and the distance, a camera that is kept stays as it is.
     *  False with the reason, and the stage is as it was
     */
    bool Begin( CModelView* model, CPhotoboothSettings& settings, CORE::CString& problem );

    /** Shows a frame of a direction */
    void Apply( UInt32 frame, UInt32 direction );

    void End( void );

    /** Between Begin() and End() */
    bool IsActive( void ) const;

    /** Where the pivot is in the picture: 0 to 1 from the left and from the top; false when it is behind the camera */
    bool GetPivot( Float32& x, Float32& y ) const;

    /** The angles about x, y and z that CIWorkbenchStage::SetContentTransform() makes this rotation from */
    static void ToStageAngles( const MATH::CTQuaternion< Float32 >& rotation, Float32 degrees[ 3 ] );

    private:

    CPhotoboothMotionStage( const CPhotoboothMotionStage& src );
    CPhotoboothMotionStage& operator=( const CPhotoboothMotionStage& src );

    typedef MATH::CTVector3D< Float32 > TVector;
    typedef GUCEF::vector< TVector > TPointVector;

    /** The corners of the box around what a joint moves, in the space of the bind pose */
    class SJointBox
    {
        public:

        UInt32 joint;
        TVector minimum;
        TVector maximum;
        bool used;

        SJointBox( void ) : joint( 0 ), minimum(), maximum(), used( false ) {}
    };
    typedef GUCEF::vector< SJointBox > TJointBoxVector;

    bool SelectClip( CORE::CString& problem );
    void CollectModel( void );
    void CollectBounds( void );

    /** The points of the content in its present pose, in the space of the content node */
    void GetPoints( TPointVector& points ) const;

    /** Where the content is in a pose: the rotation and the position of the content node */
    void GetPlacement( const CPhotoboothMotion::SPose& pose, MATH::CTQuaternion< Float32 >& rotation, TVector& position ) const;

    /** Shows the clip at a time. A clip that loops shows its start at the time of its length: the end is the last moment before it */
    void ShowClipTime( UInt32 timeMs );

    void SetPlacement( const MATH::CTQuaternion< Float32 >& rotation, const TVector& position );

    /** Adds the points of every frame and direction to the framing */
    void AddMotion( CPhotoboothFraming& framing );

    private:

    CIWorkbenchStage& m_stage;
    CModelView* m_model;                            /**< not owned */
    CPhotoboothMotion m_motion;
    MATH::CTTransform3D< Float32 > m_rest;          /**< of the content node */
    CStageLightRig m_rig;                           /**< at rest */
    TPointVector m_points;                          /**< of what no joint moves */
    TJointBoxVector m_jointBoxes;
    TVector m_pivot;                                /**< in the world, at rest */
    Float32 m_radius;                               /**< of the content at rest: the unit of the offsets */
    Float32 m_yaw;
    Int32 m_restClip;
    UInt32 m_restClipTimeMs;
    UInt32 m_clipLengthMs;
    bool m_clipSelected;
    Float32 m_pivotX;
    Float32 m_pivotY;
    bool m_hasPivot;
    bool m_active;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMOTIONSTAGE_H ? */
