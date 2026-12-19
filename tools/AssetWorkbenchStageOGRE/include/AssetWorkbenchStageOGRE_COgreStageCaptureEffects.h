/*
 *  AssetWorkbenchStageOGRE: the particles and effects of the Ogre 1.x line in a capture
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTUREEFFECTS_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTUREEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#include "AssetWorkbenchLib_CIStageCaptureEffects.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {
class CIWorkbenchStage;
class CSceneView;
class COrbitController;
class CAudioPreview;
}
namespace ASSETWORKBENCHSTAGEOGRE {

class COgreStageParticlePreview;
class COgreStageEffectPreview;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The particle systems and effects that a capture of the Ogre 1.x line runs before it draws: those of a scene, a particle script
 *  or an effect file. They live as long as this object does, so they are in the picture. Every call answers false when the stage
 *  is not a stage of the Ogre 1.x line.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageCaptureEffects : public ASSETWORKBENCH::CIStageCaptureEffects
{
    public:

    explicit COgreStageCaptureEffects( ASSETWORKBENCH::CIWorkbenchStage& stage );

    virtual ~COgreStageCaptureEffects() GUCEF_VIRTUAL_OVERRIDE;

    /** Runs the particle systems of a loaded scene for a while; false when it has none */
    virtual bool RunSceneParticles( ASSETWORKBENCH::CSceneView& scene ) GUCEF_VIRTUAL_OVERRIDE;

    /** Creates the particle templates of a script of a resource group and runs them for a while; the controller frames them. False when it makes none */
    virtual bool ShowParticleScript( const CORE::CString& group, const CORE::CString& relativePath, ASSETWORKBENCH::COrbitController& controller ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Loads the effect file of the mounts, plays the first effect of it to the step with the most particles of its first seconds,
     *  and lets the controller frame the particles. A special effect plays its sounds on the null audio driver
     */
    virtual bool ShowEffect( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& vfsPath, bool withSound, ASSETWORKBENCH::COrbitController& controller ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageCaptureEffects( const COgreStageCaptureEffects& src );
    COgreStageCaptureEffects& operator=( const COgreStageCaptureEffects& src );

    private:

    ASSETWORKBENCH::CIWorkbenchStage& m_stage;
    COgreStageParticlePreview* m_particles;
    ASSETWORKBENCH::CAudioPreview* m_audio;         /**< made before the effect preview, which stops its sounds when it goes */
    COgreStageEffectPreview* m_effect;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTUREEFFECTS_H ? */
