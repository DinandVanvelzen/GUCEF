/*
 *  AssetWorkbenchLib: a debug draw list that a stage draws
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

#ifndef ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#define ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#include "AssetWorkbenchLib_EStageVisibilityKind.h"
#define ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#endif /* ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H ? */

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
namespace GEOMETRY {
class CDebugDrawList;
}

namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws a GEOMETRY::CDebugDrawList in a stage: segments, triangles and spheres with alpha, and in two passes for the primitives
 *  with the x-ray flag. Rendering a list that fits in what the overlay has allocates nothing.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageDebugOverlay
{
    public:

    virtual ~CIStageDebugOverlay();

    /** Replaces what is drawn with the content of the list; false when the overlay cannot draw */
    virtual bool Render( const GEOMETRY::CDebugDrawList& list ) = 0;

    virtual void Clear( void ) = 0;

    virtual void SetVisible( bool visible ) = 0;

    /** Whether the parts behind something are drawn, with the x-ray alpha */
    virtual void SetXRayEnabled( bool enabled ) = 0;

    /** The x-ray alpha of one layer; a negative value gives the common one back */
    virtual void SetLayerXRayAlpha( UInt8 layer, Float32 alpha ) = 0;

    virtual void SetRenderQueueGroup( UInt8 group ) = 0;

    /** What the views and the pictures of the stage leave out: STAGEVISIBILITY_OVERLAY unless it is set */
    virtual void SetVisibilityKind( EStageVisibilityKind kind ) = 0;

    protected:

    CIStageDebugOverlay( void );

    private:

    CIStageDebugOverlay( const CIStageDebugOverlay& src );
    CIStageDebugOverlay& operator=( const CIStageDebugOverlay& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H ? */
