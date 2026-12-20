/*
 *  AssetWorkbenchStageOGRENEXT: the pass listener of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEVIEWLISTENER_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEVIEWLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Compositor/OgreCompositorWorkspaceListener.h>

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

class COgreNextWorkbenchStage;

/**
 *  Tells a stage that the scene pass of one of its views is about to draw: the identifier of the pass definition is the number of
 *  the view plus one, 0 is a pass that belongs to no view. The stage turns the lights that follow the camera to that view.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageViewListener : public Ogre::CompositorWorkspaceListener
{
    public:

    explicit COgreNextStageViewListener( COgreNextWorkbenchStage& stage );

    virtual ~COgreNextStageViewListener();

    /** Called when the workspace is about to draw: a stage in wireframe draws its content as lines from here on */
    virtual void workspacePreUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE;

    /** Called when the workspace has drawn: the content has its own macroblocks again */
    virtual void workspacePosUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE;

    /** Called when a pass is about to execute, before it collects what it draws */
    virtual void passPreExecute( Ogre::CompositorPass* pass ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextStageViewListener( const COgreNextStageViewListener& src );
    COgreNextStageViewListener& operator=( const COgreNextStageViewListener& src );

    private:

    COgreNextWorkbenchStage& m_stage;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEVIEWLISTENER_H ? */
