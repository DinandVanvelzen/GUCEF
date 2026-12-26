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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CExposureSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CSubsurfaceSchemeSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHeightFogSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CSkyAmbientSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CSkyReflectionSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CCloudShadowSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACEFACTORY_H
#include "pluginglueOGRE_CGupTerrainSurfaceFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CBakedLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CTransformSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CMaterialGraphSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CPbrLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CVirtualTextureSampleSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVIRTUALTEXTURESAMPLESUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CImpostorSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CGucefSkinningSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHairRibbonSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHairLightingSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHairBakedSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRBAKEDSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHdrColourSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CVertexColourSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CSurfaceFactorSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CTwoSidedSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CParticleInstanceSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H ? */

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

/** The factory of every sub render state of pluginglueOGRE */
CExposureSubRenderStateFactory g_exposureFactory;
CSubsurfaceSchemeSubRenderStateFactory g_subsurfaceSchemeFactory;
CHeightFogSubRenderStateFactory g_heightFogFactory;
CSkyAmbientSubRenderStateFactory g_skyAmbientFactory;
CSkyReflectionSubRenderStateFactory g_skyReflectionFactory;
CCloudShadowSubRenderStateFactory g_cloudShadowFactory;
CGupTerrainSurfaceFactory g_terrainSurfaceFactory;
CBakedLightingSubRenderStateFactory g_bakedLightingFactory;
CTransformSubRenderStateFactory g_transformFactory;
CMaterialGraphSubRenderStateFactory g_materialGraphFactory;
CPbrLightingSubRenderStateFactory g_pbrLightingFactory;
CVirtualTextureSampleSubRenderStateFactory g_virtualTextureSampleFactory;
CImpostorSubRenderStateFactory g_impostorFactory;
CGucefSkinningSubRenderStateFactory g_gucefSkinningFactory;
CHairRibbonSubRenderStateFactory g_hairRibbonFactory;
CHdrColourSubRenderStateFactory g_hdrColourFactory;
CVertexColourSubRenderStateFactory g_vertexColourFactory;
CSurfaceFactorSubRenderStateFactory g_surfaceFactorFactory;
CTwoSidedSubRenderStateFactory g_twoSidedFactory;
CParticleInstanceSubRenderStateFactory g_particleInstanceFactory;
CHairLightingSubRenderStateFactory g_hairLightingFactory;
CHairBakedSubRenderStateFactory g_hairBakedFactory;

/*-------------------------------------------------------------------------*/

/**
 *  Lists the factories of every sub render state of pluginglueOGRE. A new sub render state adds a file static factory
 *  above and one line here:
 *      factories.push_back( &g_myFactory );
 */
void
CreateFactories( TFactoryVector& factories )
{GUCEF_TRACE;

    factories.push_back( &g_exposureFactory );
    factories.push_back( &g_subsurfaceSchemeFactory );
    factories.push_back( &g_heightFogFactory );
    factories.push_back( &g_skyAmbientFactory );
    factories.push_back( &g_skyReflectionFactory );
    factories.push_back( &g_cloudShadowFactory );
    factories.push_back( &g_terrainSurfaceFactory );
    factories.push_back( &g_bakedLightingFactory );
    factories.push_back( &g_transformFactory );
    factories.push_back( &g_materialGraphFactory );
    factories.push_back( &g_pbrLightingFactory );
    factories.push_back( &g_virtualTextureSampleFactory );
    factories.push_back( &g_impostorFactory );
    factories.push_back( &g_gucefSkinningFactory );
    factories.push_back( &g_hairRibbonFactory );
    factories.push_back( &g_hdrColourFactory );
    factories.push_back( &g_vertexColourFactory );
    factories.push_back( &g_surfaceFactorFactory );
    factories.push_back( &g_twoSidedFactory );
    factories.push_back( &g_particleInstanceFactory );
    factories.push_back( &g_hairLightingFactory );
    factories.push_back( &g_hairBakedFactory );
}

/*-------------------------------------------------------------------------*/

/**
 *  Forgets the factories. Without a generator the sub render states it made are gone with it: what a factory still lists
 *  is released, so the file static factories are empty when the module unloads.
 */
void
DeleteFactories( TFactoryVector& factories )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
    {
        for ( size_t i=0; i<factories.size(); ++i )
            factories[ i ]->destroyAllInstances();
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

    // GUCEF_Skinning reads the blend data of the vertices on the GPU: Ogre must not remove it from the vertex data it keeps for skeletal entities
    CGucefSkinningSubRenderStateFactory::KeepBlendDataOnGpu();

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
