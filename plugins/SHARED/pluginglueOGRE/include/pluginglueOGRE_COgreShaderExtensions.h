/*
 *  pluginglueOGRE: the sub render state factories that pluginglueOGRE adds to the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#include "OgreShaderPrerequisites.h"   /* forward declares Ogre::RTShader::ShaderGenerator and SubRenderStateFactory */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The one place where the sub render states of pluginglueOGRE are made known to Ogre's run time shader system.
 *  COgreRootSetup::StartShaderGenerator() calls Register() right after the shader generator was made and
 *  COgreRootSetup::StopShaderGenerator() calls Unregister() once the generator is gone.
 *
 *  Register() makes one factory object per sub render state (the list is made in CreateFactories(), in
 *  pluginglueOGRE_COgreShaderExtensions.cpp: a new sub render state adds one line there), adds each to the generator and
 *  keeps ownership. Unregister() takes the factories out of the generator, when it still exists, and deletes them. The
 *  generator destroys the sub render state instances through their factory while it goes, so the factories stay
 *  registered until the generator is destroyed: call Unregister() after ShaderGenerator::destroy().
 *
 *  Not thread safe: the shader generator is set up and torn down on the thread that runs the Ogre Root.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP COgreShaderExtensions
{
    public:

    /**
     *  Adds the factories to the generator. Does nothing and returns true when they are registered with this generator
     *  already. Returns false when a factory could not be added (a factory of the same type exists already): the factories
     *  that were added are removed again then.
     */
    static bool Register( Ogre::RTShader::ShaderGenerator& generator );

    /** Removes the factories from the generator they were added to, when that generator still exists, and deletes them */
    static void Unregister( void );

    /** True between a successful Register() and the next Unregister() */
    static bool IsRegistered( void );

    /** The number of factories that are registered */
    static size_t GetFactoryCount( void );

    private:

    COgreShaderExtensions( void );
    ~COgreShaderExtensions();
    COgreShaderExtensions( const COgreShaderExtensions& src );
    COgreShaderExtensions& operator=( const COgreShaderExtensions& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H ? */
