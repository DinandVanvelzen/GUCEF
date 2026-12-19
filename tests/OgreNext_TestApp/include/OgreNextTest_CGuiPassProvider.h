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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGUIPASSPROVIDER_H
#define GUCEF_OGRENEXT_TESTAPP_CGUIPASSPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Compositor/Pass/OgreCompositorPassProvider.h"

#include "OgreNextTest_CGuiMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The compositor pass provider: it makes the definitions and the passes of the custom id "gucef_gui".
 */
class CGuiPassProvider : public Ogre::CompositorPassProvider
{
    public:

    CGuiPassProvider( CGuiMaterial* material );

    virtual ~CGuiPassProvider();

    virtual Ogre::CompositorPassDef* addPassDef( Ogre::CompositorPassType passType            ,
                                                 Ogre::IdString customId                      ,
                                                 Ogre::CompositorTargetDef* parentTargetDef   ,
                                                 Ogre::CompositorNodeDef* parentNodeDef       ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::CompositorPass* addPass( const Ogre::CompositorPassDef* definition   ,
                                           Ogre::Camera* defaultCamera                 ,
                                           Ogre::CompositorNode* parentNode            ,
                                           const Ogre::RenderTargetViewDef* rtvDef     ,
                                           Ogre::SceneManager* sceneManager            ) GUCEF_VIRTUAL_OVERRIDE;

    /** The custom id of the pass */
    static Ogre::IdString GetCustomId( void );

    private:

    CGuiPassProvider( const CGuiPassProvider& src );
    CGuiPassProvider& operator=( const CGuiPassProvider& src );

    private:

    CGuiMaterial* m_material;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGUIPASSPROVIDER_H ? */
