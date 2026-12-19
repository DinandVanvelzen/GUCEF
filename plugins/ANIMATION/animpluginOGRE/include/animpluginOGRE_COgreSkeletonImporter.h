/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#include "animpluginOGRE_ogreV1.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREV1_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns an Ogre 1.x skeleton (OgreV1Names::TOgreV1Skeleton) into a CSkeletonDefinition: the bones in the order of their handles (the definition makes
 *  it parent-first where Ogre is not), their names and parents, the initial position, orientation and scale of every
 *  bone as its bind local, and the inverse bind matrix of the binding pose Ogre keeps per bone. The id of the
 *  definition is the name of the skeleton resource.
 *
 *  Ogre and gucefANIMATION use the same handedness, units of the scene and local transforms relative to the parent
 *  bone, so no conversion of space is needed. Works on any skeleton of that kind, also on a skeleton instance of Ogre 1.x, without a
 *  render system.
 */
class GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP COgreSkeletonImporter
{
    public:

    typedef ANIMATION::CSkeletonDefinition::TUInt32Vector TUInt32Vector;

    /**
     *  Fills 'out' from the skeleton; false (and 'error' says why) for a skeleton without bones or a definition the
     *  builder refuses. 'handleToBone' receives per Ogre bone handle the index of the bone in the definition
     */
    static bool Import( const OgreV1Names::TOgreV1Skeleton& skeleton    ,
                        ANIMATION::CSkeletonDefinition& out             ,
                        TUInt32Vector* handleToBone = GUCEF_NULL        ,
                        CORE::CString* error = GUCEF_NULL               );

    private:

    COgreSkeletonImporter( void );      /**< not implemented: the class has static members only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */
