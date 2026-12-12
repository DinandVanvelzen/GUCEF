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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreException.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderSubRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#include "pluginglueOGRE_COgreShaderExtensions.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADEREXTENSIONS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< Ogre::RTShader::SubRenderStateFactory* > TFactoryVector;

TFactoryVector g_factories;
Ogre::RTShader::ShaderGenerator* g_generator = GUCEF_NULL;

/*-------------------------------------------------------------------------*/

/**
 *  Makes the factory objects of every sub render state of pluginglueOGRE. A new sub render state adds one line here:
 *      factories.push_back( new CMySubRenderStateFactory() );
 */
void
CreateFactories( TFactoryVector& factories )
{GUCEF_TRACE;

    (void) factories;
}

/*-------------------------------------------------------------------------*/

void
DeleteFactories( TFactoryVector& factories )
{GUCEF_TRACE;

    for ( size_t i=0; i<factories.size(); ++i )
    {
        delete factories[ i ];
    }
    factories.clear();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
COgreShaderExtensions::Register( Ogre::RTShader::ShaderGenerator& generator )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_generator )
    {
        if ( g_generator == &generator )
            return true;

        // registered with a generator that is gone or another one: start over with this one
        Unregister();
    }

    TFactoryVector factories;
    TFactoryVector added;
    try
    {
        CreateFactories( factories );
        for ( size_t i=0; i<factories.size(); ++i )
        {
            generator.addSubRenderStateFactory( factories[ i ] );
            added.push_back( factories[ i ] );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreShaderExtensions: A sub render state factory could not be added to the shader generator: "
            << e.getFullDescription() );
        for ( size_t i=0; i<added.size(); ++i )
            generator.removeSubRenderStateFactory( added[ i ] );
        DeleteFactories( factories );
        return false;
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreShaderExtensions: Unknown exception while adding the sub render state factories to the shader generator" );
        for ( size_t i=0; i<added.size(); ++i )
            generator.removeSubRenderStateFactory( added[ i ] );
        DeleteFactories( factories );
        return false;
    }

    g_factories = factories;
    g_generator = &generator;
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "COgreShaderExtensions: Registered " << (UInt32) g_factories.size() << " sub render state factories" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreShaderExtensions::Unregister( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_generator )
        return;

    // only a generator that is still the one we registered with can be asked to forget the factories: a generator that
    // was destroyed has taken them along already
    if ( g_generator == Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
    {
        try
        {
            for ( size_t i=0; i<g_factories.size(); ++i )
                g_generator->removeSubRenderStateFactory( g_factories[ i ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreShaderExtensions: Exception while removing the sub render state factories: " << e.getFullDescription() );
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreShaderExtensions: Unknown exception while removing the sub render state factories" );
        }
    }
    g_generator = GUCEF_NULL;
    DeleteFactories( g_factories );
}

/*-------------------------------------------------------------------------*/

bool
COgreShaderExtensions::IsRegistered( void )
{GUCEF_TRACE;

    return GUCEF_NULL != g_generator;
}

/*-------------------------------------------------------------------------*/

size_t
COgreShaderExtensions::GetFactoryCount( void )
{GUCEF_TRACE;

    return g_factories.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
