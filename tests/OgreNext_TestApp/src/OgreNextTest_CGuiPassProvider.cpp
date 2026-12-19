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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreException.h"
#include "OgreMemoryAllocatorConfig.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_CGuiPassDef.h"
#include "OgreNextTest_CGuiPass.h"
#include "OgreNextTest_CGuiPassProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiPassProvider::CGuiPassProvider( CGuiMaterial* material )
    : Ogre::CompositorPassProvider()
    , m_material( material )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiPassProvider::~CGuiPassProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Ogre::IdString
CGuiPassProvider::GetCustomId( void )
{GUCEF_TRACE;

    return Ogre::IdString( "gucef_gui" );
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorPassDef*
CGuiPassProvider::addPassDef( Ogre::CompositorPassType passType            ,
                              Ogre::IdString customId                      ,
                              Ogre::CompositorTargetDef* parentTargetDef   ,
                              Ogre::CompositorNodeDef* parentNodeDef       )
{GUCEF_TRACE;

    if ( Ogre::PASS_CUSTOM == passType && GetCustomId() == customId )
        return OGRE_NEW CGuiPassDef( parentTargetDef, m_material );

    OGRE_EXCEPT( Ogre::Exception::ERR_ITEM_NOT_FOUND, "CGuiPassProvider: unknown custom pass id", "CGuiPassProvider::addPassDef" );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorPass*
CGuiPassProvider::addPass( const Ogre::CompositorPassDef* definition   ,
                           Ogre::Camera* defaultCamera                 ,
                           Ogre::CompositorNode* parentNode            ,
                           const Ogre::RenderTargetViewDef* rtvDef     ,
                           Ogre::SceneManager* sceneManager            )
{GUCEF_TRACE;

    const CGuiPassDef* guiDefinition = dynamic_cast< const CGuiPassDef* >( definition );
    if ( GUCEF_NULL == guiDefinition )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_ITEM_NOT_FOUND, "CGuiPassProvider: the definition is not a GUI pass definition", "CGuiPassProvider::addPass" );
        return GUCEF_NULL;
    }
    return OGRE_NEW CGuiPass( guiDefinition, parentNode, rtvDef );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
