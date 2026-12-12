/*
 *  pluginglueOGRE: draws the sky: atmosphere, gradient, cube, equirectangular and procedural kinds, clouds, sun disc and stars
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

#include "OgreRenderQueue.h"

#include "OgreRenderOperation.h"

#include "OgreMatrix4.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#include "pluginglueOGRE_CAtmosphereLuts.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CSkyRenderable::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefSky";
    return movableType;
}

/*-------------------------------------------------------------------------*/

CSkyRenderable::CSkyRenderable( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_resourceGroup()
    , m_sky()
    , m_luts( GUCEF_NULL )
    , m_time( 0.0f )
    , m_material()
    , m_bounds()
    , m_created( false )
{GUCEF_TRACE;

    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
    setRenderQueueGroup( (Ogre::uint8) Ogre::RENDER_QUEUE_SKIES_EARLY );
}

/*-------------------------------------------------------------------------*/

CSkyRenderable::~CSkyRenderable()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::Create( const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSkyRenderable::Create: not implemented yet (WS21e1)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::SetSky( const CSceneLookDefinition::SSky& sky, CAtmosphereLuts* luts, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSkyRenderable::SetSky: not implemented yet (WS21e1)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetSunDirection( const Float32 direction[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_sunDirection[ i ] = direction[ i ];
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::SetTime( Float32 seconds )
{GUCEF_TRACE;

    m_time = seconds;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::Destroy( void )
{GUCEF_TRACE;

    m_material.reset();
    m_luts = GUCEF_NULL;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyRenderable::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyRenderable::getMovableType( void ) const
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefSky";
    return movableType;
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CSkyRenderable::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CSkyRenderable::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
CSkyRenderable::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkyRenderable::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = Ogre::Matrix4::IDENTITY;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CSkyRenderable::getSquaredViewDepth( const Ogre::Camera* cam ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
CSkyRenderable::getLights( void ) const
{GUCEF_TRACE;

    return queryLights();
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
