/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreStringInterface.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#include "OgrePlugin_GucefParticleFX_ogreline.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A parameter of an affector or renderer of the plugin through a getter and a setter of its text */
template< class T >
class CTParameter : public Ogre::ParamCommand
{
    public:

    typedef Ogre::String (*TGetter)( const T& affector );
    typedef void (*TSetter)( T& affector, const Ogre::String& value );

    CTParameter( TGetter getter, TSetter setter )
        : m_getter( getter )
        , m_setter( setter )
    {
    }

    virtual Ogre::String doGet( const void* target ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_getter( *static_cast< const T* >( target ) );
    }

    virtual void doSet( void* target, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_setter( *static_cast< T* >( target ), value );
    }

    private:

    TGetter m_getter;
    TSetter m_setter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */
