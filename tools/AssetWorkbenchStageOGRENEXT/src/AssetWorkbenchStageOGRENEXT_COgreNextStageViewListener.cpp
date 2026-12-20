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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <Compositor/Pass/OgreCompositorPass.h>
#include <Compositor/Pass/OgreCompositorPassDef.h>

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageViewListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageViewListener::COgreNextStageViewListener( COgreNextWorkbenchStage& stage )
    : Ogre::CompositorWorkspaceListener()
    , m_stage( stage )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageViewListener::~COgreNextStageViewListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextStageViewListener::workspacePreUpdate( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    m_stage.OnWorkspaceDrawing();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageViewListener::workspacePosUpdate( Ogre::CompositorWorkspace* workspace )
{GUCEF_TRACE;

    m_stage.OnWorkspaceDrawn();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageViewListener::passPreExecute( Ogre::CompositorPass* pass )
{GUCEF_TRACE;

    if ( GUCEF_NULL == pass || Ogre::PASS_SCENE != pass->getType() )
        return;
    const UInt32 identifier = (UInt32) pass->getDefinition()->mIdentifier;
    if ( identifier > 0 )
        m_stage.OnViewPassStarting( identifier - 1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
