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

#ifndef GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H
#define GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#include "gucefANIMATION_CRigLogicDefinition.h"
#define GUCEF_ANIMATION_CRIGLOGICDEFINITION_H
#endif /* GUCEF_ANIMATION_CRIGLOGICDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#include "gucefANIMATION_CRigLogicPoseModifier.h"
#define GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CRIGLOGICPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

#include "OgrePrerequisites.h"

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/**
 *  Loads the rig logic of a facial rig that assetcookerOGRE cooked ("<name>.guprig.<codec>", the data node document of
 *  ANIMATION::CRigLogicDefinition::Serialize()) into the definition that ANIMATION::CRigLogicPoseModifier evaluates. The codec of a
 *  file is its last extension: the data store codec of that name (text or binary) reads the bytes. A name without a codec, with
 *  a last extension that no registered codec has, or of another kind than "guprig" is refused by name. The definition is read, checked
 *  (CRigLogicDefinition::IsValid()) and only then given to the modifier, before the modifier is bound.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP CRigLogicFile
{
    public:

    /** Reads the file form from memory; 'name' is the file name that states the codec */
    static bool Parse( const void* data, UInt32 size, const CORE::CString& name, ANIMATION::CRigLogicDefinition& definition, CORE::CString& problem );

    /** Reads the Ogre resource 'resourceName' of the resource group 'group' */
    static bool Load( const Ogre::String& resourceName, const Ogre::String& group, ANIMATION::CRigLogicDefinition& definition, CORE::CString& problem );

    /** Loads the resource and gives the definition to 'modifier' (SetDefinition()) */
    static bool LoadInto( const Ogre::String& resourceName, const Ogre::String& group, ANIMATION::CRigLogicPoseModifier& modifier, CORE::CString& problem );
};

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

#endif /* GUCEF_ANIMPLUGIN_OGRE_CRIGLOGICFILE_H ? */
