/*
 *  AssetWorkbenchLib: the capture effects of a stage for the length of a capture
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

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTUREEFFECTSSCOPE_H
#define ASSETWORKBENCHLIB_CSTAGECAPTUREEFFECTSSCOPE_H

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

class CIWorkbenchStage;
class CIWorkbenchStageBackend;
class CIStageCaptureEffects;
class CSceneView;
class COrbitController;

/**
 *  The capture effects that a backend makes for a stage, given back to the backend when this object goes. A backend without effects
 *  makes none: every call answers false then.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageCaptureEffectsScope
{
    public:

    CStageCaptureEffectsScope( CIWorkbenchStageBackend& backend, CIWorkbenchStage& stage );

    ~CStageCaptureEffectsScope();

    /** See CIStageCaptureEffects::RunSceneParticles() */
    bool RunSceneParticles( CSceneView& scene );

    /** See CIStageCaptureEffects::ShowParticleScript() */
    bool ShowParticleScript( const CORE::CString& group, const CORE::CString& relativePath, COrbitController& controller );

    /** See CIStageCaptureEffects::ShowEffect() */
    bool ShowEffect( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& vfsPath, bool withSound, COrbitController& controller );

    private:

    CStageCaptureEffectsScope( const CStageCaptureEffectsScope& src );
    CStageCaptureEffectsScope& operator=( const CStageCaptureEffectsScope& src );

    private:

    CIWorkbenchStageBackend& m_backend;
    CIStageCaptureEffects* m_effects;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGECAPTUREEFFECTSSCOPE_H ? */
