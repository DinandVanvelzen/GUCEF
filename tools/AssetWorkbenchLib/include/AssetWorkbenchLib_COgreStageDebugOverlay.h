/*
 *  AssetWorkbenchLib: a debug draw list drawn by the Ogre 1.x debug draw renderer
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

#ifndef ASSETWORKBENCHLIB_COGRESTAGEDEBUGOVERLAY_H
#define ASSETWORKBENCHLIB_COGRESTAGEDEBUGOVERLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#include "pluginglueOGRE_COgreDebugDrawRenderer.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#define ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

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
 *  The debug overlay of the Ogre 1.x stage: a COgreDebugDrawRenderer below a scene node of the stage. The visibility kind applies to
 *  the objects of the layers that the renderer made, also to those it makes at a later Render(). The stage is told that its picture
 *  changed after every call that changes what the overlay draws.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP COgreStageDebugOverlay : public CIStageDebugOverlay
{
    public:

    explicit COgreStageDebugOverlay( CIWorkbenchStage& stage );

    virtual ~COgreStageDebugOverlay() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the scene node below 'parentNode' (the root node for NULL); false without a scene manager or when already made */
    bool Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode );

    /** Takes what the overlay drew out of the scene; the overlay draws nothing after it */
    void Shutdown( void );

    bool IsInitialized( void ) const;

    virtual bool Render( const GEOMETRY::CDebugDrawList& list ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Clear( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetXRayEnabled( bool enabled ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetLayerXRayAlpha( UInt8 layer, Float32 alpha ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetRenderQueueGroup( UInt8 group ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisibilityKind( EStageVisibilityKind kind ) GUCEF_VIRTUAL_OVERRIDE;

    /** The renderer behind the overlay */
    PLUGINGLUE::OGRE::COgreDebugDrawRenderer& GetRenderer( void );

    private:

    COgreStageDebugOverlay( const COgreStageDebugOverlay& src );
    COgreStageDebugOverlay& operator=( const COgreStageDebugOverlay& src );

    void ApplyVisibilityKind( void );

    private:

    CIWorkbenchStage& m_stage;
    PLUGINGLUE::OGRE::COgreDebugDrawRenderer m_renderer;
    EStageVisibilityKind m_kind;
    bool m_hasKind;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_COGRESTAGEDEBUGOVERLAY_H ? */
