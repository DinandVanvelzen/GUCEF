/*
 *  pluginglueOGRE: captures the sky into a cube texture, prefilters it for reflections and computes the spherical harmonics ambient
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#include "pluginglueOGRE_CSkyLightCapture.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H ? */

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

const UInt32 CSkyLightCapture::CubeSize;
const UInt32 CSkyLightCapture::ShCoefficientCount;

/*-------------------------------------------------------------------------*/

CSkyLightCapture::CSkyLightCapture( void )
    : m_sceneManager( GUCEF_NULL )
    , m_resourceGroup()
    , m_cube()
    , m_skyRevision( 0 )
    , m_captured( false )
    , m_created( false )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<9; ++c )
        m_sh[ c ][ 0 ] = m_sh[ c ][ 1 ] = m_sh[ c ][ 2 ] = 0.0f;
    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSkyLightCapture::~CSkyLightCapture()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSkyLightCapture::Create: not implemented yet (WS21e3)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::Capture( CSkyRenderable& sky, const Float32 position[ 3 ], const Float32 sunDirection[ 3 ], UInt32 skyRevision, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSkyLightCapture::Capture: not implemented yet (WS21e3)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::NeedsCapture( const Float32 sunDirection[ 3 ], UInt32 skyRevision ) const
{GUCEF_TRACE;

    return !m_captured || skyRevision != m_skyRevision;
}

/*-------------------------------------------------------------------------*/

void
CSkyLightCapture::Destroy( void )
{GUCEF_TRACE;

    m_cube.reset();
    m_sceneManager = GUCEF_NULL;
    m_captured = false;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CSkyLightCapture::GetCubeTexture( void ) const
{GUCEF_TRACE;

    return m_cube;
}

/*-------------------------------------------------------------------------*/

bool
CSkyLightCapture::GetAmbientSh( Float32 coefficients[ 9 ][ 3 ] ) const
{GUCEF_TRACE;

    if ( !m_captured )
        return false;

    for ( UInt32 c=0; c<9; ++c )
        for ( UInt32 i=0; i<3; ++i )
            coefficients[ c ][ i ] = m_sh[ c ][ i ];
    return true;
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
