/*
 *  AssetWorkbenchLib: the particle systems and effects that a capture runs before it draws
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

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#define ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

class CSceneView;
class COrbitController;

/**
 *  The particle systems and effects that a capture of a backend runs before it draws: those of a scene, a particle script or an
 *  effect file. They live as long as this object does, so they are in the picture. Made by CIWorkbenchStageBackend::CreateCaptureEffects()
 *  for a stage of that backend and given back to it. Every call answers false when the backend cannot show that.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageCaptureEffects
{
    public:

    virtual ~CIStageCaptureEffects();

    /** Runs the particle systems of a loaded scene for a while; false when it has none */
    virtual bool RunSceneParticles( CSceneView& scene ) = 0;

    /** Creates the particle templates of a script of a resource group and runs them for a while; the controller frames them. False when it makes none */
    virtual bool ShowParticleScript( const CORE::CString& group, const CORE::CString& relativePath, COrbitController& controller ) = 0;

    /**
     *  Loads the effect file of the mounts, plays the first effect of it to the step with the most particles of its first seconds,
     *  and lets the controller frame the particles. A special effect plays its sounds on the null audio driver
     */
    virtual bool ShowEffect( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& vfsPath, bool withSound, COrbitController& controller ) = 0;

    protected:

    CIStageCaptureEffects( void );

    private:

    CIStageCaptureEffects( const CIStageCaptureEffects& src );
    CIStageCaptureEffects& operator=( const CIStageCaptureEffects& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H ? */
