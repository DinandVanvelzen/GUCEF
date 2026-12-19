/*
 *  animpluginOGRE: reads a cooked data node document file (<name>.<kind>.<codec>) from memory or from an Ogre resource group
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The file form of the cooked runtime documents of gucefANIMATION (rig logic, cloth, hair): "<name>.<kind>.<codec>", the data node
 *  document that the Serialize() of the definition writes, stored with the data store codec named by the last extension of the file
 *  (a text or a binary codec). A name without a codec, with a last extension that no registered data store codec has, or of another
 *  kind than the wanted one is refused by name. The document is the loaded tree itself or its only unnamed child, as the codecs
 *  give it.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreDataNodeFile
{
    public:

    /** Reads the bytes of a file of the kind 'kind' ("guprig", "gupcloth", "guphair"); 'name' is the file name that states the codec. 'document' receives the document node */
    static bool Parse( const void* data, UInt32 size, const CORE::CString& name, const CORE::CString& kind, CORE::CDataNode& document, CORE::CString& problem );

    /** Reads the Ogre resource 'resourceName' of the resource group 'group' */
    static bool Load( const Ogre::String& resourceName, const Ogre::String& group, const CORE::CString& kind, CORE::CDataNode& document, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREDATANODEFILE_H ? */
