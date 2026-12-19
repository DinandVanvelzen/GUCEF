/*
 *  AssetWorkbenchLib: the pose and the projection of the camera of one view of a stage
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

#ifndef ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#define ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#define ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H ? */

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

/** The pose and the projection of the camera of one view of a stage, as a backend reports them (CIWorkbenchStage::GetViewCamera()) */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageCameraState
{
    public:

    /** The origin, no turn, a perspective projection; the field of view, the height of the orthographic window and the clip distances are 0 until a backend fills them */
    CStageCameraState( void );

    const MATH::CTVector3D< Float32 >& GetPosition( void ) const;
    void SetPosition( const MATH::CTVector3D< Float32 >& position );

    const MATH::CTQuaternion< Float32 >& GetOrientation( void ) const;
    void SetOrientation( const MATH::CTQuaternion< Float32 >& orientation );

    CWorkbenchViewLayout::EProjection GetProjection( void ) const;
    void SetProjection( CWorkbenchViewLayout::EProjection projection );

    /** The vertical field of view in degrees; of a perspective projection */
    Float32 GetFieldOfViewDegrees( void ) const;
    void SetFieldOfViewDegrees( Float32 degrees );

    /** The height of the window of an orthographic projection in units of the scene */
    Float32 GetOrthoHeight( void ) const;
    void SetOrthoHeight( Float32 height );

    Float32 GetNearClip( void ) const;
    void SetNearClip( Float32 distance );

    Float32 GetFarClip( void ) const;
    void SetFarClip( Float32 distance );

    bool operator==( const CStageCameraState& other ) const;
    bool operator!=( const CStageCameraState& other ) const;

    private:

    MATH::CTVector3D< Float32 > m_position;
    MATH::CTQuaternion< Float32 > m_orientation;
    CWorkbenchViewLayout::EProjection m_projection;
    Float32 m_fieldOfViewDegrees;
    Float32 m_orthoHeight;
    Float32 m_nearClip;
    Float32 m_farClip;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H ? */
