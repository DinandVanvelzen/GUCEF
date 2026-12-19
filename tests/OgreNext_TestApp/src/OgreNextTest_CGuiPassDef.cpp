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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_CGuiPassDef.h"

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

CGuiPassDef::CGuiPassDef( Ogre::CompositorTargetDef* parentTargetDef, CGuiMaterial* material )
    : Ogre::CompositorPassDef( Ogre::PASS_CUSTOM, parentTargetDef )
    , m_material( material )
    , m_commands( GUCEF_NULL )
    , m_numCommands( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiPassDef::~CGuiPassDef()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiMaterial*
CGuiPassDef::GetMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CGuiPassDef::SetCommands( const SGuiDrawCommand* commands, GUCEF::UInt32 numCommands )
{GUCEF_TRACE;

    m_commands = commands;
    m_numCommands = numCommands;
}

/*-------------------------------------------------------------------------*/

const SGuiDrawCommand*
CGuiPassDef::GetCommands( void ) const
{GUCEF_TRACE;

    return m_commands;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
CGuiPassDef::GetNumCommands( void ) const
{GUCEF_TRACE;

    return m_numCommands;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
