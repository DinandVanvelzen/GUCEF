/*
 *  animpluginOGRE: loads a cooked rig logic file (.guprig.<codec>) and binds it to the rig logic pose modifier of an entity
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


#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#include "animpluginOGRE_COgreDataNodeFile.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H ? */

#include "animpluginOGRE_CRigLogicFile.h"

namespace GUCEF {
namespace ANIMPLUGINOGRE {

bool
CRigLogicFile::Parse( const void* data, UInt32 size, const CORE::CString& name, ANIMATION::CRigLogicDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !COgreDataNodeFile::Parse( data, size, name, ANIMATION::CRigLogicDefinition::FileExtension, document, problem ) )
        return false;
    ANIMATION::CRigLogicDefinition loadedDefinition;
    if ( !loadedDefinition.Deserialize( document, problem ) )
    {
        problem = "the rig logic file \"" + name + "\" cannot be read: " + problem;
        return false;
    }
    definition = loadedDefinition;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicFile::Load( const Ogre::String& resourceName, const Ogre::String& group, ANIMATION::CRigLogicDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !COgreDataNodeFile::Load( resourceName, group, ANIMATION::CRigLogicDefinition::FileExtension, document, problem ) )
        return false;
    ANIMATION::CRigLogicDefinition loadedDefinition;
    if ( !loadedDefinition.Deserialize( document, problem ) )
    {
        problem = "the rig logic resource \"" + CORE::CString( resourceName.c_str() ) + "\" cannot be read: " + problem;
        return false;
    }
    definition = loadedDefinition;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLogicFile::LoadInto( const Ogre::String& resourceName, const Ogre::String& group, ANIMATION::CRigLogicPoseModifier& modifier, CORE::CString& problem )
{GUCEF_TRACE;

    ANIMATION::CRigLogicDefinition definition;
    return Load( resourceName, group, definition, problem ) && modifier.SetDefinition( definition, problem );
}

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */
