/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreCamera.h"
#include "OgreSceneManager.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Math/Array/OgreObjectData.h"
#include "Math/Array/OgreObjectMemoryManager.h"

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#include "pluginglueOGRENEXT_COgreNextScreenSpace.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#include "pluginglueOGRENEXT_COgreNextOutline.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

const char* const COgreNextOutline::DepthTextureName = "LookOutlineDepth";

/*-------------------------------------------------------------------------*/

COgreNextOutline::COgreNextOutline( void )
    : m_strength( 1.0f )
    , m_colour( 1.0f, 1.0f, 1.0f, 1.0f )
    , m_width( 2.0f )
    , m_fill( 0.15f )
    , m_tolerance( 0.1f )
    , m_hasObjects( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextOutline::~COgreNextOutline()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::SetStrength( Float32 strength )
{GUCEF_TRACE;

    m_strength = MATH::Clamp( strength, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextOutline::GetStrength( void ) const
{GUCEF_TRACE;

    return m_strength;
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::SetColour( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    m_colour = colour;
}

/*-------------------------------------------------------------------------*/

const Ogre::ColourValue&
COgreNextOutline::GetColour( void ) const
{GUCEF_TRACE;

    return m_colour;
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::SetWidth( Float32 pixels )
{GUCEF_TRACE;

    m_width = MATH::Clamp( pixels, 1.0f, 8.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextOutline::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::SetFill( Float32 fill )
{GUCEF_TRACE;

    m_fill = MATH::Clamp( fill, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextOutline::GetFill( void ) const
{GUCEF_TRACE;

    return m_fill;
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::SetTolerance( Float32 metres )
{GUCEF_TRACE;

    m_tolerance = metres > 0.0f ? metres : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextOutline::GetTolerance( void ) const
{GUCEF_TRACE;

    return m_tolerance;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextOutline::UpdateObjects( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    for ( UInt32 type=0; type<Ogre::NUM_SCENE_MEMORY_MANAGER_TYPES && !m_hasObjects; ++type )
    {
        Ogre::ObjectMemoryManager& manager = sceneManager._getEntityMemoryManager( (Ogre::SceneMemoryMgrTypes) type );
        const UInt8 queues[ 2 ] = { V2Queue, V1Queue };
        for ( UInt32 i=0; i<2 && !m_hasObjects; ++i )
        {
            Ogre::ObjectData objects;
            m_hasObjects = queues[ i ] < manager.getNumRenderQueues() && 0 != manager.getFirstObjectData( objects, queues[ i ] );
        }
    }
    return m_hasObjects && m_strength > 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::Reset( void )
{GUCEF_TRACE;

    m_hasObjects = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::AddTexture( Ogre::CompositorNodeDef& node )
{GUCEF_TRACE;

    COgreNextQuadPass::AddTexture( node, DepthTextureName, Ogre::PFG_D32_FLOAT );
}

/*-------------------------------------------------------------------------*/

void
COgreNextOutline::SetParameters( Ogre::GpuProgramParameters& parameters, const Ogre::Camera& camera, bool isDrawn ) const
{GUCEF_TRACE;

    parameters.setNamedConstant( "depthParams", COgreNextScreenSpace::GetDepthParams( camera ) );
    parameters.setNamedConstant( "outlineColour", Ogre::Vector4( m_colour.r, m_colour.g, m_colour.b, isDrawn ? m_strength : 0.0f ) );
    parameters.setNamedConstant( "outlineParams", Ogre::Vector4( m_width, m_fill, m_tolerance, 0.0f ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
