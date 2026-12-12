/*
 *  pluginglueOGRE: one decal as geometry: the receiver triangles clipped to the box of the decal, drawn over the receiver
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#include "pluginglueOGRE_CDecalObject.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H ? */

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
CDecalObject::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefDecal";
    return movableType;
}

/*-------------------------------------------------------------------------*/

CDecalObject::CDecalObject( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_materialName()
    , m_resourceGroup()
    , m_material()
    , m_bounds()
    , m_triangleCount( 0 )
    , m_sortOrder( 0 )
    , m_fade( 1.0f )
{GUCEF_TRACE;

    setRenderQueueGroup( (Ogre::uint8) ( Ogre::RENDER_QUEUE_MAIN + 1 ) );
}

/*-------------------------------------------------------------------------*/

CDecalObject::~CDecalObject()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CDecalObject::SetGeometry( const CDecalClipper::TVertexVector& vertices, const CDecalClipper::TIndexVector& indices,
                           const CORE::CString& materialName, const CORE::CString& resourceGroup, Int32 sortOrder, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CDecalObject::SetGeometry: not implemented yet (WS21f)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::SetFade( Float32 fade )
{GUCEF_TRACE;

    m_fade = fade;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalObject::GetFade( void ) const
{GUCEF_TRACE;

    return m_fade;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalObject::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return m_triangleCount;
}

/*-------------------------------------------------------------------------*/

Int32
CDecalObject::GetSortOrder( void ) const
{GUCEF_TRACE;

    return m_sortOrder;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::Destroy( void )
{GUCEF_TRACE;

    m_material.reset();
    m_triangleCount = 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CDecalObject::getMovableType( void ) const
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefDecal";
    return movableType;
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CDecalObject::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CDecalObject::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDecalObject::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
CDecalObject::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDecalObject::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = Ogre::Matrix4::IDENTITY;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CDecalObject::getSquaredViewDepth( const Ogre::Camera* cam ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
CDecalObject::getLights( void ) const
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
