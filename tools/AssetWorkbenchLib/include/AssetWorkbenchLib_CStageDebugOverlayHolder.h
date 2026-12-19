/*
 *  AssetWorkbenchLib: the debug overlay of a stage that a tool draws with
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

#ifndef ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#define ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#define ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H ? */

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
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The debug overlay a tool draws its draw list with. The overlay is made on the stage when the first list is drawn, and again
 *  when the stage let go of it (a stage that was shut down and started again). The settings (the x-ray alpha of a layer, the
 *  visibility kind, the content space) are kept and applied to each overlay that is made. The stage must outlive the holder.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageDebugOverlayHolder
{
    public:

    /** 'inContentSpace': the points of the lists are in the space of the content node of the stage, else in the world */
    CStageDebugOverlayHolder( CIWorkbenchStage& stage, const CORE::CString& name, bool inContentSpace );

    ~CStageDebugOverlayHolder();

    /** The x-ray alpha of one layer */
    void SetLayerXRayAlpha( UInt8 layer, Float32 alpha );

    /** What the views and the pictures of the stage leave out of the drawing: STAGEVISIBILITY_OVERLAY unless it is set */
    void SetVisibilityKind( EStageVisibilityKind kind );

    /** Shows the list (and the overlay, which is made when needed); false when the stage cannot draw it */
    bool Draw( const GEOMETRY::CDebugDrawList& list );

    /** Empties the overlay when there is one */
    void Clear( void );

    /** Gives the overlay back to the stage */
    void Release( void );

    /** Whether an overlay is made now */
    bool IsMade( void ) const;

    /** The overlay of the stage; NULL while none is made */
    CIStageDebugOverlay* GetOverlay( void ) const;

    private:

    CStageDebugOverlayHolder( const CStageDebugOverlayHolder& src );
    CStageDebugOverlayHolder& operator=( const CStageDebugOverlayHolder& src );

    bool Make( void );

    private:

    CIWorkbenchStage& m_stage;
    CORE::CString m_name;
    bool m_inContentSpace;
    CIStageDebugOverlay* m_overlay;
    Float32 m_layerAlpha[ GEOMETRY::CDebugDrawList::LayerCount ];   /**< negative: not set */
    EStageVisibilityKind m_kind;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H ? */
