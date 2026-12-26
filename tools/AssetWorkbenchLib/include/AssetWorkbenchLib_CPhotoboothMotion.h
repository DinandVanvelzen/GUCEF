/*
 *  AssetWorkbenchLib: the motion of the content of an animated photo, as data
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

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
 *  What moves between the pictures of an animated photo, and how: a number of frames, each seen from a number of directions. It
 *  is data and arithmetic only, Evaluate() says for a frame and a direction what has to be shown; CPhotoboothMotionStage brings
 *  a stage into that state.
 *
 *  The kinds:
 *    - none: a still, the settings are those of one picture;
 *    - clip: an animation of the model, from 'startMs' to 'endMs' (0: the end of the clip);
 *    - turntable: the content turns 'degrees' about its vertical axis, which leans 'axisTilt' degrees. A turntable that loops
 *      makes whole turns;
 *    - sway: the content rolls to both sides about the horizontal axis towards the viewer, at most 'degrees';
 *    - drift: the content moves to 'offset' and past where it started to the opposite side, and comes back;
 *    - lightSweep: the content stands still and the lights turn about it to both sides, at most 'degrees'.
 *
 *  Time: frame f of N is at the part f/N of a motion that loops, so that a frame N would be frame 0 again, and at f/(N-1) of
 *  one that does not, which begins and ends with the first and the last frame. 'phase' (0 to 1) moves the start of a loop.
 *
 *  Directions: direction d of D has the content turned d * 360/D degrees about the vertical axis (counter clockwise seen from
 *  above) before the motion, so every direction moves alike as the viewer sees it. The camera never moves.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothMotion : public CORE::CIConfigurable
{
    public:

    static const UInt32 MaxFrames = 1024;
    static const UInt32 MaxDirections = 64;
    static const UInt32 MaxPictures = 4096;             /**< frames times directions */
    static const UInt32 MaxFrameDurationMs = 60000;

    static const CORE::CString ConfigSectionName;       /**< "motion" */

    enum EKind
    {
        KIND_NONE = 0       ,
        KIND_CLIP           ,
        KIND_TURNTABLE      ,
        KIND_SWAY           ,
        KIND_DRIFT          ,
        KIND_LIGHT_SWEEP    ,
        KIND_COUNT
    };

    /** The point the content turns about; it is at the same place of every picture */
    enum EPivot
    {
        PIVOT_CENTRE = 0    ,   /**< the middle of the bounds of the content at rest */
        PIVOT_ORIGIN            /**< the origin of the content: the ground point of a character */
    };

    /** What a frame of a direction shows, relative to the content at rest */
    class SPose
    {
        public:

        MATH::CTQuaternion< Float32 > rotation;     /**< about the pivot, in world axes */
        MATH::CTVector3D< Float32 > offset;         /**< along the world axes, in radii of the bounds of the content */
        UInt32 clipTimeMs;                          /**< of the clip, KIND_CLIP only */
        Float32 lightAzimuthDegrees;                /**< added to the azimuth of every light of the rig */

        SPose( void ) : rotation(), offset(), clipTimeMs( 0 ), lightAzimuthDegrees( 0.0f ) {}
    };

    EKind kind;
    CORE::CString name;                 /**< the name of the animation in the files; empty: that of the clip or of the kind */
    CORE::CString clip;                 /**< the clip of the model; empty: the one that is selected, or the first */
    UInt32 startMs;
    UInt32 endMs;                       /**< 0: the end of the clip */
    Float32 degrees;
    Float32 axisTilt;                   /**< degrees the axis of the turntable leans */
    Float32 axisTiltTowards;            /**< where to, degrees: 0 towards the viewer, 90 to the right of the picture */
    Float32 offset[ 3 ];                /**< of a drift, in radii of the bounds: to the right, up and towards the viewer */
    UInt32 frames;                      /**< 0, for a clip only: as many as its length has at the frame rate */
    Float32 framesPerSecond;
    UInt32 frameDurationMs;             /**< of every frame; 0: it follows from framesPerSecond */
    UInt32 directions;
    Float32 phase;                      /**< 0 to 1, of a motion that loops */
    bool loop;
    EPivot pivot;
    Float32 fill;                       /**< the part of the picture the framing over the whole motion fills, above 0 to 1 */

    CPhotoboothMotion( void );

    virtual ~CPhotoboothMotion();

    /** Makes it a motion of the kind, with the angle and the pivot that suit the kind; a clip has as many frames as its length gives */
    void SetKind( EKind newKind );

    /** "none", "clip", "turntable", "sway", "drift" or "lightSweep" */
    static const char* GetKindName( EKind kind );

    static bool TryGetKind( const CORE::CString& name, EKind& kind );

    /** Whether there is a motion: false for a still */
    bool IsAnimated( void ) const;

    /** The name of the animation: 'name', else that of the clip, else that of the kind */
    CORE::CString GetOutputName( void ) const;

    bool IsValid( CORE::CString& reason ) const;

    /**
     *  Fills in what depends on the length of the clip: the end, and the number of frames when it is 0. Nothing changes for the
     *  other kinds. False with the reason when the range is not one of the clip or gives too many frames
     */
    bool Resolve( UInt32 clipLengthMs, CORE::CString& problem );

    /** Frames times directions */
    UInt32 GetPictureCount( void ) const;

    /** The part of the motion a frame is at: 0 to below 1 for a loop, 0 to 1 otherwise. Frames past the last start again in a loop */
    Float64 GetTimeOfFrame( UInt32 frame ) const;

    /**
     *  How long a frame is shown. With a frame rate the frames end at the rounded multiples of its period, so that whole numbers
     *  of milliseconds add up to the length of the animation
     */
    UInt32 GetFrameDurationInMs( UInt32 frame ) const;

    UInt32 GetTotalDurationInMs( void ) const;

    /** What a frame shows in a direction; 'viewYaw' is the yaw of the camera in radians (COrbitController::GetYaw()) */
    void Evaluate( UInt32 frame, UInt32 direction, Float32 viewYaw, SPose& pose ) const;

    /** Writes the motion as the child ConfigSectionName of 'tree' */
    virtual bool SaveConfig( CORE::CDataNode& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    /** LoadConfig() that says why it refused */
    bool Load( const CORE::CDataNode& tree, CORE::CString& reason );

    /** Reads the child ConfigSectionName of 'tree'; without that child there is no motion. False, and nothing changes, when it is not valid */
    virtual bool LoadConfig( const CORE::CDataNode& tree ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMOTION_H ? */
