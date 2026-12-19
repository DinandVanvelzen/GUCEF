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

#ifndef GUCEF_OGRENEXT_TESTAPP_CGUIPASSDEF_H
#define GUCEF_OGRENEXT_TESTAPP_CGUIPASSDEF_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Compositor/Pass/OgreCompositorPassDef.h"

#include "OgreNextTest_CGuiMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The definition of the custom compositor pass that draws a table of draw commands with a CGuiMaterial. The load actions
 *  of the base class decide what the pass does with the target: Load is used for all of them, and Clear for the
 *  case that shows what a Clear does when the pass descriptor is begun again.
 */
class CGuiPassDef : public Ogre::CompositorPassDef
{
    public:

    CGuiPassDef( Ogre::CompositorTargetDef* parentTargetDef, CGuiMaterial* material );

    virtual ~CGuiPassDef();

    CGuiMaterial* GetMaterial( void ) const;

    /** The table of commands the pass draws each frame. The table stays owned by the caller and must outlive the frames */
    void SetCommands( const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands );

    const SGuiDrawCommand* GetCommands( void ) const;

    GUCEF::UInt32 GetNumCommands( void ) const;

    private:

    CGuiPassDef( const CGuiPassDef& src );
    CGuiPassDef& operator=( const CGuiPassDef& src );

    private:

    CGuiMaterial* m_material;
    const SGuiDrawCommand* m_commands;
    GUCEF::UInt32 m_numCommands;
};

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_CGUIPASSDEF_H ? */
