/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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


#ifndef GUCEF_LIGHTBAKE_CLIGHTBAKER_H
#define GUCEF_LIGHTBAKE_CLIGHTBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESCENE_H
#include "gucefLIGHTBAKE_CBakeScene.h"
#define GUCEF_LIGHTBAKE_CBAKESCENE_H
#endif /* GUCEF_LIGHTBAKE_CBAKESCENE_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#include "gucefLIGHTBAKE_CBakeSettings.h"
#define GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#endif /* GUCEF_LIGHTBAKE_CBAKESETTINGS_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKERESULT_H
#include "gucefLIGHTBAKE_CBakeResult.h"
#define GUCEF_LIGHTBAKE_CBAKERESULT_H
#endif /* GUCEF_LIGHTBAKE_CBAKERESULT_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H
#include "gucefLIGHTBAKE_CBakedProbeField.h"
#define GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H
#endif /* GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H
#include "gucefLIGHTBAKE_CBakedReflectionProbe.h"
#define GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H
#endif /* GUCEF_LIGHTBAKE_CBAKEDREFLECTIONPROBE_H ? */

#ifndef GUCEF_LIGHTBAKE_CIBAKEPROGRESSLISTENER_H
#include "gucefLIGHTBAKE_CIBakeProgressListener.h"
#define GUCEF_LIGHTBAKE_CIBAKEPROGRESSLISTENER_H
#endif /* GUCEF_LIGHTBAKE_CIBAKEPROGRESSLISTENER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CBakeGeometry;
class CPathTracer;

/**
 *  Orchestrates the bakes of a scene on the thread pool of the task manager: the lightmaps (atlas, rasterisation,
 *  path tracing, denoising, dilation), the light probe grid and the reflection probes.
 *
 *  - The scene must outlive the baker. The scene geometry is prepared once and used by all three bakes.
 *  - RequestCancel can be called from any thread; a running bake stops at the next texel, probe or cube row and
 *    returns false. Call ResetCancel before the next bake.
 *  - The progress listener is called from the thread that runs the bake, per stage and page.
 *  - Deterministic: the same scene, settings and seed give the same results, whatever the thread count.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CLightBaker
{
    public:

    CLightBaker( const CBakeScene& scene, const CBakeSettings& settings );
    ~CLightBaker();

    void SetProgressListener( CIBakeProgressListener* listener );

    void RequestCancel( void );
    void ResetCancel( void );
    bool IsCancelRequested( void ) const;

    /**
     *  Bakes the lightmaps of the lightmapped meshes. A scene without lightmapped triangles gives an empty result
     *  and true. False on an invalid scene, a failed atlas or a cancelled bake (the result then holds what was done and
     *  IsCancelled is set when it was cancelled).
     */
    bool BakeLightmaps( CBakeResult& result );

    /** Bakes the light probe grid over the bounds of the scene */
    bool BakeProbes( CBakedProbeField& field );

    /** Bakes a reflection probe per position */
    bool BakeReflectionProbes( const GUCEF::vector< TVector3 >& positions, IMAGE::CCubemapPrefilter::TConvention convention,
                               GUCEF::vector< CBakedReflectionProbe >& probes );

    private:

    CLightBaker( const CLightBaker& src );
    CLightBaker& operator=( const CLightBaker& src );

    bool EnsureTracer( void );
    void ReportProgress( TBakeStage stage, Float32 fraction ) const;

    const CBakeScene& m_scene;
    CBakeSettings m_settings;
    CBakeGeometry* m_geometry;
    CPathTracer* m_tracer;
    CIBakeProgressListener* m_listener;
    MT::CTAtomic< bool > m_cancelFlag;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CLIGHTBAKER_H ? */
