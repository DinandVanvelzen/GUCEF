/*
 *  AssetWorkbenchStageOGRENEXT: the debug overlay of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEBUGOVERLAY_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEBUGOVERLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H
#include "pluginglueOGRENEXT_COgreNextDebugDrawRenderer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#define ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEBUGOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws a GEOMETRY::CDebugDrawList in a stage through the debug draw renderer of the OgreNext plugin glue: segments, triangles
 *  and spheres with alpha, and in two passes for the primitives with the x-ray flag. Rendering a list that fits in what the
 *  overlay has allocated, in a frame other than the one of the last Render(), allocates nothing.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageDebugOverlay : public ASSETWORKBENCH::CIStageDebugOverlay
{
    public:

    explicit COgreNextStageDebugOverlay( ASSETWORKBENCH::CIWorkbenchStage& stage );

    virtual ~COgreNextStageDebugOverlay() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the scene node below 'parentNode' (the root node for NULL); false without a scene manager, without HlmsUnlit or when already made */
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

    /** The visibility flags of the objects of the overlay are the bits of the kind; they apply to what the overlay draws after the call as well */
    virtual void SetVisibilityKind( ASSETWORKBENCH::EStageVisibilityKind kind ) GUCEF_VIRTUAL_OVERRIDE;

    /** The renderer behind the overlay */
    PLUGINGLUE::OGRENEXT::COgreNextDebugDrawRenderer& GetRenderer( void );

    private:

    COgreNextStageDebugOverlay( const COgreNextStageDebugOverlay& src );
    COgreNextStageDebugOverlay& operator=( const COgreNextStageDebugOverlay& src );

    void ApplyVisibilityKind( void );

    private:

    ASSETWORKBENCH::CIWorkbenchStage& m_stage;
    PLUGINGLUE::OGRENEXT::COgreNextDebugDrawRenderer m_renderer;
    ASSETWORKBENCH::EStageVisibilityKind m_kind;
    bool m_hasKind;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEBUGOVERLAY_H ? */
