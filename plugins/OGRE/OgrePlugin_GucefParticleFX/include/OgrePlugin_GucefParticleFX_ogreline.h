/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, drag and vortex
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
  #include "OgreNextPlugin_GucefParticleFX_macros.h"
  #define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
  #endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

  #include "OgreVector3.h"
  #include "OgreParticleIterator.h"
#else
  #ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
  #include "OgrePlugin_GucefParticleFX_macros.h"
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
  #endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

  #include "OgreVector.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The export macro of the classes that both plugins compile from the sources of OgrePlugin_GucefParticleFX: the one
 *  of the plugin that is being built.
 */
#undef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP
#else
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/**
 *  Stores a colour (an Ogre::ColourValue) in a particle: Ogre 1.x keeps the colour of a particle as packed bytes,
 *  Ogre-Next as an Ogre::ColourValue.
 */
#undef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_SET_PARTICLE_COLOUR
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_SET_PARTICLE_COLOUR( particle, colour ) ( particle )->mColour = ( colour )
#else
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_SET_PARTICLE_COLOUR( particle, colour ) ( particle )->mColour = ( colour ).getAsBYTE()
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/**
 *  Runs the statement that follows for every active particle of a particle system, with the particle in the pointer
 *  variable named by the first argument. Ogre 1.x hands out the active particles as a vector, Ogre-Next as a
 *  ParticleIterator. The statement can be a block. The macro opens one loop, so it is not nested inside itself.
 */
#undef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )                          \
      for ( Ogre::ParticleIterator gucefParticleIterator = ( system )->_getIterator(); !gucefParticleIterator.end(); ) \
          if ( Ogre::Particle* particle = gucefParticleIterator.getNext() )
#else
  #define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_FOR_EACH_ACTIVE_PARTICLE( particle, system )                          \
      for ( Ogre::Particle* particle : ( system )->_getActiveParticles() )
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H ? */
