/*
 *  AssetWorkbenchStageOGRE: plays the Ogre particle systems of what the workbench shows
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#include "AssetWorkbenchStageOGRE_ogreline.h"
#define ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_OGRELINE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchLib_CIStageParticlePreview.h"
#define ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class ParticleSystem;
class SceneNode;
}

namespace GUCEF {
namespace ASSETWORKBENCH {
class CIWorkbenchStage;
}
}

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Plays the Ogre particle systems below a scene node (those a DotScene made) or of the templates of a particle script,
 *  driven by the workbench's time line instead of Ogre's frame time, with the stepping of the effect player
 *  (TStageLineParticleStepping): their speed factor is 0, and Advance() runs their updates in exact steps of
 *  1/60 s with a seeded random sequence per system, keeping the remainder for the next call. SetTime() clears the systems,
 *  starts their emitters again, applies the prewarm (the "particlePrewarm" user data the cooker writes on the node) and
 *  runs them up to the time, so a scrub shows the same state as playing up to that time. Needs the ParticleFX plugin of
 *  Ogre for the emitters and affectors of the scripts.
 */
class ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP COgreStageParticlePreview : public ASSETWORKBENCH::CIStageParticlePreview
{
    public:

    COgreStageParticlePreview( void );

    /** The stage whose content the systems are made in (not owned); the scene of the stage need not exist yet */
    explicit COgreStageParticlePreview( ASSETWORKBENCH::CIWorkbenchStage* stage );

    virtual ~COgreStageParticlePreview() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Parses the material scripts and the particle scripts of the folder of a file of a resource group (each file once
     *  per group), when that folder has a particle script: a cooked scene needs both before it is loaded. The number of
     *  particle scripts parsed.
     */
    static UInt32 ParseScriptsNear( const CORE::CString& groupName, const CORE::CString& fileName );

    /**
     *  Parses the material scripts of the folder of a file of a resource group (each file once per group): the meshes of a
     *  cooked scene name the materials of the script next to it. The number of material scripts of the folder. The work is that of
     *  CStageEffectLine::LoadMaterialScriptsNear().
     */
    static UInt32 ParseMaterialsNear( const CORE::CString& groupName, const CORE::CString& fileName );

    /**
     *  Removes the templates that the particle scripts of a resource group name: a template of a name can be made once, so a group whose
     *  scripts were parsed before can be initialised again after this
     */
    static void RemoveTemplatesOf( const CORE::CString& groupName );

    /**
     *  Parses the material scripts among cooked files (VFS paths) by their names below the root of the resource group they are
     *  found by (each file once per group): the meshes of a cooked scene name the materials of those scripts, which need not be
     *  in the folder of the scene. The number of scripts. The work is that of CStageEffectLine::LoadCookedMaterialScripts().
     */
    static UInt32 ParseCookedMaterials( const CORE::CString& groupName, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files );

    /** Parses one particle script (once per group) and gives the names of the templates it defines */
    virtual bool ReadParticleScript( const CORE::CString& groupName, const CORE::CString& fileName, CORE::CString::StringVector& templates ) GUCEF_VIRTUAL_OVERRIDE;

    /** Parses one particle script (once per group) and gives the names of the templates it defines */
    static bool ParseParticleScript( const CORE::CString& groupName, const CORE::CString& fileName, CORE::CString::StringVector& templates );

    /** Takes over the particle systems of a scene that is loaded in the stage; the number found */
    virtual UInt32 CollectFromScene( ASSETWORKBENCH::CIStageScene& scene ) GUCEF_VIRTUAL_OVERRIDE;

    /** Makes a system of every template in the content of the stage, side by side along X; the number made (destroyed by Clear()) */
    virtual UInt32 CreateFromTemplates( const CORE::CString::StringVector& templates ) GUCEF_VIRTUAL_OVERRIDE;

    /** Forgets the systems; those CreateFromTemplates() made are destroyed */
    virtual void Clear( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetSystemCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The particles alive in all systems */
    virtual UInt32 GetParticleCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A length for the time line: the longest emission cycle plus lifetime of the systems, at least a second */
    virtual UInt32 GetLengthInMs( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetPlaying( bool playing ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsPlaying( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Clears the systems, starts their emitters again and applies their prewarm */
    virtual void Restart( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Restart() and run up to the time */
    virtual void SetTime( Float32 seconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** Runs the systems on by the time */
    virtual void Advance( Float32 seconds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Float32 GetTime( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the particles of all systems in the world; false while they have none */
    virtual bool GetBoundingSphere( ASSETWORKBENCH::COrbitController::SVector3& center, Float32& radius ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Runs the systems for 'seconds' in steps of a quarter of a second, adds the box of the particles at every step to what was seen
     *  (see GetBoundingBox()), and puts the time back where it was. For the camera to know how far an effect reaches before it plays
     */
    virtual void ObserveRun( Float32 seconds ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether ObserveRun() ran for the systems that are there */
    virtual bool HasObservedRun( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The box that the systems filled while they were looked at (every call and every Advance() adds what the particles are
     *  now), for the camera to frame. A box with no side bigger than 'minimumSize' (a system that has not run yet, or that
     *  has no particles) is made 'minimumSize' wide around its middle, so that there is always something sensible to frame.
     *  False when no system has a box yet and none can be told from the emitters
     */
    virtual bool GetBoundingBox( ASSETWORKBENCH::COrbitController::SVector3& minimum, ASSETWORKBENCH::COrbitController::SVector3& maximum, Float32 minimumSize ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "Particles": the number of systems and particles, and per system the template, the quota and the particles alive */
    virtual void WriteInspectorData( CORE::CDataNode& root ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageParticlePreview( const COgreStageParticlePreview& src );
    COgreStageParticlePreview& operator=( const COgreStageParticlePreview& src );

    void CollectBelow( Ogre::SceneNode* node );

    /** Adds the box of the particles as they are now to what was seen */
    void Observe( void ) const;

    class SSystem
    {
        public:

        Ogre::ParticleSystem* system;
        Float32 prewarm;
        bool owned;
        TStageLineParticleStepping::SState stepping;

        SSystem( void )
            : system( GUCEF_NULL )
            , prewarm( 0.0f )
            , owned( false )
            , stepping()
        {}
    };
    typedef GUCEF::vector< SSystem > TSystemVector;

    TStageLineWorkbenchStage* m_stage;
    TSystemVector m_systems;
    GUCEF::vector< Ogre::SceneNode* > m_ownedNodes;
    Ogre::SceneManager* m_ownedSceneManager;
    Float32 m_time;
    bool m_playing;
    bool m_observedRun;
    mutable bool m_hasObserved;
    mutable Float32 m_observed[ 6 ];     /**< minimum x, y, z and maximum x, y, z of what the particles reached */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H ? */
