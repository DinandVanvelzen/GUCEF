/*
 *  AssetWorkbenchLib: the preparation of the surface for weight painting, on a thread of a pool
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

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTPREPAREJOB_H
#define ASSETWORKBENCHLIB_CWEIGHTPAINTPREPAREJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#include "AssetWorkbenchLib_CIAssetLoadJob.h"
#define ASSETWORKBENCHLIB_CIASSETLOADJOB_H
#endif /* ASSETWORKBENCHLIB_CIASSETLOADJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#include "AssetWorkbenchLib_CWeightPaintSurface.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H ? */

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
 *  Builds a CWeightPaintSurface (weld, hierarchy and edge graph) whose geometry was captured, on a thread of a pool, as a job of a
 *  CAssetLoader: on a mesh with many triangles it takes long enough to be shown.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWeightPaintPrepareJob : public CIAssetLoadJob
{
    public:

    /** Takes the surface: it is deleted with the job unless TakeSurface() took it back */
    explicit CWeightPaintPrepareJob( CWeightPaintSurface* surface );
    virtual ~CWeightPaintPrepareJob() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE;
    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** After it ended: the built surface (the caller owns it), NULL when it failed or was taken */
    CWeightPaintSurface* TakeSurface( void );

    /** How long Prepare() took */
    Float64 GetDurationInMs( void ) const;

    private:

    CWeightPaintPrepareJob( const CWeightPaintPrepareJob& src );
    CWeightPaintPrepareJob& operator=( const CWeightPaintPrepareJob& src );

    private:

    CWeightPaintSurface* m_surface;
    CORE::CString m_problem;
    Float64 m_durationInMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTPREPAREJOB_H ? */
