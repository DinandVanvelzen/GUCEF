/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGUIPASS_H
#define GUCEF_OGRENEXT_TESTAPP_CGUIPASS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Compositor/Pass/OgreCompositorPass.h"

#include "OgreNextTest_CGuiPassDef.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  A custom compositor pass. It follows the order of the quad pass of OgreNext: resource transitions, the
 *  render pass descriptor made current, the delayed actions of the render system, then the drawing. The textures that
 *  the material samples get a transition to the texture layout.
 */
class CGuiPass : public Ogre::CompositorPass
{
    public:

    CGuiPass( const CGuiPassDef* definition, Ogre::CompositorNode* parentNode, const Ogre::RenderTargetViewDef* rtv );

    virtual ~CGuiPass();

    virtual void execute( const Ogre::Camera* lodCamera ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void analyzeBarriers( const bool bClearBarriers = true ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGuiPass( const CGuiPass& src );
    CGuiPass& operator=( const CGuiPass& src );

    private:

    const CGuiPassDef* m_definition;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGUIPASS_H ? */
