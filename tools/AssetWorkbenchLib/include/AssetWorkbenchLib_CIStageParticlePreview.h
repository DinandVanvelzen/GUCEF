/*
 *  AssetWorkbenchLib: the particle preview of the workbench behind an interface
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

#ifndef ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#define ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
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
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIStageScene;

/**
 *  Plays the particle systems of a scene file or of the templates of a particle script, driven by the time line of the workbench
 *  instead of the frame time of the engine: the systems run in exact steps with a seeded random sequence per system, and
 *  SetTime() shows the same state as playing up to that time. Made by CIStageEffectsFeature::CreateParticlePreview() for one stage.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageParticlePreview
{
    public:

    virtual ~CIStageParticlePreview();

    /** Parses one particle script (once per group) and gives the names of the templates it defines */
    virtual bool ReadParticleScript( const CORE::CString& groupName, const CORE::CString& fileName, CORE::CString::StringVector& templates ) = 0;

    /** Takes over the particle systems of a scene that is loaded in the stage; the number found */
    virtual UInt32 CollectFromScene( CIStageScene& scene ) = 0;

    /** Makes a system of every template in the content of the stage, side by side along X; the number made (destroyed by Clear()) */
    virtual UInt32 CreateFromTemplates( const CORE::CString::StringVector& templates ) = 0;

    /** Forgets the systems; those CreateFromTemplates() made are destroyed */
    virtual void Clear( void ) = 0;

    virtual UInt32 GetSystemCount( void ) const = 0;

    /** The particles alive in all systems */
    virtual UInt32 GetParticleCount( void ) const = 0;

    /** A length for the time line: the longest emission cycle plus lifetime of the systems, at least a second */
    virtual UInt32 GetLengthInMs( void ) const = 0;

    virtual void SetPlaying( bool playing ) = 0;
    virtual bool IsPlaying( void ) const = 0;

    /** Clears the systems, starts their emitters again and applies their prewarm */
    virtual void Restart( void ) = 0;

    /** Restart() and run up to the time */
    virtual void SetTime( Float32 seconds ) = 0;

    /** Runs the systems on by the time */
    virtual void Advance( Float32 seconds ) = 0;

    virtual Float32 GetTime( void ) const = 0;

    /** The box of the particles of all systems in the world; false while they have none */
    virtual bool GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const = 0;

    /**
     *  Runs the systems for 'seconds' in steps of a quarter of a second, adds the box of the particles at every step to what was seen
     *  (see GetBoundingBox()), and puts the time back where it was. For the camera to know how far an effect reaches before it plays
     */
    virtual void ObserveRun( Float32 seconds ) = 0;

    /** Whether ObserveRun() ran for the systems that are there */
    virtual bool HasObservedRun( void ) const = 0;

    /**
     *  The box that the systems filled while they were looked at (every call and every Advance() adds what the particles are
     *  now), for the camera to frame. A box with no side bigger than 'minimumSize' (a system that has not run yet, or that
     *  has no particles) is made 'minimumSize' wide around its middle, so that there is always something sensible to frame.
     *  False when no system has a box yet and none can be told from the emitters
     */
    virtual bool GetBoundingBox( COrbitController::SVector3& minimum, COrbitController::SVector3& maximum, Float32 minimumSize ) const = 0;

    /** "Particles": the number of systems and particles, and per system the template, the quota and the particles alive */
    virtual void WriteInspectorData( CORE::CDataNode& root ) const = 0;

    protected:

    CIStageParticlePreview( void );

    private:

    CIStageParticlePreview( const CIStageParticlePreview& src );
    CIStageParticlePreview& operator=( const CIStageParticlePreview& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H ? */
